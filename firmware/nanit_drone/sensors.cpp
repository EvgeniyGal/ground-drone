#include "sensors.h"
#include "config.h"
#include <Wire.h>

static int g_lineTh = DEFAULT_LINE_TH;
static int g_lightTh = DEFAULT_LIGHT_TH;
static bool g_mpuOk = false;

static void mpuWrite(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

void sensorsBegin() {
  pinMode(PIN_LINE_L_D, INPUT);
  pinMode(PIN_LINE_R_D, INPUT);
  pinMode(PIN_LIGHT_D, INPUT);
  pinMode(PIN_IR, INPUT);
  pinMode(PIN_US_TRIG, OUTPUT);
  pinMode(PIN_US_ECHO, INPUT);
  digitalWrite(PIN_US_TRIG, LOW);

  Wire.begin();
  delay(50);
  mpuWrite(0x6B, 0x00);  // wake
  delay(10);
  mpuWrite(0x1B, 0x00);  // gyro ±250 dps
  mpuWrite(0x1C, 0x00);  // accel ±2g

  Wire.beginTransmission(MPU_ADDR);
  g_mpuOk = (Wire.endTransmission() == 0);
}

void sensorsSetLineThreshold(int th) {
  g_lineTh = constrain(th, 0, 1023);
}

void sensorsSetLightThreshold(int th) {
  g_lightTh = constrain(th, 0, 1023);
}

int sensorsLineThreshold() { return g_lineTh; }
int sensorsLightThreshold() { return g_lightTh; }

int16_t sensorsReadUltrasonicCm() {
  digitalWrite(PIN_US_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_US_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_US_TRIG, LOW);

  unsigned long duration = pulseIn(PIN_US_ECHO, HIGH, 25000UL);
  if (duration == 0) return -1;
  return (int16_t)(duration / 58UL);
}

bool sensorsReadMpu(SensorSnapshot &out) {
  if (!g_mpuOk) {
    out.ax = out.ay = out.az = 0;
    out.gx = out.gy = out.gz = 0;
    out.tempCx10 = 0;
    return false;
  }

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)14) != 14) return false;

  auto rd16 = []() -> int16_t {
    int16_t hi = Wire.read();
    int16_t lo = Wire.read();
    return (int16_t)((hi << 8) | lo);
  };

  out.ax = rd16();
  out.ay = rd16();
  out.az = rd16();
  int16_t rawTemp = rd16();
  out.gx = rd16();
  out.gy = rd16();
  out.gz = rd16();
  // temp_c = raw/340 + 36.53 → ×10
  out.tempCx10 = (int16_t)((rawTemp * 10L) / 340L + 365);
  return true;
}

void sensorsReadAll(SensorSnapshot &out) {
  out.usCm = sensorsReadUltrasonicCm();
  out.lineLA = analogRead(PIN_LINE_L_A);
  out.lineLD = digitalRead(PIN_LINE_L_D);
  out.lineRA = analogRead(PIN_LINE_R_A);
  out.lineRD = digitalRead(PIN_LINE_R_D);
  out.lightA = analogRead(PIN_LIGHT_A);
  out.lightD = digitalRead(PIN_LIGHT_D);
  out.ir = digitalRead(PIN_IR) ? 1 : 0;
  sensorsReadMpu(out);

  // Optional software threshold override for digital-like flags from analog
  (void)g_lineTh;
  (void)g_lightTh;
}
