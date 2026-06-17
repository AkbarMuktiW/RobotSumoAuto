#include "GarisTCRT5000.h"
#include "Config.h"

void GarisTCRT5000::begin() {
    pinMode(LINE_FRONT_LEFT_PIN, INPUT);
    pinMode(LINE_FRONT_RIGHT_PIN, INPUT);
    pinMode(LINE_BACK_LEFT_PIN, INPUT);
    pinMode(LINE_BACK_RIGHT_PIN, INPUT);

    _frontLeft  = false;
    _frontRight = false;
    _backLeft   = false;
    _backRight  = false;
}

void GarisTCRT5000::update() {
    _frontLeft  = (digitalRead(LINE_FRONT_LEFT_PIN)  == LINE_DETECTED_STATE);
    _frontRight = (digitalRead(LINE_FRONT_RIGHT_PIN) == LINE_DETECTED_STATE);
    _backLeft   = (digitalRead(LINE_BACK_LEFT_PIN)   == LINE_DETECTED_STATE);
    _backRight  = (digitalRead(LINE_BACK_RIGHT_PIN)  == LINE_DETECTED_STATE);
}

bool GarisTCRT5000::isLineDetected() const {
    return _frontLeft || _frontRight || _backLeft || _backRight;
}

bool GarisTCRT5000::isFrontLeftTriggered() const  {
    return _frontLeft;
}

bool GarisTCRT5000::isFrontRightTriggered() const {
    return _frontRight;
}

bool GarisTCRT5000::isBackLeftTriggered() const   {
    return _backLeft;
}

bool GarisTCRT5000::isBackRightTriggered() const  {
    return _backRight;
}