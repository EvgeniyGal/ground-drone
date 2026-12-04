#pragma once

#include <Arduino.h>

struct SensorSnapshot {
  int16_t usCm;
  int lineLA;
  int lineLD;
  int lineRA;
  int lineRD;
  int lightA;
  int lightD;
  int ir;
  int16_t ax, ay, az;
  int16_t gx, gy, gz;
  int16_t tempCx10;
};

void sensorsBegin();
void sensorsSetLineThreshold(int th);
void sensorsSetLightThreshold(int th);
int sensorsLineThreshold();
int sensorsLightThreshold();
bool sensorsMpuOk();
int16_t sensorsCachedUsCm();
void sensorsPollUltrasonic();          // non-blocking schedule helper
bool sensorsReadMpu(SensorSnapshot &out);
void sensorsReadFast(SensorSnapshot &out);  // no US wait — uses cache
int16_t sensorsReadUltrasonicCm();     // blocking, short timeout
