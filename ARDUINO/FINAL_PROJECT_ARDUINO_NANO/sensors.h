#ifndef SENSORS_H
#define SENSORS_H

#include "pins.h"
#include "config.h"
#include <Arduino.h>

class SensorManager {
private:
    bool lastDaytimeState;
    bool lastIRState;
    unsigned long lastLDRCheck;
    
public:
    SensorManager();
    void init();
    
    // LDR sensor
    bool isDaytime();
    void checkLDR(unsigned long currentMillis);
    bool hasLDRStateChanged();
    
    // IR sensor
    bool isMotionDetected();
    bool hasIRStateChanged();
    void updateIRState();
    int getIRState();
};

#endif