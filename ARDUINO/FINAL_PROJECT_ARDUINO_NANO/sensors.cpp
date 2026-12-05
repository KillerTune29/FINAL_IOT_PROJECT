#include "sensors.h"

SensorManager::SensorManager() {
    daytime = true;
    pendingDaytime = true;
    pendingSince = 0;
    lastLDRCheck = 0;
    lastIRState = HIGH;
}

void SensorManager::init() {
    pinMode(IR_PIN, INPUT);
    pinMode(LDR_PIN, INPUT);

    // Read initial states to avoid false triggers
    delay(50);
    lastIRState = digitalRead(IR_PIN);
    daytime = (digitalRead(LDR_PIN) == LOW);
    pendingDaytime = daytime;
}

// Samples the LDR module and only reports a change after the new reading
// has been stable for LDR_STABLE_MS. Reporting and acting now happen from
// this one place, so the ESP32 always hears about every day/night change.
bool SensorManager::updateLDR(unsigned long now) {
    if (now - lastLDRCheck < LDR_CHECK_INTERVAL) return false;
    lastLDRCheck = now;

    bool raw = (digitalRead(LDR_PIN) == LOW);
    if (raw == daytime) {
        pendingDaytime = daytime;          // back to normal, forget the blip
        return false;
    }
    if (raw != pendingDaytime) {           // new candidate, start timing it
        pendingDaytime = raw;
        pendingSince = now;
        return false;
    }
    if (now - pendingSince >= LDR_STABLE_MS) {
        daytime = raw;
        return true;
    }
    return false;
}

bool SensorManager::isMotionDetected() {
    return (digitalRead(IR_PIN) == LOW);
}

bool SensorManager::hasIRStateChanged() {
    bool currentState = digitalRead(IR_PIN);
    if (currentState != lastIRState) {
        lastIRState = currentState;
        return true;
    }
    return false;
}

int SensorManager::getIRState() {
    return digitalRead(IR_PIN);
}
