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
bool sensorsReadMpu(SensorSnapshot &out);
void sensorsReadAll(SensorSnapshot &out);
int16_t sensorsReadUltrasonicCm();
