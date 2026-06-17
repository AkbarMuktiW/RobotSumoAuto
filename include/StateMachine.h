#pragma once
#include <Arduino.h>
#include "MotorN20.h"
#include "GarisTCRT5000.h"
#include "Ultrasonik.h"
#include "LaserVL53L0X.h"
#include "Controller.h"

enum class RobotState : uint8_t {
    IDLE,        // Robot mati
    CALIBRATION, // Countdown 5 detik
    SEARCHING,
    TRACKING,
    ATTACKING,
    EVADING
};

class StateMachine {
public:
    StateMachine(MotorN20& motorLeft, MotorN20& motorRight,
                  GarisTCRT5000& sensorGaris,
                  Ultrasonik& sensorUltrasonik,
                  LaserVL53L0X& sensorLaser,
                  Controller& controller);
    void update();
    RobotState getCurrentState() const;

private:
    MotorN20& _motorLeft;
    MotorN20& _motorRight;
    GarisTCRT5000& _sensorGaris;
    Ultrasonik& _sensorUltrasonik;
    LaserVL53L0X& _sensorLaser;
    Controller& _controller;
    RobotState _currentState;

    enum class EvadeStep { REVERSE, TURN, DONE };
    EvadeStep _evadeStep;
    uint32_t  _evadeStepTimestamp;
    bool      _evadeLineAtFront;
    int       _evadeTurnDirection;

    void handleCalibration();
    void handleSearching();
    void handleTracking();
    void handleAttacking();
    void handleEvading();

    void startEvasion();
    void setMotors(int speedLeft, int speedRight);
    void stopMotors();
};