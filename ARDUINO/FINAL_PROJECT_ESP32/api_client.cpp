#include "api_client.h"

APIClient::APIClient(const char* server) {
    serverURL = String(server);
}

bool APIClient::logCommand(String command, String source) {
    StaticJsonDocument<200> doc;
    doc["command"] = command;
    doc["source"] = source;
    
    String jsonPayload;
    serializeJson(doc, jsonPayload);
    
    return sendPOST("/api/command", jsonPayload);
}

bool APIClient::logSensorEvent(String sensorName, String eventType, String details) {
    StaticJsonDocument<200> doc;
    doc["sensor_name"] = sensorName;
    doc["event_type"] = eventType;
    doc["details"] = details;
    
    String jsonPayload;
    serializeJson(doc, jsonPayload);
    
    return sendPOST("/api/sensor", jsonPayload);
}

bool APIClient::sendPOST(String endpoint, String jsonPayload) {
    if (WiFi.status() == WL_CONNECTED) {
        http.begin(serverURL + endpoint);
        http.addHeader("Content-Type", "application/json");
        
        int httpResponseCode = http.POST(jsonPayload);
        
        if (httpResponseCode > 0) {
            Serial.print("API Response: ");
            Serial.println(httpResponseCode);
        } else {
            Serial.print("API Error: ");
            Serial.println(httpResponseCode);
        }
        
        http.end();
        return (httpResponseCode > 0);
    }
    return false;
}