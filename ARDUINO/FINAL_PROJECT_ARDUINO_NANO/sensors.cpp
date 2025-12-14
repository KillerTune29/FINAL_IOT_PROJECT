#include "sensors.h"

SensorManager::SensorManager() {
    lastDaytimeState = true;
    lastIRState = HIGH;
    lastLDRCheck = 0;
}

void SensorManager::init() {
    pinMode(IR_PIN, INPUT);
    pinMode(LDR_PIN, INPUT);
    
    // Read initial states to avoid false triggers
    delay(50);
    lastIRState = digitalRead(IR_PIN);
    lastDaytimeState = (digitalRead(LDR_PIN) == LOW);
}

bool SensorManager::isDaytime() {
    return (digitalRead(LDR_PIN) == LOW);
}

void SensorManager::checkLDR(unsigned long currentMillis) {
    if (currentMillis - lastLDRCheck >= LDR_CHECK_INTERVAL) {
        lastLDRCheck = currentMillis;
        
        bool currentDaytime = isDaytime();
        if (currentDaytime != lastDaytimeState) {
            lastDaytimeState = currentDaytime;
            
            if (currentDaytime) {
                Serial.println("LDR_DAYTIME");
            } else {
                Serial.println("LDR_NIGHTTIME");
            }
        }
    }
}

bool SensorManager::hasLDRStateChanged() {
    bool currentState = isDaytime();
    if (currentState != lastDaytimeState) {
        lastDaytimeState = currentState;
        return true;
    }
    return false;
}

bool SensorManager::isMotionDetected() {
    return (digitalRead(IR_PIN) == LOW);
}

bool SensorManager::hasIRStateChanged() {
    int currentState = digitalRead(IR_PIN);
    if (currentState != lastIRState) {
        lastIRState = currentState;
        return true;
    }
    return false;
}

void SensorManager::updateIRState() {
    lastIRState = digitalRead(IR_PIN);
}

int SensorManager::getIRState() {
    return digitalRead(IR_PIN);
}