/*
 * battery.cpp
 * ---------------------------------------------------
 * Implementation of battery voltage + percentage estimation.
 * ---------------------------------------------------
 */

#include "battery.h"
#include "config.h"

void initBattery() {
    pinMode(BATTERY_ADC_PIN, INPUT);
}

// Converts a raw ADC reading into the reconstructed battery
// pack voltage, accounting for the resistive divider ratio.
static float calculateBatteryVoltage(int rawAdc) {
    float adcVoltage = (rawAdc / ADC_RESOLUTION) * ADC_REF_VOLTAGE;

    // Divider output = Vin * R2 / (R1 + R2)
    // So Vin = adcVoltage * (R1 + R2) / R2
    float packVoltage = adcVoltage * (DIVIDER_R1 + DIVIDER_R2) / DIVIDER_R2;
    return packVoltage;
}

// Maps pack voltage linearly onto a 0-100% scale between the
// configured empty/full reference points for a 2S Li-ion pack.
static int calculateBatteryPercentage(float voltage) {
    if (voltage >= BATTERY_FULL_VOLTAGE) return 100;
    if (voltage <= BATTERY_EMPTY_VOLTAGE) return 0;

    float range = BATTERY_FULL_VOLTAGE - BATTERY_EMPTY_VOLTAGE;
    float percent = ((voltage - BATTERY_EMPTY_VOLTAGE) / range) * 100.0;
    return (int)percent;
}

BatteryData readBattery() {
    int rawAdc = analogRead(BATTERY_ADC_PIN);

    BatteryData data;
    data.voltage    = calculateBatteryVoltage(rawAdc);
    data.percentage = calculateBatteryPercentage(data.voltage);
    data.isLow      = data.percentage <= LOW_BATTERY_PERCENT;

    return data;
}
