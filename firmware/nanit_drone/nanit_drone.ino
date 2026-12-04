/*
 * Nanit Ground Drone firmware
 * Motors (DRV8833), servo, buzzer, line/US/light/MPU/IR sensors.
 * Control via USB Serial (desktop) and Serial3 (ESP-12F WiFi bridge).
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
  Nanit_Base_Start();

  USB_SERIAL.begin(USB_BAUD);
  ESP_SERIAL.begin(ESP_BAUD);

  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);

  motorsBegin();
  sensorsBegin();

  g_servo.attach(PIN_SERVO);
  g_servo.write(g_servoAngle);

  commandBegin(g_cfg);
  sensorsSetLineThreshold(g_cfg.lineTh);
  sensorsSetLightThreshold(g_cfg.lightTh);

  delay(200);
  commandBroadcast(String("INFO,nanit-drone,") + FIRMWARE_VERSION);
  commandBroadcast("OK,READY");
}

void loop() {
  commandPollStream(USB_SERIAL, g_cfg);
  commandPollStream(ESP_SERIAL, g_cfg);

  if (g_buzzerUntil != 0 && (long)(millis() - g_buzzerUntil) >= 0) {
    g_buzzerUntil = 0;
    g_buzzerOn = false;
    digitalWrite(PIN_BUZZER, LOW);
  }

  // Forward obstacle auto-stop while driving
  if (g_cfg.usStopCm > 0 && (motorsLeft() > 0 || motorsRight() > 0)) {
    int16_t d = sensorsReadUltrasonicCm();
    if (d > 0 && d < g_cfg.usStopCm) {
      motorsStop();
      commandBroadcast("OK,US_STOP");
    }
  }

  unsigned long now = millis();
  if (now - g_lastTelem >= g_cfg.telemMs) {
    g_lastTelem = now;
    commandEmitTelemetryBoth(g_cfg);
  }
}
