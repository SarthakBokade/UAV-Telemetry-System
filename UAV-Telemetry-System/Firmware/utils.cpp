/*
 * utils.cpp
 * ---------------------------------------------------
 * Implementation of shared helper functions.
 * ---------------------------------------------------
 */

#include "utils.h"
#include "config.h"
#include <WiFi.h>

String getFormattedTimestamp() {
    unsigned long totalSeconds = millis() / 1000;

    unsigned int hours   = (totalSeconds / 3600) % 24;
    unsigned int minutes = (totalSeconds / 60) % 60;
    unsigned int seconds = totalSeconds % 60;

    char buffer[9];
    snprintf(buffer, sizeof(buffer), "%02u:%02u:%02u", hours, minutes, seconds);
    return String(buffer);
}

int getSignalStrength() {
    if (WiFi.status() == WL_CONNECTED) {
        return WiFi.RSSI();
    }

    // Simulated RSSI when Wi-Fi is not connected, so the telemetry
    // packet always has a realistic value for demonstration purposes.
    return -60 + (random(-8, 8));
}

void initStatusIndicators() {
    pinMode(GREEN_LED_PIN, OUTPUT);
    pinMode(RED_LED_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    digitalWrite(GREEN_LED_PIN, LOW);
    digitalWrite(RED_LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
}

void setGreenLed(bool state) {
    digitalWrite(GREEN_LED_PIN, state ? HIGH : LOW);
}

void setRedLed(bool state) {
    digitalWrite(RED_LED_PIN, state ? HIGH : LOW);
}

void soundBuzzer(bool state) {
    digitalWrite(BUZZER_PIN, state ? HIGH : LOW);
}
