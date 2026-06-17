#include <Arduino.h>
#include "Config.h"
#include "MotorN20.h"
#include "GarisTCRT5000.h"
#include "Ultrasonik.h"
#include "LaserVL53L0X.h"
#include "Controller.h"
#include "StateMachine.h"

// MotorN20 motorLeft(MOTOR_LEFT_PWM_PIN, MOTOR_LEFT_DIR_PIN, MOTOR_LEFT_PWM_CH);
// MotorN20 motorRight(MOTOR_RIGHT_PWM_PIN, MOTOR_RIGHT_DIR_PIN, MOTOR_RIGHT_PWM_CH);
// GarisTCRT5000 sensorGaris;
// Ultrasonik sensorUltrasonik;
LaserVL53L0X sensorLaser;
// Controller controller;

// StateMachine fsm(motorLeft, motorRight,
//                   sensorGaris, sensorUltrasonik, sensorLaser,
//                   controller);

void setup() {
    Serial.begin(115200);

    // motorLeft.begin();
    // motorRight.begin();
    // sensorGaris.begin();
    // sensorUltrasonik.begin();
    // controller.begin();

    if (!sensorLaser.begin()) {
        Serial.println("ERROR: Sensor VL53L0X gagal diinisialisasi! Cek wiring I2C.");
    }

    Serial.println("=== Sistem Siap ===");
    Serial.println("Tekan tombol untuk memulai countdown 5 detik...");
}

// void loop() {
//     fsm.update();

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
// }

void loop() {
    sensorLaser.update();
    int jarak = sensorLaser.getDistanceMM();
    bool isLocked = sensorLaser.isTargetDetected();

    Serial.print("Jarak: ");
    Serial.print(jarak);
    Serial.print(" mm | Status Target: ");
    
    if (isLocked) {
        Serial.println("TERKUNCI! (Di dalam Arena)");
    } else {
        Serial.println("Kosong / Di Luar Arena");
    }

    delay(100); 
}