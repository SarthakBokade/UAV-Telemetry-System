/*
 * gps.h
 * ---------------------------------------------------
 * GPS module interface (u-blox NEO-6M over UART2, parsed
 * with TinyGPS++). Falls back to simulated coordinates if
 * no valid GPS fix is available, so the system can still be
 * demonstrated indoors / on a bench.
 * ---------------------------------------------------
 */

#ifndef GPS_H
#define GPS_H

#include <Arduino.h>

struct GpsData {
    double latitude;
    double longitude;
    double altitude;
    bool   fixValid;
};

// Initializes UART2 for the GPS module
void initGps();

// Reads and parses any available GPS data, updates internal
// simulated fallback state, and returns the latest reading.
GpsData readGps();

#endif // GPS_H
