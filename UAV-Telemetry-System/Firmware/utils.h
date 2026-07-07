/*
 * utils.h
 * ---------------------------------------------------
 * Small shared helper functions used across modules:
 * timestamp formatting, RSSI reading, and LED/buzzer control.
 * ---------------------------------------------------
 */

#ifndef UTILS_H
#define UTILS_H

#include <Arduino.h>

// Returns elapsed time since boot formatted as HH:MM:SS
String getFormattedTimestamp();

// Returns current Wi-Fi RSSI in dBm, or a simulated value if
// Wi-Fi is not connected.
int getSignalStrength();

// Sets up LED and buzzer GPIOs
void initStatusIndicators();

// Simple wrappers for status indicators
void setGreenLed(bool state);
void setRedLed(bool state);
void soundBuzzer(bool state);

#endif // UTILS_H
