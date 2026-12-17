#pragma once

#include <Arduino.h>

// Pin map (Raspberry Pi Pico / RP2040)
static const uint8_t PIN_I2C_SDA = 4;        // GP4, I2C0 SDA -> AS7262
static const uint8_t PIN_I2C_SCL = 5;        // GP5, I2C0 SCL -> AS7262
static const uint8_t PIN_SERVO_FEEDER = 2;   // GP2, 360 deg continuous (feeding)
static const uint8_t PIN_SERVO_GATE = 3;     // GP3, 180 deg positional (sorting gate)
static const uint8_t PIN_LED_ONBOARD = 25;   // Pico built-in LED (failsafe signal)

// AS7262 spectral sensor (I2C)
static const uint8_t  AS7262_I2C_ADDR = 0x49;
static const uint32_t I2C_CLOCK_HZ    = 100000;  // 100 kHz is enough for AS7262

// Cycle timing — acceptance criterion: full cycle <= 5 s
static const unsigned long CYCLE_TIMEOUT_MS = 5000;

// Servo pulse widths (arduino-pico Servo defaults: 540-2400 us)
static const int SERVO_PULSE_MIN_US   = 540;
static const int SERVO_PULSE_MAX_US   = 2400;
static const int SERVO_FEEDER_STOP_US = 1500;  // ~1500 us = stop for a continuous servo
