// #include "Ultrasonik.h"
// #include "Config.h"

// Ultrasonik* Ultrasonik::_instance = nullptr;
// void Ultrasonik::begin() {
//     _instance = this;
//     _trigPins[0] = US_LEFT_TRIG_PIN;  _echoPins[0] = US_LEFT_ECHO_PIN;
//     _trigPins[1] = US_FRONT_TRIG_PIN; _echoPins[1] = US_FRONT_ECHO_PIN;
//     _trigPins[2] = US_RIGHT_TRIG_PIN; _echoPins[2] = US_RIGHT_ECHO_PIN;

//     for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
//         pinMode(_trigPins[i], OUTPUT);
//         digitalWrite(_trigPins[i], LOW);
//         pinMode(_echoPins[i], INPUT);

//         _echoCaptured[i] = false;
//         _echoDuration[i] = 0;
//         _distanceCM[i] = ULTRASONIC_MAX_DISTANCE_CM;
//     }

//     attachInterrupt(digitalPinToInterrupt(_echoPins[0]), isrEchoLeft, CHANGE);
//     attachInterrupt(digitalPinToInterrupt(_echoPins[1]), isrEchoFront, CHANGE);
//     attachInterrupt(digitalPinToInterrupt(_echoPins[2]), isrEchoRight, CHANGE);

//     _activeSensor = 0;
//     _phase = ScanPhase::TRIGGER;
//     _phaseTimestamp = micros();
// }

// void IRAM_ATTR Ultrasonik::isrEchoLeft() {
//     if (_instance) _instance->onEchoChange(0);
// }
// void IRAM_ATTR Ultrasonik::isrEchoFront() {
//     if (_instance) _instance->onEchoChange(1);
// }
// void IRAM_ATTR Ultrasonik::isrEchoRight() {
//     if (_instance) _instance->onEchoChange(2);
// }

// void IRAM_ATTR Ultrasonik::onEchoChange(uint8_t index) {
//     if (digitalRead(_echoPins[index]) == HIGH) {
//         _echoStartTime[index] = micros();
//     } else {
//         _echoDuration[index] = micros() - _echoStartTime[index];
//         _echoCaptured[index] = true;
//     }
// }

// void Ultrasonik::update() {
//     uint32_t now = micros();

//     switch (_phase) {
//         case ScanPhase::TRIGGER:
//             digitalWrite(_trigPins[_activeSensor], HIGH);
//             _phaseTimestamp = now;
//             _phase = ScanPhase::PULSE_WAIT;
//             break;

//         case ScanPhase::PULSE_WAIT:
//             if (now - _phaseTimestamp >= US_TRIGGER_PULSE_US) {
//                 digitalWrite(_trigPins[_activeSensor], LOW);
//                 _echoCaptured[_activeSensor] = false;
//                 _phaseTimestamp = now;
//                 _phase = ScanPhase::ECHO_WAIT;
//             }
//             break;

//         case ScanPhase::ECHO_WAIT:
//             if (_echoCaptured[_activeSensor]) {
//                 float dist = _echoDuration[_activeSensor] * SOUND_SPEED_CM_PER_US / 2.0f;
//                 if (dist > ULTRASONIC_MAX_DISTANCE_CM) {
//                     dist = ULTRASONIC_MAX_DISTANCE_CM;
//                 }
//                 _distanceCM[_activeSensor] = dist;
//                 _activeSensor = (_activeSensor + 1) % SENSOR_COUNT;
//                 _phase = ScanPhase::TRIGGER;
//             }
//             else if (now - _phaseTimestamp >= US_TIMEOUT_US) {
//                 _distanceCM[_activeSensor] = ULTRASONIC_MAX_DISTANCE_CM;
//                 _activeSensor = (_activeSensor + 1) % SENSOR_COUNT;
//                 _phase = ScanPhase::TRIGGER;
//             }
//             break;
//     }
// }

// float Ultrasonik::getDistanceCM(UltrasonicSide side) const {
//     return _distanceCM[static_cast<uint8_t>(side)];
// }