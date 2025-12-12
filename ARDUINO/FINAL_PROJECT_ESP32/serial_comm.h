#ifndef SERIAL_COMM_H
#define SERIAL_COMM_H

#include <Arduino.h>
#include <HardwareSerial.h>

class SerialComm {
public:
    void init(int rxPin, int txPin, int baud);
    bool available();
    String readLine();
    void sendCommand(String command);
    void parseSensorMessage(String message, String& sensor, String& event, String& details);
};

#endif