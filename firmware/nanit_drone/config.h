#pragma once

#include <NanitLib.h>

// --- Wiring (Nanit ports) ----------------------------------------------------
#define PIN_LINE_L_A   P6_3
#define PIN_LINE_L_D   P11_4
#define PIN_LINE_R_A   P6_2
#define PIN_LINE_R_D   P11_3

#define ESP_SERIAL     Serial3
#define ESP_BAUD       115200

#define USB_SERIAL     Serial
#define USB_BAUD       115200

#define PIN_SERVO      P1_2

// Built-in Nanit motor driver outputs (NOT external DRV8833 logic pins):
//   Port 1  P1_4/P1_3 = right motor  (MOTOR1_A/B)
//   Port 12 P12_4/P12_3 = left motor (MOTOR2_A/B)
// Require MOTOR_ENABLE (40) = HIGH to appear on the port.

#define PIN_BUZZER     P12_2   // passive buzzer → tone()
#define BUZZ_FREQ_HZ   2000

#define PIN_US_TRIG    P6_1
#define PIN_US_ECHO    P6_4

#define PIN_LIGHT_A    P1_1
#define PIN_LIGHT_D    P12_1

#define MPU_ADDR       0x68
#define PIN_IR         P9_3

// --- Defaults ----------------------------------------------------------------
#define DEFAULT_TELEM_MS     200
#define DEFAULT_US_STOP_CM   0
#define DEFAULT_LINE_TH      512
#define DEFAULT_LIGHT_TH     512
#define US_PULSE_TIMEOUT_US  8000UL
#define FIRMWARE_VERSION     "1.0.5"
