# Testing Procedure

A step-by-step bench test sequence used to validate the telemetry
subsystem before considering it "portfolio ready."

## 1. Power-On / Boot Test
1. Connect ESP32 via USB.
2. Open Serial Monitor at 115200 baud.
3. Confirm the boot banner prints and Green LED turns on.
4. Confirm the module init lines (MPU6050 / OLED) report success
   or a clear warning if not wired.

## 2. I2C Bus Test (MPU6050 + OLED)
1. Run an I2C scanner sketch (or check the init log) to confirm
   the MPU6050 (0x68) and OLED (0x3C) are detected on GPIO21/22.
2. Tilt the breadboard by hand and confirm Roll/Pitch values in
   the Serial output change accordingly.
3. Confirm Yaw slowly drifts when the board is rotated flat and
   yawed — expected, since no magnetometer fusion is used.

## 3. GPS Test
1. With the NEO-6M outdoors and a clear sky view, wait 30-60s
   for a fix.
2. Confirm GPSFIX transitions from 0 to 1 and Latitude/Longitude
   settle to real coordinates.
3. Indoors (no fix), confirm the firmware falls back to smoothly
   incrementing simulated coordinates rather than freezing or
   sending garbage values.

## 4. Battery Monitoring Test
1. Measure the actual pack voltage with a multimeter.
2. Compare against BATTERY_VOLTAGE printed over Serial — should
   be within +/-0.1V given divider tolerances.
3. Use a variable bench supply (or let the pack discharge) to
   bring the reading below the 20% threshold.
4. Confirm Red LED turns on and buzzer sounds automatically.

## 5. Wi-Fi Telemetry Test
1. Confirm ESP32 connects to Wi-Fi and prints its IP address.
2. Launch `GroundStation/ground_station.py`, enter that IP and
   port 5000, click Connect.
3. Confirm the status indicator turns green and telemetry fields
   populate and refresh roughly once per second.
4. Disconnect Wi-Fi (e.g., power off the router) and confirm the
   GCS indicator turns red, then reconnect and confirm it recovers.

## 6. Serial Fallback Test
1. With Wi-Fi disabled (`ENABLE_WIFI_TELEMETRY false` in config.h),
   rebuild and flash.
2. Confirm CSV packets still print correctly over Serial at 1 Hz.

## 7. OLED Display Test
1. Confirm the OLED shows Battery %, GPS Fix, Packet count, and
   Link status, and that all four update every second.
2. Unplug the OLED and confirm the firmware continues running
   normally (OLED is optional, not a dependency).

## 8. Endurance Test
1. Let the system run continuously for at least 30 minutes.
2. Confirm the packet counter increments without gaps or resets,
   and that Yaw drift stays within a reasonable bound for a
   short bench session.
