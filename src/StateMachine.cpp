#include "StateMachine.h"
#include "Config.h"

StateMachine::StateMachine(MotorN20& motorLeft, MotorN20& motorRight,
                            GarisTCRT5000& sensorGaris,
                            Ultrasonik& sensorUltrasonik,
                            LaserVL53L0X& sensorLaser,
                            Controller& controller)
    : _motorLeft(motorLeft), _motorRight(motorRight),
      _sensorGaris(sensorGaris),
      _sensorUltrasonik(sensorUltrasonik),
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
    _sensorUltrasonik.update();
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

    bool  laserDetected = _sensorLaser.isTargetDetected();
    uint16_t laserDist   = _sensorLaser.getDistanceMM();

    float distFront = _sensorUltrasonik.getDistanceCM(UltrasonicSide::FRONT);
    float distLeft  = _sensorUltrasonik.getDistanceCM(UltrasonicSide::LEFT);
    float distRight = _sensorUltrasonik.getDistanceCM(UltrasonicSide::RIGHT);

    bool ultrasonicDetected =
        (distFront < ULTRASONIC_DETECTION_RANGE_CM) ||
        (distLeft  < ULTRASONIC_DETECTION_RANGE_CM) ||
        (distRight < ULTRASONIC_DETECTION_RANGE_CM);

    bool attackCondition =
        (laserDetected && laserDist <= LASER_ATTACK_THRESHOLD_MM) ||
        (distFront <= ATTACK_DISTANCE_CM_ULTRASONIC);

    if (attackCondition) {
        _currentState = RobotState::ATTACKING;
    } else if (laserDetected || ultrasonicDetected) {
        _currentState = RobotState::TRACKING;
    } else {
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
    bool laserDetected = _sensorLaser.isTargetDetected();

    float distFront = _sensorUltrasonik.getDistanceCM(UltrasonicSide::FRONT);
    float distLeft  = _sensorUltrasonik.getDistanceCM(UltrasonicSide::LEFT);
    float distRight = _sensorUltrasonik.getDistanceCM(UltrasonicSide::RIGHT);

    if (laserDetected) {
        setMotors(TRACK_SPEED, TRACK_SPEED);
    }
    else if (distFront < ULTRASONIC_DETECTION_RANGE_CM &&
             distFront <= distLeft && distFront <= distRight) {
        setMotors(TRACK_SPEED, TRACK_SPEED);
    }
    else if (distLeft < distRight) {
        setMotors(TRACK_TURN_SPEED_INNER, TRACK_TURN_SPEED_OUTER);
    }
    else {
        setMotors(TRACK_TURN_SPEED_OUTER, TRACK_TURN_SPEED_INNER);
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
    } else {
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
            } else {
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