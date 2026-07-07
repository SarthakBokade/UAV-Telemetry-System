/*
 * config.h
 * ---------------------------------------------------
 * Central configuration file for the UAV Telemetry System.
 * All pin mappings, thresholds, and network settings are
 * kept here so the rest of the firmware never uses "magic
 * numbers" directly.
 * ---------------------------------------------------
 */

#ifndef CONFIG_H
#define CONFIG_H

// ---------------- WI-FI SETTINGS ----------------
// Set ENABLE_WIFI_TELEMETRY to true to stream telemetry over
// a TCP socket. Set to false to rely on USB Serial only.
#define ENABLE_WIFI_TELEMETRY   true

#define WIFI_SSID               "GCS_Network"
#define WIFI_PASSWORD           "gcs_password123"
#define TCP_SERVER_PORT         5000

// ---------------- I2C BUS (MPU6050 + OLED) ----------------
#define I2C_SDA_PIN             21
#define I2C_SCL_PIN             22

// ---------------- GPS (UART2) ----------------
#define GPS_RX_PIN              16   // ESP32 RX  <- GPS TX
#define GPS_TX_PIN              17   // ESP32 TX  -> GPS RX
#define GPS_BAUD_RATE           9600

// ---------------- BATTERY MONITOR (ADC) ----------------
#define BATTERY_ADC_PIN         34

// Voltage divider: R1 = 10k (top, battery side), R2 = 4.7k (bottom, GND side)
#define DIVIDER_R1              10000.0
#define DIVIDER_R2              4700.0

#define ADC_RESOLUTION          4095.0
#define ADC_REF_VOLTAGE         3.3

// 2S Li-ion pack voltage reference points used for percentage mapping
#define BATTERY_FULL_VOLTAGE    8.4
#define BATTERY_EMPTY_VOLTAGE   6.0
#define LOW_BATTERY_PERCENT     20

// ---------------- STATUS LEDs / BUZZER ----------------
#define GREEN_LED_PIN           2
#define RED_LED_PIN             4
#define BUZZER_PIN              15

// ---------------- OLED DISPLAY ----------------
#define OLED_WIDTH               128
#define OLED_HEIGHT              64
#define OLED_RESET               -1
#define OLED_I2C_ADDRESS          0x3C

// ---------------- TIMING ----------------
#define TELEMETRY_SEND_INTERVAL_MS   1000   // 1 Hz, matches GCS refresh rate
#define DISPLAY_UPDATE_INTERVAL_MS   1000
#define BATTERY_CHECK_INTERVAL_MS    2000

// ---------------- SIMULATION FALLBACKS ----------------
// Used only when real GPS fix is unavailable, so the pipeline
// can still be demonstrated end-to-end on a bench.
#define SIM_START_LATITUDE       18.5204
#define SIM_START_LONGITUDE      73.8567
#define SIM_ALTITUDE_MIN         200.0
#define SIM_ALTITUDE_MAX         250.0

#endif // CONFIG_H
