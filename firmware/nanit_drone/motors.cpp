#include "motors.h"
#include "config.h"

/*
 * Match NanitLib examples/web_remote_control/Car/Car.ino ApplyDrive():
 *   LEFT  = MOTOR2 (P12_4=A, P12_3=B)
 *   RIGHT = MOTOR1 (P1_4=A,  P1_3=B)
 * Forward: A=LOW, PWM on B
 * Reverse: PWM on A, B=LOW
 */

static int16_t g_left = 0;
static int16_t g_right = 0;

static int16_t clamp255(int16_t v) {
  if (v > 255) return 255;
  if (v < -255) return -255;
  return v;
}

static void driveOne(uint8_t pinA, uint8_t pinB, int16_t speed) {
  if (speed == 0) {
    digitalWrite(pinA, LOW);
    digitalWrite(pinB, LOW);
    return;
  }

  if (speed > 0) {
    // forward (Nanit Car convention)
    digitalWrite(pinA, LOW);
    analogWrite(pinB, (uint8_t)speed);
  } else {
    // reverse
    analogWrite(pinA, (uint8_t)(-speed));
    digitalWrite(pinB, LOW);
  }
}

void motorsBegin() {
  pinMode(MOTOR_ENABLE, OUTPUT);
  digitalWrite(MOTOR_ENABLE, HIGH);

  pinMode(MOTOR1_A, OUTPUT);
  pinMode(MOTOR1_B, OUTPUT);
  pinMode(MOTOR2_A, OUTPUT);
  pinMode(MOTOR2_B, OUTPUT);

  digitalWrite(MOTOR1_A, LOW);
  digitalWrite(MOTOR1_B, LOW);
  digitalWrite(MOTOR2_A, LOW);
  digitalWrite(MOTOR2_B, LOW);

  g_left = 0;
  g_right = 0;
}

void motorsSet(int16_t left, int16_t right) {
  g_left = clamp255(left);
  g_right = clamp255(right);

  // Keep enable asserted every command (some boards glitch it)
  digitalWrite(MOTOR_ENABLE, HIGH);

  driveOne(MOTOR2_A, MOTOR2_B, g_left);   // left
  driveOne(MOTOR1_A, MOTOR1_B, g_right);  // right
}

void motorsStop() {
  motorsSet(0, 0);
}

int16_t motorsLeft() { return g_left; }
int16_t motorsRight() { return g_right; }
