#include "serial_comm.h"

extern HardwareSerial Serial2;

void SerialComm::init(int rxPin, int txPin, int baud) {
    Serial2.begin(baud, SERIAL_8N1, rxPin, txPin);
    Serial2.setTimeout(50);
    
    // Validate Serial2 started successfully
    delay(100);
    if (!Serial2) {
        Serial.println("ERROR: Serial2 initialization failed!");
    } else {
        Serial.println("✓ Serial2 initialized successfully");
    }
}

bool SerialComm::available() {
    return Serial2.available();
}

String SerialComm::readLine() {
    String line = Serial2.readStringUntil('\n');
    line.trim();
    return line;
}

void SerialComm::sendCommand(String command) {
    Serial2.println(command);
}

void SerialComm::parseSensorMessage(String message, String& sensor, String& event, String& details) {
    message.trim();
    message.toUpperCase();
    
    if (message == "IR_DETECTED") {
        sensor = "IR";
        event = "detected";
        details = "Motion detected";
    }
    else if (message == "IR_CLEARED") {
        sensor = "IR";
        event = "cleared";
        details = "No motion";
    }
    else if (message == "LDR_DAYTIME") {
        sensor = "LDR";
        event = "daytime";
        details = "Light detected";
    }
    else if (message == "LDR_NIGHTTIME") {
        sensor = "LDR";
        event = "nighttime";
        details = "Dark environment";
    }
    else {
        sensor = "";
        event = "";
        details = "";
    }
}