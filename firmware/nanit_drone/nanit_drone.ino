/*
 * Nanit Ground Drone firmware
 *
 * Motors: Nanit built-in driver on Port 1 (right) + Port 12 (left).
 *   P1_3/P1_4 and P12_3/P12_4 are DRIVER OUTPUTS (3.7 V) — connect motors there.
 *   MOTOR_ENABLE (40) must stay HIGH or those pins have no drive signal.
 * Buzzer on P12_2 is passive → tone()/noTone().
 */

#include <NanitLib.h>
#include <Servo.h>
#include "config.h"
#include "motors.h"
#include "sensors.h"
#include "command.h"

Servo g_servo;
uint8_t g_servoAngle = 90;
unsigned long g_buzzerUntil = 0;
bool g_buzzerOn = false;

static DroneConfig g_cfg;
static unsigned long g_lastTelem = 0;

void setup() {
  // Turn built-in motor driver on BEFORE anything else
  motorsEnable(true);

  Nanit_Base_Start();

  // Re-enable after display init (keep driver awake)
  motorsEnable(true);

  USB_SERIAL.begin(USB_BAUD);
  ESP_SERIAL.begin(ESP_BAUD);

  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
  pinMode(MOTOR_FAIL, INPUT);

  motorsBegin();
  sensorsBegin();

  g_servo.attach(PIN_SERVO);
  g_servo.write(g_servoAngle);

  commandBegin(g_cfg);
  sensorsSetLineThreshold(g_cfg.lineTh);
  sensorsSetLightThreshold(g_cfg.lightTh);

  delay(100);
  commandBroadcast(String("INFO,nanit-drone,") + FIRMWARE_VERSION);
  commandBroadcast("OK,READY");

  // Short beep to confirm passive buzzer
  tone(PIN_BUZZER, BUZZ_FREQ_HZ, 120);
}

void loop() {
  // Keep driver enabled — without this Port 1/12 motor pins stay dead
  motorsEnable(true);

  commandPollStream(USB_SERIAL, g_cfg);
  commandPollStream(ESP_SERIAL, g_cfg);

  if (g_buzzerUntil != 0 && (long)(millis() - g_buzzerUntil) >= 0) {
    g_buzzerUntil = 0;
    g_buzzerOn = false;
    noTone(PIN_BUZZER);
    digitalWrite(PIN_BUZZER, LOW);
  }

  if (g_cfg.usStopCm > 0) {
    sensorsPollUltrasonic();
    if (motorsLeft() > 0 || motorsRight() > 0) {
      int16_t d = sensorsCachedUsCm();
      if (d > 0 && d < g_cfg.usStopCm) {
        motorsStop();
        commandBroadcast("OK,US_STOP");
      }
    }
  }

  unsigned long now = millis();
  if (now - g_lastTelem >= g_cfg.telemMs) {
    g_lastTelem = now;
    commandEmitTelemetryBoth(g_cfg);
  }
}
