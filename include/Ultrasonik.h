// #pragma once
// #include <Arduino.h>

// enum class UltrasonicSide : uint8_t {
//     LEFT  = 0,
//     FRONT = 1,
//     RIGHT = 2
// };

// class Ultrasonik {
// public:
//     void begin();
//     void update();
//     float getDistanceCM(UltrasonicSide side) const;

// private:
//     static const uint8_t SENSOR_COUNT = 3;
//     enum class ScanPhase {
//         TRIGGER,
//         PULSE_WAIT,
//         ECHO_WAIT
//     };

//     uint8_t _trigPins[SENSOR_COUNT];
//     uint8_t _echoPins[SENSOR_COUNT];

//     volatile uint32_t _echoStartTime[SENSOR_COUNT];
//     volatile uint32_t _echoDuration[SENSOR_COUNT];
//     volatile bool     _echoCaptured[SENSOR_COUNT];
//     float _distanceCM[SENSOR_COUNT];

//     uint8_t   _activeSensor;
//     ScanPhase _phase;
//     uint32_t  _phaseTimestamp;

//     static Ultrasonik* _instance;
//     static void IRAM_ATTR isrEchoLeft();
//     static void IRAM_ATTR isrEchoFront();
//     static void IRAM_ATTR isrEchoRight();

//     void onEchoChange(uint8_t index);
// };