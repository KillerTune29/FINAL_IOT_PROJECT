#include "config.h"
#include "pins.h"
#include "devices.h"
#include "sensors.h"
#include "commands.h"

DeviceController devices;
SensorManager sensors;
CommandHandler commandHandler(&devices, &sensors);

String command = "";

// Track previous alarm state to detect when it's newly enabled
bool previousAlarmState = false;

void setup() {
    Serial.begin(SERIAL_BAUD);
    Serial.setTimeout(SERIAL_TIMEOUT);
    
    devices.init();
    sensors.init();
    
    // Initialize previous state
    previousAlarmState = devices.isAlarmEnabled();
    
    delay(100);
}

void loop() {
    // Check for commands from ESP32
    if (Serial.available()) {
        command = Serial.readStringUntil('\n');
        commandHandler.processCommand(command);
    }
    
    // Get current states
    bool currentAlarmState = devices.isAlarmEnabled();
    bool motionDetected = sensors.isMotionDetected();
    bool irStateChanged = sensors.hasIRStateChanged();
    bool alarmJustEnabled = (!previousAlarmState && currentAlarmState);
    
    // Handle IR sensor with alarm logic
    if (irStateChanged || alarmJustEnabled) {
        if (motionDetected && currentAlarmState) {
            devices.buzzerOn();
            Serial.println("IR_DETECTED");
            
            // Auto-lock door if not already locked
            if (devices.getLockAngle() != LOCK_CLOSE_ANGLE) {
                devices.closeLock();
            }
        } else if (!motionDetected) {
            devices.buzzerOff();
            Serial.println("IR_CLEARED");
        }
    } else {
        // Maintain buzzer state when no state change
        if (currentAlarmState && motionDetected) {
            devices.buzzerOn();
        } else {
            devices.buzzerOff();
        }
    }
    
    // Check LDR sensor periodically
    sensors.checkLDR(millis());
    
    // Handle auto modes based on LDR
    if (sensors.hasLDRStateChanged()) {
        bool isDaytime = sensors.isDaytime();
        
        // Handle auto light mode
        if (devices.getAutoLightMode()) {
            if (isDaytime) {
                digitalWrite(LED_PIN, LOW);
            } else {
                digitalWrite(LED_PIN, HIGH);
            }
        }
        
        // Handle auto alarm mode
        if (devices.getAutoAlarmMode()) {
            devices.setAlarmEnabled(!isDaytime);
            if (isDaytime) {
                devices.buzzerOff();
            } else {
                // Nighttime: alarm enabled
                // If IR is currently detecting motion, lock immediately
                if (motionDetected && devices.getLockAngle() != LOCK_CLOSE_ANGLE) {
                    devices.closeLock();
                    devices.buzzerOn();
                    Serial.println("IR_DETECTED");
                }
            }
        }
    }
    
    // Update previous alarm state for next iteration
    previousAlarmState = currentAlarmState;
    
    delay(LOOP_DELAY);
}
