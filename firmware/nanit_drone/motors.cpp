#include "motors.h"
#include "config.h"

/*
 * Nanit Port 1 / Port 12 pins P1_3,P1_4,P12_3,P12_4 are OUTPUTS of the
 * built-in motor driver (battery voltage), NOT raw MCU GPIO.
 * MOTOR_ENABLE (40) MUST be HIGH or those pins stay inactive.
 *
 * Connect motors directly to Port 1 (right) and Port 12 (left).
 * Do not put an external DRV8833 on these pins — the driver is already on-board.
 *
 * Drive convention = NanitLib Car example:
 *   LEFT  = MOTOR2 (A=P12_4, B=P12_3)
 *   RIGHT = MOTOR1 (A=P1_4,  B=P1_3)
 *   Forward: A=LOW, PWM on B
 */

static int16_t g_left = 0;
static int16_t g_right = 0;
static bool g_enabled = false;

static int16_t clamp255(int16_t v) {
  if (v > 255) return 255;
  if (v < -255) return -255;
  return v;
}

void motorsEnable(bool on) {
  pinMode(MOTOR_ENABLE, OUTPUT);
  digitalWrite(MOTOR_ENABLE, on ? HIGH : LOW);
  g_enabled = on;
}

bool motorsEnabled() { return g_enabled; }

static void driveOne(uint8_t pinA, uint8_t pinB, int16_t speed) {
  if (speed == 0) {
    digitalWrite(pinA, LOW);
    digitalWrite(pinB, LOW);
    return;
  }
  // Polarity inverted vs Nanit Car example (wiring / motor leads)
  if (speed > 0) {
    analogWrite(pinA, (uint8_t)speed);
    digitalWrite(pinB, LOW);
  } else {
    digitalWrite(pinA, LOW);
    analogWrite(pinB, (uint8_t)(-speed));
  }
}

void motorsBegin() {
  // Enable driver FIRST — otherwise Port 1/12 motor pins have no output
  motorsEnable(true);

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
  // Re-assert enable every command (required for Nanit built-in driver)
  motorsEnable(true);

  g_left = clamp255(left);
  g_right = clamp255(right);

  driveOne(MOTOR2_A, MOTOR2_B, g_left);
  driveOne(MOTOR1_A, MOTOR1_B, g_right);
}

void motorsStop() {
  g_left = 0;
  g_right = 0;
  digitalWrite(MOTOR1_A, LOW);
  digitalWrite(MOTOR1_B, LOW);
  digitalWrite(MOTOR2_A, LOW);
  digitalWrite(MOTOR2_B, LOW);
  // Keep driver enabled so next command is instant; outputs are coasting
  motorsEnable(true);
}

int16_t motorsLeft() { return g_left; }
int16_t motorsRight() { return g_right; }
