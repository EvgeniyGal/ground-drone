#pragma once

#include <Arduino.h>

struct DroneConfig {
  uint16_t telemMs;
  int16_t usStopCm;   // 0 = disabled
  int lineTh;
  int lightTh;
  bool irEnabled;
};

void commandBegin(DroneConfig &cfg);
void commandPollStream(Stream &io, DroneConfig &cfg);
void commandEmitTelemetry(Stream &io, const DroneConfig &cfg);
void commandEmitTelemetryBoth(const DroneConfig &cfg);
void commandBroadcast(const String &line);
