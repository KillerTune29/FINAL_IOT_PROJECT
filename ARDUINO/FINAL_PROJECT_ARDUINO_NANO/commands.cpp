#include "commands.h"

CommandHandler::CommandHandler(DeviceController* dev, SensorManager* sens) {
    devices = dev;
    sensors = sens;
}

void CommandHandler::applyAutoModes() {
    bool day = sensors->isDaytime();
    if (devices->getAutoLightMode()) {
        devices->setLight(!day);
    }
    if (devices->getAutoAlarmMode()) {
        devices->setAlarmEnabled(!day);
    }
}

void CommandHandler::printStatus() {
    Serial.print(F("STATUS lock="));
    Serial.print(devices->getLockAngle() == LOCK_OPEN_ANGLE ? F("open") : F("closed"));
    Serial.print(F(" light="));
    Serial.print(devices->isLightOn() ? F("on") : F("off"));
    Serial.print(F(" autolight="));
    Serial.print(devices->getAutoLightMode() ? F("on") : F("off"));
    Serial.print(F(" alarm="));
    Serial.print(devices->isAlarmEnabled() ? F("on") : F("off"));
    Serial.print(F(" autoalarm="));
    Serial.print(devices->getAutoAlarmMode() ? F("on") : F("off"));
    Serial.print(F(" ldr="));
    Serial.print(sensors->isDaytime() ? F("day") : F("night"));
    Serial.print(F(" ir="));
    Serial.println(sensors->isMotionDetected() ? F("detected") : F("clear"));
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
        Serial.println(sensors->isDaytime() ? F("LDR_DAYTIME") : F("LDR_NIGHTTIME"));
        applyAutoModes();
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
        Serial.println(sensors->isDaytime() ? F("LDR_DAYTIME") : F("LDR_NIGHTTIME"));
        applyAutoModes();
    }
    else if (command == "auto alarm off") {
        devices->setAutoAlarmMode(false);
    }
    else if (command == "status") {
        printStatus();
    }
    else {
        Serial.println(F("UNKNOWN_COMMAND"));
    }
}
