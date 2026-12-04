# Ground Drone Protocol

Line-oriented ASCII protocol shared by Nanit, ESP8266 bridge, desktop serial app, and Android WiFi app.

- Baud (USB Serial / Serial3): **115200** 8N1
- WiFi TCP port: **4210**
- Line ending: `\n` (optional `\r` ignored)
- ESP8266 bridges TCP ↔ Serial3 transparently (same text frames)

## Commands (host → Nanit)

| Command | Args | Description |
|---------|------|-------------|
| `PING` | — | Reply `PONG` |
| `STOP` | — | Stop motors, quiet buzzer |
| `M,<L>,<R>` | `-255..255` | Left / right motor PWM (signed) |
| `S,<angle>` | `0..180` | Servo MG90S angle |
| `B,<state>` | `0` / `1` | Buzzer off / on |
| `BEEP,<ms>` | `1..5000` | Beep for N milliseconds |
| `CFG,US_STOP,<cm>` | `5..200` | Auto-stop distance (0 = disabled) |
| `CFG,LINE_TH,<v>` | `0..1023` | Line sensor analog threshold |
| `CFG,LIGHT_TH,<v>` | `0..1023` | Photoresistor analog threshold |
| `CFG,IR_EN,<0\|1>` | — | Enable IR motion telemetry flag |
| `CFG,TELEM,<ms>` | `50..2000` | Telemetry period |
| `GET` | — | Force one telemetry frame now |
| `INFO` | — | Reply board / firmware info |

Unknown commands → `ERR,unknown,<cmd>`

## Telemetry (Nanit → host)

Periodic frame:

```
T,<us_cm>,<lineL_a>,<lineL_d>,<lineR_a>,<lineR_d>,<light_a>,<light_d>,<ir>,<ax>,<ay>,<az>,<gx>,<gy>,<gz>,<temp_c>,<servo>,<ml>,<mr>
```

| Field | Meaning |
|-------|---------|
| `us_cm` | Ultrasonic distance cm (`-1` if timeout) |
| `lineL_a` / `lineR_a` | Line sensor analog 0..1023 |
| `lineL_d` / `lineR_d` | Line sensor digital 0/1 |
| `light_a` / `light_d` | Photoresistor analog / digital |
| `ir` | IR motion HW-416A 0/1 |
| `ax..gz` | MPU6050 accel (raw) / gyro (raw) |
| `temp_c` | MPU6050 temperature °C ×10 (integer) |
| `servo` | Current servo angle |
| `ml` / `mr` | Current motor commands |

Status / replies:

```
OK,<note>
ERR,<code>,<detail>
PONG
INFO,nanit-drone,1.0.0
CFG,<key>,<value>
```

## Motor sign convention

- Positive = forward
- Negative = reverse
- `0` = coast/stop

Left motors → DRV8833 channel B (`IN3`/`IN4` on `P12_4`/`P12_3`)  
Right motors → DRV8833 channel A (`IN1`/`IN2` on `P1_4`/`P1_3`)
