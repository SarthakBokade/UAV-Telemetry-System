/*
 * imu.cpp
 * ---------------------------------------------------
 * Implementation of simple (non-fused) attitude estimation
 * from the MPU6050.
 * ---------------------------------------------------
 */

#include "imu.h"
#include "config.h"
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

static Adafruit_MPU6050 mpu;
static float yawAccumulator = 0.0;
static unsigned long lastImuReadMillis = 0;

bool initImu() {
    if (!mpu.begin()) {
        return false;
    }

    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

    lastImuReadMillis = millis();
    return true;
}

ImuData readImu() {
    sensors_event_t accelEvent, gyroEvent, tempEvent;
    mpu.getEvent(&accelEvent, &gyroEvent, &tempEvent);

    ImuData data;

    float ax = accelEvent.acceleration.x;
    float ay = accelEvent.acceleration.y;
    float az = accelEvent.acceleration.z;

    // Roll and pitch derived directly from gravity vector.
    // Simple trigonometry only -- no filtering applied.
    data.roll  = atan2(ay, az) * 180.0 / PI;
    data.pitch = atan2(-ax, sqrt(ay * ay + az * az)) * 180.0 / PI;

    // Yaw cannot be derived from accelerometer alone (no
    // magnetometer on this board), so it is estimated by
    // integrating the gyroscope Z-axis rate over time.
    // This will drift slowly -- acceptable for a telemetry demo.
    unsigned long now = millis();
    float dt = (now - lastImuReadMillis) / 1000.0;
    lastImuReadMillis = now;

    float gyroZDegPerSec = gyroEvent.gyro.z * 180.0 / PI;
    yawAccumulator += gyroZDegPerSec * dt;

    // Keep yaw within 0-360 for readability
    if (yawAccumulator < 0)    yawAccumulator += 360.0;
    if (yawAccumulator >= 360) yawAccumulator -= 360.0;

    data.yaw = yawAccumulator;

    return data;
}
