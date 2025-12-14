#include "commands.h"

CommandHandler::CommandHandler(DeviceController* dev, SensorManager* sens) {
    devices = dev;
    sensors = sens;
}

void CommandHandler::processCommand(String command) {
    command.trim();

    // Ignore empty commands and comments (for keep-alive)
    if (command.length() == 0 || command.startsWith("#")) {
        return;
    }

    command.toLowerCase();
    
    if (command == "open lock" || command == "unlock") {
        devices->openLock();
    }
    else if (command == "close lock" || command == "lock") {
        devices->closeLock();
    }
    else if (command == "open light" || command == "light on") {
        devices->turnLightOn();
    }
    else if (command == "close light" || command == "light off") {
        devices->turnLightOff();
    }
    else if (command == "auto light" || command == "auto light on") {
    devices->setAutoLightMode(true);
    
    // Force immediate LDR check AND update state
    bool currentState = sensors->isDaytime();
    sensors->updateDaytimeState(currentState);  // NEW: Update internal state
    Serial.println(currentState ? "LDR_DAYTIME" : "LDR_NIGHTTIME");
    
    if (currentState) {
        digitalWrite(LED_PIN, LOW);
    } else {
        digitalWrite(LED_PIN, HIGH);
    }
}
    else if (command == "auto light off") {
        devices->setAutoLightMode(false);
    }
    else if (command == "open alarm" || command == "alarm on") {
        devices->turnAlarmOn();
    }
    else if (command == "close alarm" || command == "alarm off") {
        devices->turnAlarmOff();
    }
    else if (command == "auto alarm" || command == "auto alarm on") {
        devices->setAutoAlarmMode(true);
        
        // Force immediate LDR check
        bool isDaytime = sensors->isDaytime();
        Serial.println(isDaytime ? "LDR_DAYTIME" : "LDR_NIGHTTIME");
        
        if (isDaytime) {
            devices->setAlarmEnabled(false);
            devices->buzzerOff();
        } else {
            devices->setAlarmEnabled(true);
        }
    }
    else if (command == "auto alarm off") {
        devices->setAutoAlarmMode(false);
    }
    else {
        Serial.println("UNKNOWN_COMMAND");
    }
}