/*
 * display.h
 * ---------------------------------------------------
 * Minimal OLED status display (SSD1306, 128x64, I2C).
 * Shares the I2C bus with the MPU6050.
 * ---------------------------------------------------
 */

#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>

// Initializes the SSD1306 OLED. Returns false if not found
// (display is optional -- firmware continues without it).
bool initDisplay();

// Refreshes the OLED with the four required fields only:
// Battery %, GPS Fix, Packets Sent, Connection Status.
void updateDisplay(int batteryPercent, bool gpsFix, unsigned long packetCount, bool connected);

#endif // DISPLAY_H
