#pragma once
#include <Arduino.h>

class GarisTCRT5000 {
public:
    void begin();
    void update();

    bool isLineDetected() const;
    bool isFrontLeftTriggered() const;
    bool isFrontRightTriggered() const;
    bool isBackLeftTriggered() const;
    bool isBackRightTriggered() const;

private:
    bool _frontLeft;
    bool _frontRight;
    bool _backLeft;
    bool _backRight;
};