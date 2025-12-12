#ifndef DEVICES_H
#define DEVICES_H

#include <Servo.h>
#include "pins.h"
#include "config.h"

class DeviceController {
private:
    Servo lockServo;
    int currentServoAngle;
    bool autoLightMode;
    bool autoAlarmMode;
    bool alarmEnabled;
    
public:
    DeviceController();
    void init();
    
    // Lock control
    void openLock();
    void closeLock();
    int getLockAngle() { return currentServoAngle; }
    
    // Light control
    void turnLightOn();
    void turnLightOff();
    void setAutoLightMode(bool mode);
    bool getAutoLightMode() { return autoLightMode; }
    
    // Alarm control
    void turnAlarmOn();
    void turnAlarmOff();
    void setAutoAlarmMode(bool mode);
    bool getAutoAlarmMode() { return autoAlarmMode; }
    void setAlarmEnabled(bool enabled);
    bool isAlarmEnabled() { return alarmEnabled; }
    
    // Buzzer control
    void buzzerOn();
    void buzzerOff();
};

#endif