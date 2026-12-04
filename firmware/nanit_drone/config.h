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

// DRV8833: right = IN1/IN2, left = IN3/IN4
#define PIN_DRV_IN1    P1_4
#define PIN_DRV_IN2    P1_3
#define PIN_DRV_IN3    P12_4
#define PIN_DRV_IN4    P12_3

#define PIN_BUZZER     P12_2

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
#define FIRMWARE_VERSION     "1.0.3"
