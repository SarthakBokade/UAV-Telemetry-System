/*
 * main.cpp
 * ---------------------------------------------------
 * UAV Telemetry & Ground Control System
 * ---------------------------------------------------
 * Top-level firmware entry point. Initializes every module
 * and runs a non-blocking main loop that:
 *   1. Reads GPS, IMU, and battery data
 *   2. Checks battery status and drives LED/buzzer warnings
 *   3. Builds and sends the CSV telemetry packet (1 Hz)
 *   4. Updates the OLED status display
 *
 * This firmware is intentionally simple: it demonstrates
 * clean modular embedded architecture, not autonomy or
 * flight control. See README.md for full project scope.
 * ---------------------------------------------------
 */

#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "gps.h"
#include "imu.h"
#include "battery.h"
#include "telemetry.h"
#include "display.h"
#include "utils.h"

static unsigned long packetCounter = 0;
static unsigned long lastTelemetrySend = 0;
static unsigned long lastDisplayUpdate = 0;
static unsigned long lastBatteryCheck = 0;

// Cached latest readings, shared between the periodic tasks below
static GpsData     latestGps;
static ImuData     latestImu;
static BatteryData latestBattery;

void setup() {
    Serial.begin(115200);
    delay(200);

    Serial.println("=================================");
    Serial.println(" UAV Telemetry & Ground Control ");
    Serial.println(" System - Boot Sequence Starting ");
    Serial.println("=================================");

    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

    initStatusIndicators();
    initGps();
    initBattery();

    if (!initImu()) {
        Serial.println("WARNING: MPU6050 not detected. Check wiring.");
    } else {
        Serial.println("MPU6050 initialized.");
    }

    if (!initDisplay()) {
        Serial.println("NOTE: OLED not detected (optional component). Continuing without it.");
    } else {
        Serial.println("OLED initialized.");
    }

    initTelemetry();

    // Green LED indicates the system has completed boot and is running
    setGreenLed(true);

    Serial.println("Boot complete. Entering main loop.");
    Serial.println("LAT,LON,ALT,ROLL,PITCH,YAW,BATTERY_VOLTAGE,BATTERY_PERCENT,GPSFIX,PACKET,TIME,RSSI");
}

// Reads all sensors once and caches the results
static void updateSensorReadings() {
    latestGps     = readGps();
    latestImu     = readImu();
    latestBattery = readBattery();
}

// Drives the Red LED + buzzer if battery is low, clears them otherwise
static void handleBatteryWarning() {
    if (latestBattery.isLow) {
        setRedLed(true);
        soundBuzzer(true);
    } else {
        setRedLed(false);
        soundBuzzer(false);
    }
}

void loop() {
    // Accept/maintain the Wi-Fi TCP connection from the GCS
    handleTelemetryConnections();

    unsigned long now = millis();

    // --- Battery check (also drives LED/buzzer warnings) ---
    if (now - lastBatteryCheck >= BATTERY_CHECK_INTERVAL_MS) {
        lastBatteryCheck = now;
        latestBattery = readBattery();
        handleBatteryWarning();
    }

    // --- Telemetry packet build + send (1 Hz) ---
    if (now - lastTelemetrySend >= TELEMETRY_SEND_INTERVAL_MS) {
        lastTelemetrySend = now;

        updateSensorReadings();
        packetCounter++;

        int rssi = getSignalStrength();
        String packet = buildTelemetryPacket(latestGps, latestImu, latestBattery,
                                              packetCounter, rssi);
        sendTelemetryPacket(packet);
    }

    // --- OLED status refresh (1 Hz) ---
    if (now - lastDisplayUpdate >= DISPLAY_UPDATE_INTERVAL_MS) {
        lastDisplayUpdate = now;
        updateDisplay(latestBattery.percentage, latestGps.fixValid,
                      packetCounter, isGcsConnected());
    }
}
