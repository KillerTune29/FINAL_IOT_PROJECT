#include "devices.h"
#include <Arduino.h>

DeviceController::DeviceController() {
    currentServoAngle = LOCK_CLOSE_ANGLE;
    autoLightMode = true;
    autoAlarmMode = true;
    alarmEnabled = true;
}

void DeviceController::init() {
    lockServo.attach(SERVO_PIN);
    pinMode(LED_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    
    lockServo.write(LOCK_CLOSE_ANGLE);
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
}

void DeviceController::openLock() {
    lockServo.write(LOCK_OPEN_ANGLE);
    currentServoAngle = LOCK_OPEN_ANGLE;
    delay(500);
    Serial.println("LOCK_OPENED");
}

void DeviceController::closeLock() {
    lockServo.write(LOCK_CLOSE_ANGLE);
    currentServoAngle = LOCK_CLOSE_ANGLE;
    delay(500);
    Serial.println("LOCK_CLOSED");
}

void DeviceController::turnLightOn() {
    autoLightMode = false;
    digitalWrite(LED_PIN, HIGH);
    Serial.println("LIGHT_ON");
}

void DeviceController::turnLightOff() {
    autoLightMode = false;
    digitalWrite(LED_PIN, LOW);
    Serial.println("LIGHT_OFF");
}

void DeviceController::setAutoLightMode(bool mode) {
    autoLightMode = mode;
    Serial.println(mode ? "AUTO_LIGHT_ON" : "AUTO_LIGHT_OFF");
}

void DeviceController::turnAlarmOn() {
    autoAlarmMode = false;
    alarmEnabled = true;
    Serial.println("ALARM_ON");
}

void DeviceController::turnAlarmOff() {
    autoAlarmMode = false;
    alarmEnabled = false;
    buzzerOff();
    Serial.println("ALARM_OFF");
}

void DeviceController::setAutoAlarmMode(bool mode) {
    autoAlarmMode = mode;
    Serial.println(mode ? "AUTO_ALARM_ON" : "AUTO_ALARM_OFF");
}

void DeviceController::setAlarmEnabled(bool enabled) {
    alarmEnabled = enabled;
    if (!enabled) {
        buzzerOff();
    }
}

void DeviceController::buzzerOn() {
    digitalWrite(BUZZER_PIN, HIGH);
}

void DeviceController::buzzerOff() {
    digitalWrite(BUZZER_PIN, LOW);
}