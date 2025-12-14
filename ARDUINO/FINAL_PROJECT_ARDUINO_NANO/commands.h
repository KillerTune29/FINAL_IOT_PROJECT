#ifndef COMMANDS_H
#define COMMANDS_H

#include <Arduino.h>
#include "devices.h"
#include "sensors.h"

class CommandHandler {
private:
    DeviceController* devices;
    SensorManager* sensors;
    
public:
    CommandHandler(DeviceController* dev, SensorManager* sens);
    void processCommand(String command);
};



#endif