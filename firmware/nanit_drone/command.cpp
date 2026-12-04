#include "command.h"
#include "config.h"
#include "motors.h"
#include "sensors.h"
#include <Servo.h>
#include <stdio.h>
#include <string.h>

extern Servo g_servo;
extern uint8_t g_servoAngle;
extern unsigned long g_buzzerUntil;
extern bool g_buzzerOn;

static String g_usbBuf;
static String g_espBuf;
static char g_frame[96];

// Serial3 TX can stall when ESP-12F is unpowered or TX/RX conflict.
// HardwareSerial::println then fills the 64-byte buffer and blocks forever
// inside write(), freezing motors + USB. Never wait on ESP_SERIAL.
static void writeEspNonBlocking(const char *line) {
  while (*line) {
    if (ESP_SERIAL.availableForWrite() <= 0) return;
    ESP_SERIAL.write((uint8_t)*line++);
  }
  if (ESP_SERIAL.availableForWrite() > 0) ESP_SERIAL.write('\n');
}

void commandBroadcast(const String &line) {
  USB_SERIAL.println(line);
  writeEspNonBlocking(line.c_str());
}

static void reply(Stream &io, const char *line) {
  if (&io == &ESP_SERIAL) writeEspNonBlocking(line);
  else io.println(line);
}

static void reply(Stream &io, const String &line) {
  reply(io, line.c_str());
}

static void setBuzzer(bool on) {
  g_buzzerOn = on;
  digitalWrite(PIN_BUZZER, on ? HIGH : LOW);
  if (!on) g_buzzerUntil = 0;
}

static void emitDiag(Stream &io) {
  snprintf(g_frame, sizeof(g_frame),
           "DIAG,en=%u,fail=%u,M1A=%u,M1B=%u,M2A=%u,M2B=%u,mpu=%u,us=%d,ver=%u",
           (unsigned)digitalRead(MOTOR_ENABLE),
           (unsigned)digitalRead(MOTOR_FAIL),
           (unsigned)MOTOR1_A, (unsigned)MOTOR1_B,
           (unsigned)MOTOR2_A, (unsigned)MOTOR2_B,
           sensorsMpuOk() ? 1u : 0u,
           (int)sensorsCachedUsCm(),
           (unsigned)(getBoardVersion() >= Version(3, 1) ? 31 : 20));
  reply(io, g_frame);
}

