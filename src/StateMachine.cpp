#include "StateMachine.h"
#include "Config.h"

StateMachine::StateMachine(MotorN20& motorLeft, MotorN20& motorRight,
                            GarisTCRT5000& sensorGaris,
                            LaserVL53L0X& sensorLaser,
                            Controller& controller)
    : _motorLeft(motorLeft), _motorRight(motorRight),
      _sensorGaris(sensorGaris),
      _sensorLaser(sensorLaser),
      _controller(controller),
      _currentState(RobotState::IDLE),
      _evadeStep(EvadeStep::DONE),
      _evadeStepTimestamp(0),
      _evadeLineAtFront(false),
      _evadeTurnDirection(1)
{}

void StateMachine::update() {
    _controller.update();
    _sensorGaris.update();
    _sensorLaser.update();

    RobotMode mode = _controller.getMode();
    if (mode == RobotMode::OFF) {
        _currentState = RobotState::IDLE;
        stopMotors();
        _evadeStep = EvadeStep::DONE;
        return;
    }

    if (mode == RobotMode::COUNTDOWN) {
        _currentState = RobotState::CALIBRATION;
        handleCalibration();
        return;
    }

    if (_sensorGaris.isLineDetected() && _currentState != RobotState::EVADING) {
        startEvasion();
    }

    if (_currentState == RobotState::EVADING) {
        handleEvading();
        return;
    }

    bool frontDetected = _sensorLaser.isTargetDetected(LaserPosition::FRONT);
    bool leftDetected  = _sensorLaser.isTargetDetected(LaserPosition::LEFT);
    bool rightDetected = _sensorLaser.isTargetDetected(LaserPosition::RIGHT);
    if (frontDetected) {
        _currentState = RobotState::ATTACKING;
    }
    else if (leftDetected || rightDetected) {
        _currentState = RobotState::TRACKING;
    }
    else {
        _currentState = RobotState::SEARCHING;
    }

    switch (_currentState) {
        case RobotState::SEARCHING: handleSearching(); break;
        case RobotState::TRACKING:  handleTracking();  break;
        case RobotState::ATTACKING: handleAttacking(); break;
        default: break;
    }
}

RobotState StateMachine::getCurrentState() const {
    return _currentState;
}

// Handler Calibration
void StateMachine::handleCalibration() {
    stopMotors();
    _evadeStep = EvadeStep::DONE;
}

// Handler Searching
void StateMachine::handleSearching() {
    setMotors(SEARCH_SPEED * SEARCH_SPIN_DIRECTION,
              -SEARCH_SPEED * SEARCH_SPIN_DIRECTION);
}

// Handler TRacking
void StateMachine::handleTracking() {
    bool leftDetected  = _sensorLaser.isTargetDetected(LaserPosition::LEFT);
    bool rightDetected = _sensorLaser.isTargetDetected(LaserPosition::RIGHT);

    if (leftDetected && !rightDetected) {
        setMotors(-TRACK_SPIN_SPEED, TRACK_SPIN_SPEED);
    }
    else if (rightDetected && !leftDetected) {
        setMotors(TRACK_SPIN_SPEED, -TRACK_SPIN_SPEED);
    }
    else {
        uint16_t leftDist  = _sensorLaser.getDistanceMM(LaserPosition::LEFT);
        uint16_t rightDist = _sensorLaser.getDistanceMM(LaserPosition::RIGHT);
        if (leftDist <= rightDist) {
            setMotors(-TRACK_SPIN_SPEED, TRACK_SPIN_SPEED);
        }
        else {
            setMotors(TRACK_SPIN_SPEED, -TRACK_SPIN_SPEED);
        }
    }
}

// Hanlder Attacking
void StateMachine::handleAttacking() {
    setMotors(ATTACK_SPEED, ATTACK_SPEED);
}

// Penghindaran garis tepi
void StateMachine::startEvasion() {
    _currentState = RobotState::EVADING;
    _evadeStep = EvadeStep::REVERSE;
    _evadeStepTimestamp = millis();

    bool fl = _sensorGaris.isFrontLeftTriggered();
    bool fr = _sensorGaris.isFrontRightTriggered();
    bool bl = _sensorGaris.isBackLeftTriggered();
    bool br = _sensorGaris.isBackRightTriggered();

    if (fl || fr) {
        _evadeLineAtFront = true;
        _evadeTurnDirection = fl ? 1 : -1;
    }
    else {
        _evadeLineAtFront = false;
        _evadeTurnDirection = bl ? 1 : -1;
    }
}

// Handler Evading
void StateMachine::handleEvading() {
    uint32_t elapsed = millis() - _evadeStepTimestamp;

    switch (_evadeStep) {
        case EvadeStep::REVERSE:
            if (_evadeLineAtFront) {
                setMotors(-EVADE_SPEED, -EVADE_SPEED);
            }
            else {
                setMotors(EVADE_SPEED, EVADE_SPEED);
            }

            if (elapsed >= EVADE_LINEAR_TIME_MS) {
                _evadeStep = EvadeStep::TURN;
                _evadeStepTimestamp = millis();
            }
            break;

        case EvadeStep::TURN:
            setMotors(EVADE_TURN_SPEED * _evadeTurnDirection,
                      -EVADE_TURN_SPEED * _evadeTurnDirection);

            if (elapsed >= EVADE_TURN_TIME_MS) {
                _evadeStep = EvadeStep::DONE;
            }
            break;

        case EvadeStep::DONE:
            _currentState = RobotState::SEARCHING;
            break;
    }
}

void StateMachine::setMotors(int speedLeft, int speedRight) {
    _motorLeft.setSpeed(speedLeft);
    _motorRight.setSpeed(speedRight);
}

void StateMachine::stopMotors() {
    _motorLeft.stop();
    _motorRight.stop();
}