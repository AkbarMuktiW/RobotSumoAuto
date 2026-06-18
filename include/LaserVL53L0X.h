#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <VL53L0X.h>

// ADD: Enum class (perubahan dari menghapus ultrasonik)
enum class LaserPosition : uint8_t {
    LEFT = 0,
    FRONT = 1,
    RIGHT = 2
};

class LaserVL53L0X {
public:
    bool begin();
    void update();
    bool isTargetDetected(LaserPosition position) const;
    uint16_t getDistanceMM(LaserPosition position) const;

private:
    static const uint8_t SENSOR_COUNT = 3;
    VL53L0X _sensor[SENSOR_COUNT];
    uint8_t _xshutPins[SENSOR_COUNT];
    uint8_t _i2cAddresses[SENSOR_COUNT];
    uint16_t _lastDistance[SENSOR_COUNT];
    bool _targetDetected[SENSOR_COUNT];
    static uint8_t indexOf(LaserPosition position);
};