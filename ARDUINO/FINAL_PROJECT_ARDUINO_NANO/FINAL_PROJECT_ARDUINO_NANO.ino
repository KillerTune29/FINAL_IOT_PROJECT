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

// Reads serial without blocking: collects characters until a newline.
void readSerial() {
    while (Serial.available()) {
        char c = Serial.read();
        if (c == '\n') {
            commandHandler.processCommand(command);
            command = "";
        } else if (c != '\r' && command.length() < MAX_COMMAND_LEN) {
            command += c;
        }
    }
}

void setup() {
    Serial.begin(SERIAL_BAUD);
    Serial.setTimeout(SERIAL_TIMEOUT);
    command.reserve(MAX_COMMAND_LEN + 1);

    devices.init();
    sensors.init();

    // Auto modes are on at boot, so light/alarm must match the LDR right away
    // (before, nothing happened until the first day/night change).
    commandHandler.applyAutoModes();
    previousAlarmState = devices.isAlarmEnabled();

    delay(100);
    commandHandler.printStatus();   // tells the ESP32/website the real state after a reset
}

void loop() {
    readSerial();

    // LDR: one place reports the change AND reacts to it
    if (sensors.updateLDR(millis())) {
        Serial.println(sensors.isDaytime() ? F("LDR_DAYTIME") : F("LDR_NIGHTTIME"));
        commandHandler.applyAutoModes();
    }

    // IR + alarm: only talk when the IR state changes or the alarm was just enabled
    bool currentAlarmState = devices.isAlarmEnabled();
    bool irStateChanged = sensors.hasIRStateChanged();
    bool alarmJustEnabled = (!previousAlarmState && currentAlarmState);

    if (currentAlarmState && (irStateChanged || alarmJustEnabled)) {
        if (sensors.isMotionDetected()) {
            devices.buzzerOn();
            Serial.println(F("IR_DETECTED"));
            if (devices.getLockAngle() != LOCK_CLOSE_ANGLE) {
                devices.closeLock();
            }
        } else {
            devices.buzzerOff();
            Serial.println(F("IR_CLEARED"));
        }
    }

    previousAlarmState = currentAlarmState;
    delay(LOOP_DELAY);
}
