#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <VL53L0X.h>

class LaserVL53L0X {
public:
    bool begin();
    void update();
    bool isTargetDetected() const;
    uint16_t getDistanceMM() const;

private:
    VL53L0X _sensor;
    uint16_t _lastDistance;
    bool _targetDetected;
};