#include "config.h"
#include "pins.h"
#include "devices.h"
#include "sensors.h"
#include "commands.h"

DeviceController devices;
SensorManager sensors;
CommandHandler commandHandler(&devices, &sensors);

String command = "";

void setup() {
    Serial.begin(SERIAL_BAUD);
    Serial.setTimeout(SERIAL_TIMEOUT);
    
    devices.init();
    sensors.init();
    
    delay(100);
}

void loop() {
    // Check for commands from ESP32
    if (Serial.available()) {
        command = Serial.readStringUntil('\n');
        commandHandler.processCommand(command);
    }
    
    // Handle IR sensor with alarm logic
    if (sensors.hasIRStateChanged()) {
        if (sensors.isMotionDetected() && devices.isAlarmEnabled()) {
            devices.buzzerOn();
            Serial.println("IR_DETECTED");
            
            // Auto-lock door
            if (devices.getLockAngle() != LOCK_CLOSE_ANGLE) {
                devices.closeLock();
            }
        } else if (!sensors.isMotionDetected()) {
            devices.buzzerOff();
            Serial.println("IR_CLEARED");
        }
    } else {
        // Maintain buzzer state
        if (devices.isAlarmEnabled() && sensors.isMotionDetected()) {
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
        
        if (devices.getAutoLightMode()) {
            if (isDaytime) {
                digitalWrite(LED_PIN, LOW);
            } else {
                digitalWrite(LED_PIN, HIGH);
            }
        }
        
        if (devices.getAutoAlarmMode()) {
            devices.setAlarmEnabled(!isDaytime);
            if (isDaytime) {
                devices.buzzerOff();
            }
        }
    }
    
    delay(LOOP_DELAY);
}