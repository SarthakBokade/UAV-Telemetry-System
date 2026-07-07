/*
 * gps.cpp
 * ---------------------------------------------------
 * Implementation of GPS reading + fallback simulation.
 * ---------------------------------------------------
 */

#include "gps.h"
#include "config.h"
#include <TinyGPS++.h>
#include <HardwareSerial.h>

static TinyGPSPlus gps;
static HardwareSerial gpsSerial(2); // UART2

// Simulation state, used only when there is no real GPS fix
static double simLatitude  = SIM_START_LATITUDE;
static double simLongitude = SIM_START_LONGITUDE;
static double simAltitude  = SIM_ALTITUDE_MIN;

void initGps() {
    gpsSerial.begin(GPS_BAUD_RATE, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
}

// Advances the simulated position slightly, mimicking slow
// drift of a stationary/slow-moving aircraft on the ground.
static void advanceSimulatedPosition() {
    simLatitude  += 0.00003;
    simLongitude += 0.00002;

    simAltitude += 0.5;
    if (simAltitude > SIM_ALTITUDE_MAX) {
        simAltitude = SIM_ALTITUDE_MIN;
    }
}

GpsData readGps() {
    GpsData data;

    // Feed any bytes waiting on UART2 into the TinyGPS++ parser
    while (gpsSerial.available() > 0) {
        gps.encode(gpsSerial.read());
    }

    if (gps.location.isValid() && gps.location.isUpdated()) {
        data.latitude  = gps.location.lat();
        data.longitude = gps.location.lng();
        data.altitude  = gps.altitude.isValid() ? gps.altitude.meters() : SIM_ALTITUDE_MIN;
        data.fixValid  = true;
    } else {
        // No real fix available -- use simulated telemetry so the
        // rest of the pipeline can still be exercised and demoed.
        advanceSimulatedPosition();
        data.latitude  = simLatitude;
        data.longitude = simLongitude;
        data.altitude  = simAltitude;
        data.fixValid  = false;
    }

    return data;
}
