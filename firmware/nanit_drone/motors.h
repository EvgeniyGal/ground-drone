#pragma once

#include <Arduino.h>

void motorsBegin();
void motorsEnable(bool on = true);   // MOTOR_ENABLE pin 40 — required for Port 1/12 outputs
void motorsSet(int16_t left, int16_t right);  // -255..255
void motorsStop();
int16_t motorsLeft();
int16_t motorsRight();
bool motorsEnabled();
