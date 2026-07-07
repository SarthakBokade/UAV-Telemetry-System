/*
 * battery.h
 * ---------------------------------------------------
 * Battery voltage monitoring via a resistive divider into
 * the ESP32 ADC. No dedicated battery-monitor IC is used.
 * ---------------------------------------------------
 */

#ifndef BATTERY_H
#define BATTERY_H

#include <Arduino.h>

struct BatteryData {
    float voltage;
    int   percentage;
    bool  isLow;
};

// Configures the ADC pin
void initBattery();

// Reads the divided voltage, reconstructs actual pack voltage,
// and maps it to an approximate percentage.
BatteryData readBattery();

#endif // BATTERY_H
