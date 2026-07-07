/*
 * display.cpp
 * ---------------------------------------------------
 * Implementation of the minimal OLED status screen.
 * ---------------------------------------------------
 */

#include "display.h"
#include "config.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

static Adafruit_SSD1306 oled(OLED_WIDTH, OLED_HEIGHT, &Wire, OLED_RESET);
static bool displayAvailable = false;

bool initDisplay() {
    displayAvailable = oled.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDRESS);

    if (displayAvailable) {
        oled.clearDisplay();
        oled.setTextColor(SSD1306_WHITE);
        oled.setTextSize(1);
        oled.println("UAV Telemetry System");
        oled.display();
    }

    return displayAvailable;
}

void updateDisplay(int batteryPercent, bool gpsFix, unsigned long packetCount, bool connected) {
    if (!displayAvailable) {
        return; // OLED is optional -- skip silently if not present
    }

    oled.clearDisplay();
    oled.setCursor(0, 0);
    oled.setTextSize(1);

    oled.print("Battery: ");
    oled.print(batteryPercent);
    oled.println(" %");

    oled.print("GPS Fix: ");
    oled.println(gpsFix ? "YES" : "NO");

    oled.print("Packets: ");
    oled.println(packetCount);

    oled.print("Link: ");
    oled.println(connected ? "CONNECTED" : "OFFLINE");

    oled.display();
}
