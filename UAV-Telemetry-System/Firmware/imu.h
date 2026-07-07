/*
 * imu.h
 * ---------------------------------------------------
 * MPU6050 (6-axis IMU) interface. Computes Roll and Pitch
 * directly from accelerometer readings, and Yaw by simple
 * integration of the gyroscope Z-axis rate.
 *
 * NOTE: No sensor fusion (Kalman / complementary filter) is
 * used, by design. Yaw will drift slowly over time since the
 * MPU6050 has no magnetometer -- this is a known and accepted
 * limitation for this telemetry-only subsystem.
 * ---------------------------------------------------
 */

#ifndef IMU_H
#define IMU_H

#include <Arduino.h>

struct ImuData {
    float roll;   // degrees
    float pitch;  // degrees
    float yaw;    // degrees
};

// Initializes the MPU6050 over I2C
bool initImu();

// Reads accelerometer/gyroscope data and computes roll, pitch, yaw
ImuData readImu();

#endif // IMU_H
