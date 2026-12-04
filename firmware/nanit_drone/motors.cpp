#include "motors.h"
#include "config.h"

static int16_t g_left = 0;
static int16_t g_right = 0;

static int16_t clamp255(int16_t v) {
  if (v > 255) return 255;
  if (v < -255) return -255;
  return v;
}

static void driveChannel(uint8_t inA, uint8_t inB, int16_t speed) {
  if (speed > 0) {
    analogWrite(inA, speed);
    digitalWrite(inB, LOW);
  } else if (speed < 0) {
    digitalWrite(inA, LOW);
    analogWrite(inB, -speed);
  } else {
    digitalWrite(inA, LOW);
    digitalWrite(inB, LOW);
  }
}

void motorsBegin() {
  pinMode(PIN_DRV_IN1, OUTPUT);
  pinMode(PIN_DRV_IN2, OUTPUT);
  pinMode(PIN_DRV_IN3, OUTPUT);
  pinMode(PIN_DRV_IN4, OUTPUT);
  pinMode(MOTOR_ENABLE, OUTPUT);
  digitalWrite(MOTOR_ENABLE, HIGH);
  motorsStop();
}

void motorsSet(int16_t left, int16_t right) {
  g_left = clamp255(left);
  g_right = clamp255(right);
  // Left → IN3/IN4, Right → IN1/IN2
  driveChannel(PIN_DRV_IN3, PIN_DRV_IN4, g_left);
  driveChannel(PIN_DRV_IN1, PIN_DRV_IN2, g_right);
}

void motorsStop() {
  motorsSet(0, 0);
}

int16_t motorsLeft() { return g_left; }
int16_t motorsRight() { return g_right; }
