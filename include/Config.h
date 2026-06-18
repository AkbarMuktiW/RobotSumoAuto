#pragma once
#include <Arduino.h>

// ---------------- PIN MOTOR DRIVER ----------------
#define MOTOR_LEFT_PWM_PIN   25
#define MOTOR_LEFT_DIR_PIN   26
#define MOTOR_LEFT_PWM_CH    0   // pwm motor kiri

#define MOTOR_RIGHT_PWM_PIN  32
#define MOTOR_RIGHT_DIR_PIN  33
#define MOTOR_RIGHT_PWM_CH   1   // pwm motor kanan

#define PWM_FREQUENCY        5000
#define PWM_RESOLUTION       8 // bit

// ---------------- PIN SENSOR GARIS (TCRT5000) ----------------
#define LINE_FRONT_LEFT_PIN  34
#define LINE_FRONT_RIGHT_PIN 35
#define LINE_BACK_LEFT_PIN   36
#define LINE_BACK_RIGHT_PIN  39

// Sesuain sama kalibrasi
#define LINE_DETECTED_STATE  HIGH

// ---------------- PIN SENSOR ULTRASONIK (HC-SR04 x3) ----------------
// #define US_LEFT_TRIG_PIN   5
// #define US_LEFT_ECHO_PIN   18
// #define US_FRONT_TRIG_PIN  19
// #define US_FRONT_ECHO_PIN  23
// #define US_RIGHT_TRIG_PIN  13
// #define US_RIGHT_ECHO_PIN  14

// #define US_TRIGGER_PULSE_US     10
// #define US_TIMEOUT_US           4000
// #define SOUND_SPEED_CM_PER_US   0.0343f
// #define ULTRASONIC_MAX_DISTANCE_CM     50.0f
// #define ULTRASONIC_DETECTION_RANGE_CM  30.0f

// ---------------- PIN SENSOR LASER (VL53L0X via I2C) ----------------
#define I2C_SDA_PIN 21
#define I2C_SCL_PIN 22

#define LASER_LEFT_XSHUT_PIN  5
#define LASER_FRONT_XSHUT_PIN 19
#define LASER_RIGHT_XSHUT_PIN 13

#define LASER_LEFT_I2C_ADDRESS  0x30
#define LASER_FRONT_I2C_ADDRESS 0x31
#define LASER_RIGHT_I2C_ADDRESS 0x32

// setup
#define LASER_BOOT_DELAY_MS 10
#define LASER_TIMING_BUDGET_US 20000

// Luas arena 77cm, lebih dari itu abaikan
#define LASER_SPECTATOR_THRESHOLD_MM 800

// ---------------- PIN TOMBOL KONTROL ----------------
#define BUTTON_PIN        27
#define DEBOUNCE_DELAY_MS 50
#define START_DELAY_MS    5000

// ---------------- KECEPATAN MOTOR (0-255) ----------------
#define SEARCH_SPEED            150
#define SEARCH_SPIN_DIRECTION   1

#define TRACK_SPIN_SPEED        210

#define ATTACK_SPEED            255  // full power

#define EVADE_SPEED             220  // menghindar
#define EVADE_TURN_SPEED        200

// ---------------- TIMING SEKUENS EVADING (ms) ----------------
#define EVADE_LINEAR_TIME_MS  250  // durasi mundur/maju menjauhi garis
#define EVADE_TURN_TIME_MS    350  // durasi memutar arah setelah menjauh