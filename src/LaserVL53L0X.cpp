#include "LaserVL53L0X.h"
#include "Config.h"

bool LaserVL53L0X::begin() {
    _xshutPins[0] = LASER_LEFT_XSHUT_PIN;
    _xshutPins[1] = LASER_FRONT_XSHUT_PIN;
    _xshutPins[2] = LASER_RIGHT_XSHUT_PIN;

    _i2cAddresses[0] = LASER_LEFT_I2C_ADDRESS;
    _i2cAddresses[1] = LASER_FRONT_I2C_ADDRESS;
    _i2cAddresses[2] = LASER_RIGHT_I2C_ADDRESS;

    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
    Wire.setClock(400000);

    for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
        pinMode(_xshutPins[i], OUTPUT);
        digitalWrite(_xshutPins[i], LOW);
    }
    delay(LASER_BOOT_DELAY_MS);

    bool allSensorsOk = true;
    for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
        digitalWrite(_xshutPins[i], HIGH);
        delay(LASER_BOOT_DELAY_MS);
        _sensor[i].setTimeout(500);

        if (!_sensor[i].init()) {
                allSensorsOk = false;
                digitalWrite(_xshutPins[i], LOW);
                continue;
            }
        _sensor[i].setAddress(_i2cAddresses[i]);
        _sensor[i].setMeasurementTimingBudget(LASER_TIMING_BUDGET_US);
        _sensor[i].startContinuous();
        _lastDistance[i]   = LASER_SPECTATOR_THRESHOLD_MM + 1;
        _targetDetected[i] = false;
    }

    return allSensorsOk;
}

void LaserVL53L0X::update() {
    for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
        if (_sensor[i].readReg(VL53L0X::RESULT_INTERRUPT_STATUS) & 0x07) {
            uint16_t range = _sensor[i].readRangeContinuousMillimeters();
            if (_sensor[i].timeoutOccurred()) {
                _targetDetected[i] = false;
                continue;
            }
            _lastDistance[i] = range;
            _targetDetected[i] = (range <= LASER_SPECTATOR_THRESHOLD_MM);
        }
    }
}

bool LaserVL53L0X::isTargetDetected(LaserPosition position) const {
    return _targetDetected[indexOf(position)];
}

uint16_t LaserVL53L0X::getDistanceMM(LaserPosition position) const {
    return _lastDistance[indexOf(position)];
}

uint8_t LaserVL53L0X::indexOf(LaserPosition position) {
    return static_cast<uint8_t>(position);
}