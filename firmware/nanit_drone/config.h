#pragma once

#include <NanitLib.h>

// --- Wiring (Nanit ports) ----------------------------------------------------
// Line sensors (MH Sensor Series)
#define PIN_LINE_L_A   P6_3   // A0 left
#define PIN_LINE_L_D   P11_4  // D0 left
#define PIN_LINE_R_A   P6_2   // A0 right
#define PIN_LINE_R_D   P11_3  // D0 right

// ESP-12F UART → Hardware Serial3
// P11_1 = TX (14), P11_2 = RX (15)  — defined by NanitLib
#define ESP_SERIAL     Serial3
#define ESP_BAUD       115200

// USB serial for desktop test app
#define USB_SERIAL     Serial
#define USB_BAUD       115200

// Servo MG90S
#define PIN_SERVO      P1_2

// DRV8833 (two left motors parallel, two right motors parallel)
#define PIN_DRV_IN1    P1_4   // right channel
#define PIN_DRV_IN2    P1_3
#define PIN_DRV_IN3    P12_4  // left channel
#define PIN_DRV_IN4    P12_3

// Buzzer
#define PIN_BUZZER     P12_2

// HC-SR04
#define PIN_US_TRIG    P6_1
#define PIN_US_ECHO    P6_4

// Photoresistor
#define PIN_LIGHT_A    P1_1   // A0
#define PIN_LIGHT_D    P12_1  // D0

// MPU6050 on Port 9 I2C (P9_1=SCL, P9_2=SDA) — Wire uses 21/20
#define MPU_ADDR       0x68

// IR motion HW-416A
#define PIN_IR         P9_3

// --- Defaults ----------------------------------------------------------------
#define DEFAULT_TELEM_MS     100
#define DEFAULT_US_STOP_CM   15
#define DEFAULT_LINE_TH      512
#define DEFAULT_LIGHT_TH     512
#define FIRMWARE_VERSION     "1.0.0"
