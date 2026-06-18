#include <Arduino.h>
#include "Config.h"
#include "MotorN20.h"
#include "GarisTCRT5000.h"
#include "LaserVL53L0X.h"
#include "Controller.h"
#include "StateMachine.h"

MotorN20 motorLeft(MOTOR_LEFT_PWM_PIN, MOTOR_LEFT_DIR_PIN, MOTOR_LEFT_PWM_CH);
MotorN20 motorRight(MOTOR_RIGHT_PWM_PIN, MOTOR_RIGHT_DIR_PIN, MOTOR_RIGHT_PWM_CH);
GarisTCRT5000 sensorGaris;
LaserVL53L0X sensorLaser;
Controller controller;

StateMachine fsm(motorLeft, motorRight, sensorGaris, sensorLaser, controller);

void setup() {
    Serial.begin(115200);

    motorLeft.begin();
    motorRight.begin();
    sensorGaris.begin();
    controller.begin();

    if (!sensorLaser.begin()) {
        Serial.println("ERROR: Sensor VL53L0X gagal diinisialisasi! Cek wiring I2C.");
    }

    Serial.println("=== Sistem Siap ===");
    Serial.println("Tekan tombol untuk memulai countdown 5 detik...");
}

void loop() {
    fsm.update();

// #ifdef DEBUG_MODE
//     static unsigned long lastPrint = 0;
//     if (millis() - lastPrint >= 200) {
//         lastPrint = millis();

//         const char* stateNames[] = {
//             "IDLE", "CALIBRATION", "SEARCHING", "TRACKING", "ATTACKING", "EVADING"
//         };

//         Serial.print("State: ");
//         Serial.println(stateNames[(int)fsm.getCurrentState()]);
//     }
// #endif
}

// Testing Laser
// void loop() {
//     sensorLaser.update();
//     uint16_t distLeft  = sensorLaser.getDistanceMM(LaserPosition::LEFT);
//     uint16_t distFront = sensorLaser.getDistanceMM(LaserPosition::FRONT);
//     uint16_t distRight = sensorLaser.getDistanceMM(LaserPosition::RIGHT);

//     bool lockLeft  = sensorLaser.isTargetDetected(LaserPosition::LEFT);
//     bool lockFront = sensorLaser.isTargetDetected(LaserPosition::FRONT);
//     bool lockRight = sensorLaser.isTargetDetected(LaserPosition::RIGHT);

//     Serial.print("LEFT: ");
//     Serial.print(distLeft);
//     Serial.print("mm ");
//     Serial.print(lockLeft ? "[TERKUNCI]" : "[kosong]  ");

//     Serial.print(" | FRONT: ");
//     Serial.print(distFront);
//     Serial.print("mm ");
//     Serial.print(lockFront ? "[TERKUNCI]" : "[kosong]  ");

//     Serial.print(" | RIGHT: ");
//     Serial.print(distRight);
//     Serial.print("mm ");
//     Serial.println(lockRight ? "[TERKUNCI]" : "[kosong]");

//     delay(100);
// }

// Testing Sensor Garis
// void loop() {
//     sensorGaris.update();
//     Serial.print("RAW[FL:");
//     Serial.print(digitalRead(LINE_FRONT_LEFT_PIN));
//     Serial.print(" FR:");
//     Serial.print(digitalRead(LINE_FRONT_RIGHT_PIN));
//     Serial.print(" BL:");
//     Serial.print(digitalRead(LINE_BACK_LEFT_PIN));
//     Serial.print(" BR:");
//     Serial.print(digitalRead(LINE_BACK_RIGHT_PIN));
//     Serial.print("]  Terdeteksi[FL:");
//     Serial.print(sensorGaris.isFrontLeftTriggered()  ? "YA " : "tdk");
//     Serial.print(" FR:");
//     Serial.print(sensorGaris.isFrontRightTriggered() ? "YA " : "tdk");
//     Serial.print(" BL:");
//     Serial.print(sensorGaris.isBackLeftTriggered()   ? "YA " : "tdk");
//     Serial.print(" BR:");
//     Serial.print(sensorGaris.isBackRightTriggered()  ? "YA " : "tdk");
//     Serial.print("]  GARIS: ");
//     Serial.println(sensorGaris.isLineDetected() ? "TERDETEKSI " : "aman");

//     delay(100);
// }