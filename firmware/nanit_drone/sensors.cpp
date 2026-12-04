#include "sensors.h"
#include "config.h"
#include <Wire.h>
#include <string.h>

static int g_lineTh = DEFAULT_LINE_TH;
static int g_lightTh = DEFAULT_LIGHT_TH;
static bool g_mpuOk = false;
static int16_t g_usCm = -1;
static unsigned long g_lastUsMs = 0;
static uint8_t g_mpuDiv = 0;
static SensorSnapshot g_mpuCache;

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

  memset(&g_mpuCache, 0, sizeof(g_mpuCache));

  Wire.begin();
#if defined(WIRE_HAS_TIMEOUT)
  Wire.setWireTimeout(2000, true);
#endif
  delay(10);

  Wire.beginTransmission(MPU_ADDR);
  g_mpuOk = (Wire.endTransmission() == 0);
  if (g_mpuOk) {
    mpuWrite(0x6B, 0x00);
    delay(5);
    mpuWrite(0x1B, 0x00);
    mpuWrite(0x1C, 0x00);
  }
}

void sensorsSetLineThreshold(int th) { g_lineTh = constrain(th, 0, 1023); }
void sensorsSetLightThreshold(int th) { g_lightTh = constrain(th, 0, 1023); }
int sensorsLineThreshold() { return g_lineTh; }
int sensorsLightThreshold() { return g_lightTh; }
bool sensorsMpuOk() { return g_mpuOk; }
int16_t sensorsCachedUsCm() { return g_usCm; }

int16_t sensorsReadUltrasonicCm() {
  digitalWrite(PIN_US_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_US_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_US_TRIG, LOW);

  unsigned long duration = pulseIn(PIN_US_ECHO, HIGH, US_PULSE_TIMEOUT_US);
  g_usCm = (duration == 0) ? -1 : (int16_t)(duration / 58UL);
  g_lastUsMs = millis();
  return g_usCm;
}

void sensorsPollUltrasonic() {
  if (millis() - g_lastUsMs < 200) return;
  sensorsReadUltrasonicCm();
}

bool sensorsReadMpu(SensorSnapshot &out) {
  out.ax = out.ay = out.az = 0;
  out.gx = out.gy = out.gz = 0;
  out.tempCx10 = 0;
  if (!g_mpuOk) return false;

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) {
    g_mpuOk = false;
    return false;
  }
  if (Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)14) != 14) {
    g_mpuOk = false;
    return false;
  }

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
  out.tempCx10 = (int16_t)((rawTemp * 10L) / 340L + 365);
  return true;
}

void sensorsReadFast(SensorSnapshot &out) {
  out.usCm = g_usCm;
  out.lineLA = analogRead(PIN_LINE_L_A);
  out.lineLD = digitalRead(PIN_LINE_L_D);
  out.lineRA = analogRead(PIN_LINE_R_A);
  out.lineRD = digitalRead(PIN_LINE_R_D);
  out.lightA = analogRead(PIN_LIGHT_A);
  out.lightD = digitalRead(PIN_LIGHT_D);
  out.ir = digitalRead(PIN_IR) ? 1 : 0;

  // MPU only every 3rd call — I2C is expensive / can stall
  if ((g_mpuDiv++ % 3) == 0) {
    sensorsReadMpu(g_mpuCache);
  }
  out.ax = g_mpuCache.ax;
  out.ay = g_mpuCache.ay;
  out.az = g_mpuCache.az;
  out.gx = g_mpuCache.gx;
  out.gy = g_mpuCache.gy;
  out.gz = g_mpuCache.gz;
  out.tempCx10 = g_mpuCache.tempCx10;

  (void)g_lineTh;
  (void)g_lightTh;
}
