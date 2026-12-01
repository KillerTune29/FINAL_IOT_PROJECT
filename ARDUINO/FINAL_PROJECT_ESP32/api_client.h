#ifndef API_CLIENT_H
#define API_CLIENT_H

#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <WiFi.h>

// Logging goes through a small queue and is sent from process() in loop().
// Before, every log did a blocking HTTP POST inside the WebSocket callback,
// so an unreachable Flask server froze commands and Nano messages for seconds.
class APIClient {
private:
    static const uint8_t QUEUE_SIZE = 8;
    struct Item {
        String endpoint;
        String payload;
        uint8_t tries;
    };

    String serverURL;
    HTTPClient http;
    Item queue[QUEUE_SIZE];
    uint8_t head;
    uint8_t count;
    unsigned long nextAttempt;

    void enqueue(const String& endpoint, const String& payload);
    void pop();
    bool sendPOST(const String& endpoint, const String& jsonPayload);

public:
    APIClient(const char* server);
    bool logCommand(String command, String source);
    bool logSensorEvent(String sensorName, String eventType, String details);
    void process();             // call from loop(): sends at most one queued log
};

#endif
