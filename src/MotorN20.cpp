#include "MotorN20.h"
#include "Config.h"

MotorN20::MotorN20(uint8_t pwmPin, uint8_t dirPin, uint8_t pwmChannel)
    : _pwmPin(pwmPin), _dirPin(dirPin), _pwmChannel(pwmChannel) {}

void MotorN20::begin() {
    pinMode(_dirPin, OUTPUT);
    digitalWrite(_dirPin, LOW);
    ledcSetup(_pwmChannel, PWM_FREQUENCY, PWM_RESOLUTION);
    ledcAttachPin(_pwmPin, _pwmChannel);
    ledcWrite(_pwmChannel, 0);
}

void MotorN20::setSpeed(int speed) {
    speed = constrain(speed, -255, 255);
    if (speed >= 0) {
        digitalWrite(_dirPin, HIGH);
        ledcWrite(_pwmChannel, speed);
    }
    else {
        // duty cycle
        digitalWrite(_dirPin, LOW);
        ledcWrite(_pwmChannel, -speed);
    }
}

void MotorN20::stop() {
    setSpeed(0);
}