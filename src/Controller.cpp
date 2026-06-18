#include "Controller.h"
#include "Config.h"

void Controller::begin() {
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    _lastRawState = digitalRead(BUTTON_PIN);
    _stableState  = _lastRawState;
    _lastDebounceTime = 0;
    _countdownStartTime = 0;
    _mode = RobotMode::OFF;
}

void Controller::update() {
    bool raw = digitalRead(BUTTON_PIN);
    // debouncing
    if (raw != _lastRawState) {
        _lastDebounceTime = millis();
        _lastRawState = raw;
    }

    if ((millis() - _lastDebounceTime) > DEBOUNCE_DELAY_MS) {
        if (raw != _stableState) {
            _stableState = raw;
            if (_stableState == LOW) {
                if (_mode == RobotMode::OFF) {
                    _mode = RobotMode::COUNTDOWN;
                    _countdownStartTime = millis();
                }
                else {
                    _mode = RobotMode::OFF;
                }
            }
        }
    }

    if (_mode == RobotMode::COUNTDOWN) {
        if (millis() - _countdownStartTime >= START_DELAY_MS) {
            _mode = RobotMode::ACTIVE;
        }
    }
}

RobotMode Controller::getMode() const {
    return _mode;
}

unsigned long Controller::getCountdownRemainingMs() const {
    if (_mode != RobotMode::COUNTDOWN) {
        return 0;
    }

    unsigned long elapsed = millis() - _countdownStartTime;
    if (elapsed >= START_DELAY_MS) {
        return 0;
    }

    return START_DELAY_MS - elapsed;
}