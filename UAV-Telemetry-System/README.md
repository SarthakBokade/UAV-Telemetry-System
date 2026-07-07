# UAV Telemetry & Ground Control System

An ESP32-based embedded telemetry subsystem that reads onboard flight
sensors (IMU, GPS, battery voltage) and streams live CSV telemetry to
a Python-based Ground Control Station over Wi-Fi (TCP socket) or USB
Serial.

> **Scope note:** This project is the **telemetry subsystem only** —
> one module that would eventually sit inside a complete UAV. It is
> **not** a flight controller, autopilot, or autonomous drone. There
> is no ROS, no computer vision, no PCB, and no cloud backend. It is
> a fully breadboard-based, self-contained embedded systems project.

---

## 1. Project Overview

Real UAVs need a reliable telemetry link that reports vehicle state
(attitude, position, battery health, link quality) back to a ground
operator in real time. This project implements exactly that link, in
isolation, so the embedded architecture, sensor interfacing, and
communication design can be demonstrated cleanly without the
complexity of an actual flight stack.

The ESP32 continuously:
- Reads attitude (roll/pitch/yaw) from an MPU6050 IMU over I2C
- Reads GPS position from a NEO-6M module over UART (with a realistic
  simulated fallback if no GPS fix is available)
- Reads battery voltage via a resistive divider into the ADC
- Assembles all of this into a fixed CSV packet
- Transmits the packet once per second over a Wi-Fi TCP socket (and
  always logs it over USB Serial as a fallback/debug path)
- Displays a minimal status summary on an OLED
- Drives a Green "system running" LED, and a Red LED + buzzer for
  low-battery warnings

A Python/Tkinter Ground Control Station receives and displays the
telemetry stream.

## 2. Objectives

- Demonstrate clean, modular embedded C++ firmware design
- Demonstrate multi-protocol sensor interfacing (I2C, UART, ADC)
- Demonstrate a simple, well-documented telemetry communication link
- Produce an interview-ready, GitHub-ready embedded systems portfolio
  project relevant to UAV/defence-adjacent embedded roles

## 3. Features

- Modular firmware: each sensor/subsystem has its own `.h`/`.cpp` pair
- Non-blocking main loop (no `delay()`-based polling in `loop()`)
- Roll/Pitch computed directly from accelerometer data (no fusion)
- Yaw estimated via simple gyro-Z integration (documented drift)
- Simulated GPS fallback when no real fix is present
- Battery voltage → percentage mapping with automatic low-battery
  warning (Red LED + buzzer)
- Dual telemetry transport: Wi-Fi TCP socket, with Serial always
  active as a guaranteed fallback
- Minimal OLED status screen (battery %, GPS fix, packet count, link)
- Simple, readable CSV packet format — no binary framing, no CRC
- Desktop Ground Control Station (Python + Tkinter) with a
  connect/disconnect control and live-updating fields

## 4. Applications

- Foundation module for a larger UAV avionics/telemetry stack
- Bench test tool for validating IMU/GPS/battery wiring before
  integrating into a full flight platform
- Teaching/reference project for embedded sensor interfacing and
  simple telemetry link design

## 5. Hardware Used

| Component | Qty | Notes |
|---|---|---|
| ESP32 DevKit V1 (ESP-WROOM-32) | 1 | Main microcontroller |
| GY-521 MPU6050 (6-axis IMU) | 1 | I2C |
| u-blox NEO-6M GPS module | 1 | UART, 9600 baud |
| SSD1306 OLED, 0.96", 128x64 | 1 | I2C, optional |
| 10 kΩ resistor | 1 | Battery voltage divider (top) |
| 4.7 kΩ resistor | 1 | Battery voltage divider (bottom) |
| Green LED | 1 | System running indicator |
| Red LED | 1 | Low battery warning |
| 5V Active Buzzer | 1 | Low battery / GPS failure alert |
| LM2596 Buck Converter | 1 | Steps 7.4V pack down to 5V |
| 2-cell Li-ion battery (7.4V) | 1 | Or power via USB |
| Breadboard | 1 | Full build is breadboard-based |
| Male-Female Jumper Wires | ~30 | |
| USB Cable | 1 | Programming + Serial monitor |

## 6. Software Used

- Arduino framework for ESP32 (C++)
- Libraries: `TinyGPS++`, `Adafruit_MPU6050`, `Adafruit_Sensor`,
  `Wire`, `WiFi`, `Adafruit_SSD1306`, `Adafruit_GFX`
- Python 3.x with built-in `tkinter` and `socket` (Ground Station —
  no external Python dependencies required)
- PlatformIO or Arduino IDE for building/flashing

## 7. Pin Connections

| ESP32 Pin | Connected To |
|---|---|
| GPIO21 | MPU6050 SDA / OLED SDA (shared I2C bus) |
| GPIO22 | MPU6050 SCL / OLED SCL (shared I2C bus) |
| GPIO16 (RX2) | GPS TX |
| GPIO17 (TX2) | GPS RX |
| GPIO34 (ADC) | Battery voltage divider midpoint |
| GPIO2 | Green LED (system running) |
| GPIO4 | Red LED (low battery warning) |
| GPIO15 | Active buzzer |
| 5V / GND | Common power rail (from USB or buck converter) |

