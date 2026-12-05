#include "api_client.h"

APIClient::APIClient(const char* server) {
    serverURL = String(server);
    head = 0;
    count = 0;
    nextAttempt = 0;
}

bool APIClient::logCommand(String command, String source) {
    StaticJsonDocument<200> doc;
    doc["command"] = command;
    doc["source"] = source;

    String jsonPayload;
    serializeJson(doc, jsonPayload);

    enqueue("/api/command", jsonPayload);
    return true;
}

bool APIClient::logSensorEvent(String sensorName, String eventType, String details) {
    StaticJsonDocument<200> doc;
    doc["sensor_name"] = sensorName;
    doc["event_type"] = eventType;
    doc["details"] = details;

    String jsonPayload;
    serializeJson(doc, jsonPayload);

    enqueue("/api/sensor", jsonPayload);
    return true;
}

void APIClient::enqueue(const String& endpoint, const String& payload) {
    if (count == QUEUE_SIZE) {
        pop();                  // queue full: drop the oldest entry
    }
    Item& it = queue[(head + count) % QUEUE_SIZE];
    it.endpoint = endpoint;
    it.payload = payload;
    it.tries = 0;
    count++;
}

void APIClient::pop() {
    queue[head].endpoint = "";
    queue[head].payload = "";
    head = (head + 1) % QUEUE_SIZE;
    count--;
}

void APIClient::process() {
    if (count == 0 || millis() < nextAttempt) return;

    Item& it = queue[head];
    if (sendPOST(it.endpoint, it.payload)) {
        pop();
    } else {
        // Server unreachable: wait before the next try, give up on this entry after 3 tries
        nextAttempt = millis() + 5000;
        if (++it.tries >= 3) {
            pop();
        }
    }
}

bool APIClient::sendPOST(const String& endpoint, const String& jsonPayload) {
    if (WiFi.status() != WL_CONNECTED) {
        return false;
    }

    http.setConnectTimeout(1500);
    http.setTimeout(2000);
    http.begin(serverURL + endpoint);
    http.addHeader("Content-Type", "application/json");

    int httpResponseCode = http.POST(jsonPayload);

    if (httpResponseCode > 0) {
        Serial.print("API Response: ");
    } else {
        Serial.print("API Error: ");
    }
    Serial.println(httpResponseCode);

    http.end();
    return (httpResponseCode > 0);
}
