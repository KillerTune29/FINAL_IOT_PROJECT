#ifndef API_CLIENT_H
#define API_CLIENT_H

#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <WiFi.h>

class APIClient {
private:
    String serverURL;
    HTTPClient http;
    
public:
    APIClient(const char* server);
    bool logCommand(String command, String source);
    bool logSensorEvent(String sensorName, String eventType, String details);
    
private:
    bool sendPOST(String endpoint, String jsonPayload);
};

#endif