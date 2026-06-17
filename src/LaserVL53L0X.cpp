#include "LaserVL53L0X.h"
#include "Config.h"

bool LaserVL53L0X::begin() {
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
    Wire.setClock(400000);

    _sensor.setTimeout(500);

    if (!_sensor.init()) {
        return false;
    }

    _sensor.setMeasurementTimingBudget(LASER_TIMING_BUDGET_US);
    _sensor.startContinuous();

    _lastDistance = LASER_SPECTATOR_THRESHOLD_MM + 1;
    _targetDetected = false;

    return true;
}

void LaserVL53L0X::update() {
    if (_sensor.readReg(VL53L0X::RESULT_INTERRUPT_STATUS) & 0x07) {
        uint16_t range = _sensor.readRangeContinuousMillimeters();
        if (_sensor.timeoutOccurred()) {
            _targetDetected = false;
            return;
        }

        _lastDistance = range;
        _targetDetected = (range <= LASER_SPECTATOR_THRESHOLD_MM);
    }
}

bool LaserVL53L0X::isTargetDetected() const {
    return _targetDetected;
}

uint16_t LaserVL53L0X::getDistanceMM() const {
    return _lastDistance;
}