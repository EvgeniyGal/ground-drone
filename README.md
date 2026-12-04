# Nanit Ground Drone

Four-wheel ground drone on **Nanit** + **NanitLib**, with **ESP-12F** WiFi bridge, **Qt/QML desktop** serial tester, and **Qt/QML Android** WiFi remote.

```
Desktop (USB Serial) ──► Nanit ──Serial3──► ESP-12F SoftAP/TCP ◄── Android app
                              │
                    motors, servo, sensors…
```

## Wiring

| Device | Nanit pins | Notes |
|--------|------------|--------|
| Line sensor LEFT | `P6_3` A0, `P11_4` D0 | MH Sensor Series |
| Line sensor RIGHT | `P6_2` A0, `P11_3` D0 | |
| ESP-12F | `P11_1` TX → ESP RX, `P11_2` RX ← ESP TX | `Serial3`, 115200; share GND; **3.3 V only** |
| Servo MG90S | `P1_2` | signal |
| Motors (built-in driver) | Port 1 `P1_4`/`P1_3` (right), Port 12 `P12_4`/`P12_3` (left) | These pins are **driver outputs** (battery V). Enable with `MOTOR_ENABLE` (pin 40). No external DRV8833 on these pins. |
| Buzzer (passive) | `P12_2` | Driven with `tone()` |
| HC-SR04 | `P6_1` Trig, `P6_4` Echo | |
| Photoresistor | `P1_1` A0, `P12_1` D0 | |
| MPU6050 | `P9_1` SCL, `P9_2` SDA | I2C `0x68` |
| IR HW-416A | `P9_3` OUT | |

NanitLib maps `P11_1`/`P11_2` to hardware **Serial3** (pins 14/15).

## Protocol

See [`protocol/PROTOCOL.md`](protocol/PROTOCOL.md). Same text frames on USB, UART-to-ESP, and TCP port **4210**.

## 1) Nanit firmware

Folder: `firmware/nanit_drone/`

1. Install [NanitLib](https://github.com/NanitRobot/NanitLib) in Arduino IDE / Nanit IDE.
2. Board: Nanit (Arduino Mega–compatible).
3. Open `nanit_drone.ino`, upload.
4. USB serial: **115200** baud.

Libraries used: `NanitLib`, `Servo`, `Wire` (built-in).

## 2) ESP-12F bridge

Folder: `firmware/esp8266_bridge/`

1. Arduino IDE → board **Generic ESP8266 Module** / NodeMCU (ESP-12E).
2. Flash `esp8266_bridge.ino` (use a USB-TTL adapter; GPIO0 low to enter flash mode).
3. SoftAP defaults:
   - SSID: `GroundDrone`
   - Password: `drone1234`
   - IP: `192.168.4.1`
   - TCP: `4210`
4. Wire UART to Nanit Port 11 as above (TX/RX crossed).

Optional runtime commands: `WIFI,INFO`, `WIFI,AP,<ssid>,<pass>`, `WIFI,STA,<ssid>,<pass>`.

## 3) Desktop Qt app (serial test)

Folder: `apps/desktop/`

Requires **Qt 6** with modules: `Quick`, `QuickControls2`, `SerialPort`.

```bash
cd apps/desktop
cmake -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/msvcXXXX_64
cmake --build build
./build/GroundDroneDesktop   # or GroundDroneDesktop.exe
```

Features: port select, motor sliders, servo, buzzer, live sensors, CFG thresholds (`US_STOP`, `LINE_TH`, `LIGHT_TH`, `TELEM`).

## 4) Android Qt app (WiFi)

Folder: `apps/android/`

Requires Qt 6 for Android (NDK/SDK configured).

```bash
cd apps/android
cmake -B build-android -DCMAKE_TOOLCHAIN_FILE=<qt>/lib/cmake/Qt6/qt.toolchain.cmake \
  -DQT_ANDROID_ABIS=arm64-v8a
cmake --build build-android
```

Or open `CMakeLists.txt` in Qt Creator → kit **Android**.

On phone:

1. Connect to WiFi `GroundDrone` / `drone1234`.
2. Open app → host `192.168.4.1`, port `4210` → **Connect**.
3. Drive with the joystick; use STOP / servo / beep as needed.

## Project layout

```
firmware/nanit_drone/     Nanit + NanitLib sketch
firmware/esp8266_bridge/  ESP8266 TCP↔UART bridge
protocol/                 Shared command docs
apps/shared/              DroneProtocol + DroneController (Qt)
apps/desktop/             Serial tester (Qt/QML)
apps/android/             WiFi remote (Qt/QML)
```

## Quick smoke test

1. Power Nanit, open Serial Monitor @ 115200 → expect `OK,READY` and `T,...` frames.
2. Send `PING` → `PONG`; `M,120,120` → drives forward; `STOP`.
3. Power ESP → phone joins SoftAP → Android Connect → same commands over TCP.
