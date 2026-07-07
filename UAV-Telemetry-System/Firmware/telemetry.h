/*
 * telemetry.h
 * ---------------------------------------------------
 * Builds the CSV telemetry packet and transmits it over
 * Wi-Fi (TCP socket) and/or USB Serial.
 *
 * Packet format (fixed, CSV, no binary framing):
 * LAT,LON,ALT,ROLL,PITCH,YAW,BATTERY_VOLTAGE,BATTERY_PERCENT,GPSFIX,PACKET,TIME,RSSI
 * ---------------------------------------------------
 */

#ifndef TELEMETRY_H
#define TELEMETRY_H

#include <Arduino.h>
#include "gps.h"
#include "imu.h"
#include "battery.h"

// Initializes Wi-Fi (if enabled) and starts the TCP server
void initTelemetry();

// Returns true if a GCS client is currently connected via Wi-Fi
bool isGcsConnected();

// Builds the CSV packet from current sensor readings
String buildTelemetryPacket(const GpsData &gps, const ImuData &imu,
                             const BatteryData &battery,
                             unsigned long packetNumber, int rssi);

// Sends the packet over Wi-Fi (if connected) and Serial
void sendTelemetryPacket(const String &packet);

// Must be called periodically to accept new GCS TCP clients
void handleTelemetryConnections();

#endif // TELEMETRY_H
