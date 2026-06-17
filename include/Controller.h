#pragma once
#include <Arduino.h>

enum class RobotMode : uint8_t {
    OFF,        // Robot mati
    COUNTDOWN,  // Hitung mundur 5 detik
    ACTIVE
};

class Controller {
public:
    void begin();
    void update();

    RobotMode getMode() const;
    unsigned long getCountdownRemainingMs() const;

private:
    bool _lastRawState;
    bool _stableState;
    unsigned long _lastDebounceTime;
    unsigned long _countdownStartTime;
    RobotMode _mode;
};