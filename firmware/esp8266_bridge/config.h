#pragma once

// UART to Nanit Serial3 (cross-wire: ESP TX→Nanit RX, ESP RX←Nanit TX)
#define NANIT_BAUD          115200

// SoftAP defaults (Android app connects here)
#define AP_SSID             "GroundDrone"
#define AP_PASSWORD         "drone1234"
#define AP_CHANNEL          1

// Optional: also join a home WiFi (leave empty to disable STA)
#define STA_SSID            ""
#define STA_PASSWORD        ""

// TCP bridge port (must match Android app)
#define TCP_PORT            4210

// Max simultaneous TCP clients
#define MAX_CLIENTS         3

#define STATUS_LED_PIN      2   // ESP-12F built-in LED (active LOW)
