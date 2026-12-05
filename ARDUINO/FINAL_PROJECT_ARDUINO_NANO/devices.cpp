#include "devices.h"
#include <Arduino.h>

DeviceController::DeviceController() {
    currentServoAngle = LOCK_CLOSE_ANGLE;
    lightOn = false;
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

// The old 500 ms delay() froze the IR sensor and serial input while the
// servo moved, so the lock now just moves and reports straight away.
void DeviceController::openLock() {
    lockServo.write(LOCK_OPEN_ANGLE);
    currentServoAngle = LOCK_OPEN_ANGLE;
    Serial.println(F("LOCK_OPENED"));
}

void DeviceController::closeLock() {
    lockServo.write(LOCK_CLOSE_ANGLE);
    currentServoAngle = LOCK_CLOSE_ANGLE;
    Serial.println(F("LOCK_CLOSED"));
}

void DeviceController::setLight(bool on) {
    lightOn = on;
    digitalWrite(LED_PIN, on ? HIGH : LOW);
}

void DeviceController::turnLightOn() {
    autoLightMode = false;
    setLight(true);
    Serial.println(F("LIGHT_ON"));
}

void DeviceController::turnLightOff() {
    autoLightMode = false;
    setLight(false);
    Serial.println(F("LIGHT_OFF"));
}

void DeviceController::setAutoLightMode(bool mode) {
    autoLightMode = mode;
    Serial.println(mode ? F("AUTO_LIGHT_ON") : F("AUTO_LIGHT_OFF"));
}

void DeviceController::turnAlarmOn() {
    autoAlarmMode = false;
    alarmEnabled = true;
    Serial.println(F("ALARM_ON"));
}

void DeviceController::turnAlarmOff() {
    autoAlarmMode = false;
    alarmEnabled = false;
    buzzerOff();
    Serial.println(F("ALARM_OFF"));
}

void DeviceController::setAutoAlarmMode(bool mode) {
    autoAlarmMode = mode;
    Serial.println(mode ? F("AUTO_ALARM_ON") : F("AUTO_ALARM_OFF"));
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
