#ifndef SENSORS_H
#define SENSORS_H

#include "pins.h"
#include "config.h"
#include <Arduino.h>

class SensorManager {
private:
    bool daytime;              // debounced day/night state
    bool pendingDaytime;       // raw reading waiting to become stable
    unsigned long pendingSince;
    unsigned long lastLDRCheck;
    bool lastIRState;

public:
    SensorManager();
    void init();

    // LDR sensor
    bool isDaytime() { return daytime; }
    bool updateLDR(unsigned long now);   // true once, when day/night really changed

    // IR sensor
    bool isMotionDetected();
    bool hasIRStateChanged();
    int getIRState();
};

#endif
