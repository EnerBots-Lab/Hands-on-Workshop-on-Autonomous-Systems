# Self Balancing Bot
Two-wheel self-balancing bot using an Arduino Uno R4 WiFi 

| Function | Pin |
|---|---|
| Motor A (PWM / IN1 / IN2) | D5 / D11 / D10 |
| Motor B (PWM / IN3 / IN4) | D6 / D9 / D8 |
| MPU6050 SDA / SCL | A4 / A5 |

Power the motors and Arduino from a battery with a shared GND.

## Files

- `SBB.ino`: main sketch
- `Telemetry.h`: WiFi/UDP telemetry (must be in the same folder as `SBB.ino`)
- `Telemetry.cpp`: WiFi/UDP telemetry (must be in the same folder as `SBB.ino`)

## Setup

1. Edit the config at the top of `SBB.ino`:
   ```cpp
   const char* WIFI_SSID     = "";
   const char* WIFI_PASSWORD = "";
   IPAddress LAPTOP_IP(192, 168, 0, 1);   // receiver IP
   const uint16_t LAPTOP_PORT = 9870;     // receiver port
   const uint16_t TELEMETRY_RATE = 20;    // telemetry rate
   ```
2. **Calibrate:** set `CALIBRATION_MODE 1`, upload, and keep the robot still and upright. The LED blinks twice when the gyro bias is saved to EEPROM.
3. **Run:** set `CALIBRATION_MODE 0` and upload again.

Recalibrate whenever the MPU6050 is remounted or replaced.

## Telemetry

The bot sends UDP packets to `LAPTOP_IP:LAPTOP_PORT`. Each packet carries:

`tiltAngle`, `axF`, `azF`, `gyF`, `pwmOut`

The packet format is defined in `Telemetry.h`. On the laptop, allow the port through the firewall and make sure both devices are on the same network.

## Tuning

Gains and limits are constants in `SBB.ino`:

- `Kp`, `Ki`, `Kd`: PID gains
- `MOTOR_DIR`, `GYRO_SIGN`: flip to ±1 if the wheels or tilt direction are reversed
- `MOTOR_B_CF`: motor speed balance (0 to 1)
- `MIN_PWM`: motor dead-zone offset

Set `DEBUG 1` for a serial CSV stream (115200 baud).

## LED Codes

| Pattern | Meaning |
|---|---|
| 200 ms on / 200 ms off | MPU6050 not found |
| 500 ms on / 1000 ms off | No calibration in EEPROM |
| 1000 ms on / 500 ms off | First IMU read failed |

## Safety

- Motors cut out beyond ±40° tilt.
- A 500 ms watchdog reboots the board if IMU reads stop.