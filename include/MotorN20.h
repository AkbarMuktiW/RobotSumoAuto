#pragma once
#include <Arduino.h>

class MotorN20 {
public:
    MotorN20(uint8_t pwmPin, uint8_t dirPin, uint8_t pwmChannel);

    void begin();
    void setSpeed(int speed);
    void stop();

private:
    uint8_t _pwmPin;
    uint8_t _dirPin;
    uint8_t _pwmChannel;
};