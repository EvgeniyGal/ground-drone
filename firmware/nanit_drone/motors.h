#pragma once

#include <Arduino.h>

void motorsBegin();
void motorsSet(int16_t left, int16_t right);  // -255..255
void motorsStop();
int16_t motorsLeft();
int16_t motorsRight();
