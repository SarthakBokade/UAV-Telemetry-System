/*
 * telemetry.cpp
 * ---------------------------------------------------
 * Implementation of telemetry packet construction and
 * transmission over Wi-Fi TCP socket and/or USB Serial.
 * ---------------------------------------------------
 */

#include "telemetry.h"
#include "config.h"
#include "utils.h"
#include <WiFi.h>

static WiFiServer tcpServer(TCP_SERVER_PORT);
static WiFiClient gcsClient;

void initTelemetry() {
#if ENABLE_WIFI_TELEMETRY
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    Serial.print("Connecting to Wi-Fi");
    unsigned long startAttempt = millis();

    // Wait up to 10 seconds for connection, then continue regardless --
    // Serial telemetry will still work even without Wi-Fi.
    while (WiFi.status() != WL_CONNECTED && (millis() - startAttempt) < 10000) {
        delay(300);
        Serial.print(".");
    }
    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
        Serial.print("Wi-Fi connected. IP address: ");
        Serial.println(WiFi.localIP());
        tcpServer.begin();
        Serial.print("TCP telemetry server started on port ");
        Serial.println(TCP_SERVER_PORT);
    } else {
        Serial.println("Wi-Fi connection failed. Falling back to Serial-only telemetry.");
    }
#else
    Serial.println("Wi-Fi telemetry disabled. Using Serial-only telemetry.");
#endif
}

void handleTelemetryConnections() {
#if ENABLE_WIFI_TELEMETRY
    if (WiFi.status() != WL_CONNECTED) {
        return;
    }

    // Accept a new GCS client if none is currently connected
    if (!gcsClient || !gcsClient.connected()) {
        WiFiClient newClient = tcpServer.available();
        if (newClient) {
            gcsClient = newClient;
            Serial.println("Ground Control Station connected.");
        }
    }
#endif
}

bool isGcsConnected() {
#if ENABLE_WIFI_TELEMETRY
    return gcsClient && gcsClient.connected();
#else
    return false;
#endif
}

String buildTelemetryPacket(const GpsData &gps, const ImuData &imu,
                             const BatteryData &battery,
                             unsigned long packetNumber, int rssi) {
    String packet = "";

    packet += String(gps.latitude, 6);       packet += ",";
    packet += String(gps.longitude, 6);      packet += ",";
    packet += String(gps.altitude, 1);       packet += ",";
    packet += String(imu.roll, 2);           packet += ",";
    packet += String(imu.pitch, 2);          packet += ",";
    packet += String(imu.yaw, 2);            packet += ",";
    packet += String(battery.voltage, 2);    packet += ",";
    packet += String(battery.percentage);    packet += ",";
    packet += (gps.fixValid ? "1" : "0");    packet += ",";
    packet += String(packetNumber);          packet += ",";
    packet += getFormattedTimestamp();       packet += ",";
    packet += String(rssi);

    return packet;
}

void sendTelemetryPacket(const String &packet) {
    // Always log to Serial -- useful for debugging and as the
    // guaranteed fallback transport.
    Serial.println(packet);

#if ENABLE_WIFI_TELEMETRY
    if (isGcsConnected()) {
        gcsClient.println(packet);
    }
#endif
}