See `Schematics/circuit_diagram.svg` for the full wiring schematic and
`Images/block_diagram.svg` for the system-level block diagram.

## 8. Working Principle

1. **Sensor acquisition** — Each module (`gps`, `imu`, `battery`)
   independently reads its sensor and returns a plain data struct.
2. **Attitude estimation** — Roll and pitch are computed directly
   from the accelerometer's gravity vector via `atan2`. Yaw is
   estimated by integrating the gyroscope's Z-axis rate over time.
   No Kalman or complementary filtering is used — this is a
   deliberate simplicity choice, with the resulting yaw drift
   documented as a known limitation.
3. **Battery estimation** — The ADC reading is scaled back up
   through the known divider ratio to reconstruct pack voltage,
   then linearly mapped to a 0–100% range between configured
   empty/full reference points for a 2S Li-ion pack.
4. **Packet assembly** — `telemetry.cpp` combines the latest GPS,
   IMU, and battery readings, plus a running packet counter,
   uptime-based timestamp, and Wi-Fi RSSI, into one fixed-format
   CSV line.
5. **Transmission** — The packet is always printed over USB Serial,
   and additionally pushed to any connected TCP client if Wi-Fi is
   up (ESP32 runs as a TCP server; the GCS connects as a client).
6. **Local feedback** — The OLED, LEDs, and buzzer give an
   at-a-glance system status without needing a laptop.
7. **Ground display** — The Python GCS connects over TCP, parses
   each CSV line, and updates a simple Tkinter status panel once
   per second.

## 9. Folder Structure

```
UAV-Telemetry-System/
├── Firmware/
│   ├── main.cpp
│   ├── config.h
│   ├── gps.h / gps.cpp
│   ├── imu.h / imu.cpp
│   ├── battery.h / battery.cpp
│   ├── telemetry.h / telemetry.cpp
│   ├── display.h / display.cpp
│   └── utils.h / utils.cpp
├── GroundStation/
│   └── ground_station.py
├── Schematics/
│   └── circuit_diagram.svg
├── Images/
│   └── block_diagram.svg
├── Documentation/
│   ├── Testing_Procedure.md
│   └── Sample_Telemetry_Output.txt
├── README.md
├── LICENSE
└── .gitignore
```

## 10. Telemetry Packet Format

Fixed CSV format, one packet per line, sent at ~1 Hz:

```
LAT,LON,ALT,ROLL,PITCH,YAW,BATTERY_VOLTAGE,BATTERY_PERCENT,GPSFIX,PACKET,TIME,RSSI
```

| Field | Meaning | Units |
|---|---|---|
| LAT | Latitude | decimal degrees |
| LON | Longitude | decimal degrees |
| ALT | Altitude | meters |
| ROLL | Roll angle | degrees |
| PITCH | Pitch angle | degrees |
| YAW | Yaw angle | degrees |
| BATTERY_VOLTAGE | Reconstructed pack voltage | volts |
| BATTERY_PERCENT | Estimated charge level | % |
| GPSFIX | 1 = real fix, 0 = simulated fallback | boolean |
| PACKET | Monotonically increasing packet counter | integer |
| TIME | Time since boot | HH:MM:SS |
| RSSI | Wi-Fi signal strength | dBm |

Example packet:
```
18.520400,73.856700,201.5,1.24,-0.87,45.32,7.98,82,0,1,00:00:01,-58
```

More sample packets are in `Documentation/Sample_Telemetry_Output.txt`.

## 11. Build Instructions

1. Install the Arduino IDE (or PlatformIO) with ESP32 board support.
2. Install libraries: `TinyGPS++`, `Adafruit MPU6050`,
   `Adafruit Unified Sensor`, `Adafruit SSD1306`, `Adafruit GFX`.
3. Wire the hardware per the pin table in Section 7 and the
   schematic in `Schematics/circuit_diagram.svg`.
4. Open `Firmware/main.cpp` as an Arduino sketch (or as a
   PlatformIO project) — all `.h`/`.cpp` files sit alongside it.
5. Edit `Firmware/config.h` to set your Wi-Fi SSID/password, or set
   `ENABLE_WIFI_TELEMETRY` to `false` for Serial-only operation.
6. Flash to the ESP32 and open the Serial Monitor at 115200 baud.
7. On your laptop, run:
   ```
   python3 GroundStation/ground_station.py
   ```
8. Enter the ESP32's IP address (printed on boot) and port `5000`,
   then click **Connect**.

## 12. Testing Procedure

See `Documentation/Testing_Procedure.md` for the full bench test
checklist (boot test, I2C test, GPS test, battery discharge test,
Wi-Fi/Serial telemetry test, OLED test, and endurance test).

## 13. Future Scope

- LoRa-based long-range telemetry link (replacing/supplementing Wi-Fi)
- BMP280 barometric altitude sensor for more accurate altitude data
- MicroSD-based onboard flight data logger
- Integration with a Pixhawk-based flight controller as the
  authoritative telemetry source
- Return-To-Home telemetry support (status reporting only)

## 14. References

- Espressif ESP32 Technical Reference Manual
- InvenSense MPU6050 Register Map and Datasheet
- u-blox NEO-6 GPS Module Data Sheet
- TinyGPS++ library documentation
- Adafruit SSD1306 / GFX / MPU6050 library documentation