static void motorsHardwareTest(Stream &io) {
  // Full digital HIGH like Nanit_TEST — proves wiring without PWM
  digitalWrite(MOTOR_ENABLE, HIGH);
  digitalWrite(MOTOR1_A, HIGH);
  digitalWrite(MOTOR1_B, LOW);
  digitalWrite(MOTOR2_A, HIGH);
  digitalWrite(MOTOR2_B, LOW);
  reply(io, "OK,MOTORS_TEST,FWD_DIGITAL");
  delay(400);
  digitalWrite(MOTOR1_A, LOW);
  digitalWrite(MOTOR1_B, HIGH);
  digitalWrite(MOTOR2_A, LOW);
  digitalWrite(MOTOR2_B, HIGH);
  reply(io, "OK,MOTORS_TEST,REV_DIGITAL");
  delay(400);
  motorsStop();
  reply(io, "OK,MOTORS_TEST,DONE");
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
    reply(io, "INFO,nanit-drone," FIRMWARE_VERSION);
    return;
  }
  if (line.equalsIgnoreCase("DIAG")) {
    emitDiag(io);
    return;
  }
  if (line.equalsIgnoreCase("MOTORS_TEST")) {
    motorsHardwareTest(io);
    return;
  }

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
      int16_t d = sensorsCachedUsCm();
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

  if (line.startsWith("S,") || line.startsWith("s,")) {
    int angle = constrain(line.substring(2).toInt(), 0, 180);
    g_servoAngle = (uint8_t)angle;
    g_servo.write(g_servoAngle);
    reply(io, "OK,S");
    return;
  }

  if (line.startsWith("B,") || line.startsWith("b,")) {
    setBuzzer(line.substring(2).toInt() != 0);
    reply(io, "OK,B");
    return;
  }

  if (line.startsWith("BEEP,") || line.startsWith("beep,")) {
    unsigned long ms = (unsigned long)line.substring(5).toInt();
    if (ms < 1) ms = 1;
    if (ms > 5000) ms = 5000;
    setBuzzer(true);
    g_buzzerUntil = millis() + ms;
    reply(io, "OK,BEEP");
    return;
  }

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
      snprintf(g_frame, sizeof(g_frame), "CFG,US_STOP,%d", (int)cfg.usStopCm);
      reply(io, g_frame);
    } else if (key == "LINE_TH") {
      cfg.lineTh = (int)constrain(val, 0, 1023);
      sensorsSetLineThreshold(cfg.lineTh);
      snprintf(g_frame, sizeof(g_frame), "CFG,LINE_TH,%d", cfg.lineTh);
      reply(io, g_frame);
    } else if (key == "LIGHT_TH") {
      cfg.lightTh = (int)constrain(val, 0, 1023);
      sensorsSetLightThreshold(cfg.lightTh);
      snprintf(g_frame, sizeof(g_frame), "CFG,LIGHT_TH,%d", cfg.lightTh);
      reply(io, g_frame);
    } else if (key == "IR_EN") {
      cfg.irEnabled = (val != 0);
      snprintf(g_frame, sizeof(g_frame), "CFG,IR_EN,%d", cfg.irEnabled ? 1 : 0);
      reply(io, g_frame);
    } else if (key == "TELEM") {
      cfg.telemMs = (uint16_t)constrain(val, 50, 2000);
      snprintf(g_frame, sizeof(g_frame), "CFG,TELEM,%u", (unsigned)cfg.telemMs);
      reply(io, g_frame);
    } else {
      reply(io, "ERR,unknown_cfg");
    }
    return;
  }

  reply(io, "ERR,unknown");
}

static void pollBuf(Stream &io, String &buf, DroneConfig &cfg) {
  while (io.available()) {
    char c = (char)io.read();
    if (c == '\r') continue;
    if (c == '\n') {
      handleLine(io, cfg, buf);
      buf = "";
    } else if (buf.length() < 120) {
      buf += c;
    } else {
      buf = "";
    }
  }
}

void commandBegin(DroneConfig &cfg) {
  cfg.telemMs = DEFAULT_TELEM_MS;
  cfg.usStopCm = DEFAULT_US_STOP_CM;
  cfg.lineTh = DEFAULT_LINE_TH;
  cfg.lightTh = DEFAULT_LIGHT_TH;
  cfg.irEnabled = true;
  g_usbBuf.reserve(64);
  g_espBuf.reserve(64);
}

void commandPollStream(Stream &io, DroneConfig &cfg) {
  if (&io == &USB_SERIAL) pollBuf(io, g_usbBuf, cfg);
  else pollBuf(io, g_espBuf, cfg);
}

static void fillTelemetry(const DroneConfig &cfg) {
  SensorSnapshot s;
  sensorsReadFast(s);
  if (!cfg.irEnabled) s.ir = 0;

  snprintf(g_frame, sizeof(g_frame),
           "T,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%u,%d,%d",
           (int)s.usCm,
           s.lineLA, s.lineLD, s.lineRA, s.lineRD,
           s.lightA, s.lightD, s.ir,
           (int)s.ax, (int)s.ay, (int)s.az,
           (int)s.gx, (int)s.gy, (int)s.gz,
           (int)s.tempCx10,
           (unsigned)g_servoAngle,
           (int)motorsLeft(), (int)motorsRight());
}

void commandEmitTelemetry(Stream &io, const DroneConfig &cfg) {
  fillTelemetry(cfg);
  reply(io, g_frame);
}

void commandEmitTelemetryBoth(const DroneConfig &cfg) {
  fillTelemetry(cfg);
  USB_SERIAL.println(g_frame);
  writeEspNonBlocking(g_frame);
}
