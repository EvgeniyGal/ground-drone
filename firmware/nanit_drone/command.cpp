#include "command.h"
#include "config.h"
#include "motors.h"
#include "sensors.h"
#include <Servo.h>

extern Servo g_servo;
extern uint8_t g_servoAngle;
extern unsigned long g_buzzerUntil;
extern bool g_buzzerOn;

static String g_usbBuf;
static String g_espBuf;

void commandBroadcast(const String &line) {
  USB_SERIAL.println(line);
  ESP_SERIAL.println(line);
}

static void reply(Stream &io, const String &line) {
  io.println(line);
}

static void setBuzzer(bool on) {
  g_buzzerOn = on;
  digitalWrite(PIN_BUZZER, on ? HIGH : LOW);
  if (!on) g_buzzerUntil = 0;
}

static void handleLine(Stream &io, DroneConfig &cfg, String line) {
  line.trim();
  if (line.length() == 0) return;

  if (line.equalsIgnoreCase("PING")) {
    reply(io, "PONG");
    return;
  }
  if (line.equalsIgnoreCase("STOP")) {
    motorsStop();
    setBuzzer(false);
    reply(io, "OK,STOP");
    return;
  }
  if (line.equalsIgnoreCase("GET")) {
    commandEmitTelemetry(io, cfg);
    return;
  }
  if (line.equalsIgnoreCase("INFO")) {
    reply(io, String("INFO,nanit-drone,") + FIRMWARE_VERSION);
    return;
  }

  // M,<L>,<R>
  if (line.startsWith("M,") || line.startsWith("m,")) {
    int c1 = line.indexOf(',');
    int c2 = line.indexOf(',', c1 + 1);
    if (c1 < 0 || c2 < 0) {
      reply(io, "ERR,bad_args,M");
      return;
    }
    int16_t left = (int16_t)line.substring(c1 + 1, c2).toInt();
    int16_t right = (int16_t)line.substring(c2 + 1).toInt();

    if (cfg.usStopCm > 0) {
      int16_t d = sensorsReadUltrasonicCm();
      if (d > 0 && d < cfg.usStopCm && (left > 0 || right > 0)) {
        motorsStop();
        reply(io, "OK,US_STOP");
        return;
      }
    }
    motorsSet(left, right);
    reply(io, "OK,M");
    return;
  }

  // S,<angle>
  if (line.startsWith("S,") || line.startsWith("s,")) {
    int angle = line.substring(2).toInt();
    angle = constrain(angle, 0, 180);
    g_servoAngle = (uint8_t)angle;
    g_servo.write(g_servoAngle);
    reply(io, "OK,S");
    return;
  }

  // B,<0|1>
  if (line.startsWith("B,") || line.startsWith("b,")) {
    int st = line.substring(2).toInt();
    setBuzzer(st != 0);
    reply(io, "OK,B");
    return;
  }

  // BEEP,<ms>
  if (line.startsWith("BEEP,") || line.startsWith("beep,")) {
    unsigned long ms = (unsigned long)line.substring(5).toInt();
    if (ms < 1) ms = 1;
    if (ms > 5000) ms = 5000;
    setBuzzer(true);
    g_buzzerUntil = millis() + ms;
    reply(io, "OK,BEEP");
    return;
  }

  // CFG,<key>,<value>
  if (line.startsWith("CFG,") || line.startsWith("cfg,")) {
    int c1 = line.indexOf(',');
    int c2 = line.indexOf(',', c1 + 1);
    if (c1 < 0 || c2 < 0) {
      reply(io, "ERR,bad_args,CFG");
      return;
    }
    String key = line.substring(c1 + 1, c2);
    key.toUpperCase();
    long val = line.substring(c2 + 1).toInt();

    if (key == "US_STOP") {
      cfg.usStopCm = (int16_t)constrain(val, 0, 200);
      reply(io, String("CFG,US_STOP,") + cfg.usStopCm);
    } else if (key == "LINE_TH") {
      cfg.lineTh = (int)constrain(val, 0, 1023);
      sensorsSetLineThreshold(cfg.lineTh);
      reply(io, String("CFG,LINE_TH,") + cfg.lineTh);
    } else if (key == "LIGHT_TH") {
      cfg.lightTh = (int)constrain(val, 0, 1023);
      sensorsSetLightThreshold(cfg.lightTh);
      reply(io, String("CFG,LIGHT_TH,") + cfg.lightTh);
    } else if (key == "IR_EN") {
      cfg.irEnabled = (val != 0);
      reply(io, String("CFG,IR_EN,") + (cfg.irEnabled ? 1 : 0));
    } else if (key == "TELEM") {
      cfg.telemMs = (uint16_t)constrain(val, 50, 2000);
      reply(io, String("CFG,TELEM,") + cfg.telemMs);
    } else {
      reply(io, "ERR,unknown_cfg," + key);
    }
    return;
  }

  reply(io, "ERR,unknown," + line);
}

static void pollBuf(Stream &io, String &buf, DroneConfig &cfg) {
  while (io.available()) {
    char c = (char)io.read();
    if (c == '\r') continue;
    if (c == '\n') {
      handleLine(io, cfg, buf);
      buf = "";
    } else {
      if (buf.length() < 120) buf += c;
      else buf = "";
    }
  }
}

void commandBegin(DroneConfig &cfg) {
  cfg.telemMs = DEFAULT_TELEM_MS;
  cfg.usStopCm = DEFAULT_US_STOP_CM;
  cfg.lineTh = DEFAULT_LINE_TH;
  cfg.lightTh = DEFAULT_LIGHT_TH;
  cfg.irEnabled = true;
  g_usbBuf.reserve(128);
  g_espBuf.reserve(128);
}

void commandPollStream(Stream &io, DroneConfig &cfg) {
  if (&io == &USB_SERIAL) pollBuf(io, g_usbBuf, cfg);
  else pollBuf(io, g_espBuf, cfg);
}

static String buildTelemetryFrame(const DroneConfig &cfg) {
  SensorSnapshot s;
  sensorsReadAll(s);
  if (!cfg.irEnabled) s.ir = 0;

  String frame = "T,";
  frame += s.usCm; frame += ',';
  frame += s.lineLA; frame += ',';
  frame += s.lineLD; frame += ',';
  frame += s.lineRA; frame += ',';
  frame += s.lineRD; frame += ',';
  frame += s.lightA; frame += ',';
  frame += s.lightD; frame += ',';
  frame += s.ir; frame += ',';
  frame += s.ax; frame += ',';
  frame += s.ay; frame += ',';
  frame += s.az; frame += ',';
  frame += s.gx; frame += ',';
  frame += s.gy; frame += ',';
  frame += s.gz; frame += ',';
  frame += s.tempCx10; frame += ',';
  frame += g_servoAngle; frame += ',';
  frame += motorsLeft(); frame += ',';
  frame += motorsRight();
  return frame;
}

void commandEmitTelemetry(Stream &io, const DroneConfig &cfg) {
  reply(io, buildTelemetryFrame(cfg));
}

void commandEmitTelemetryBoth(const DroneConfig &cfg) {
  const String frame = buildTelemetryFrame(cfg);
  USB_SERIAL.println(frame);
  ESP_SERIAL.println(frame);
}
