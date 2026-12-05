#include "config.h"
#include "wifi_manager.h"
#include "websocket_handler.h"
#include "api_client.h"
#include "serial_comm.h"
#include <ESPmDNS.h>

WiFiManager wifiManager;
WebSocketHandler* wsHandler;
APIClient* apiClient;
SerialComm nanoComm;

// Function to log commands (called from websocket_handler.cpp)
void logCommand(String command, String source) {
    apiClient->logCommand(command, source);
}

void setup() {
    Serial.begin(SERIAL_BAUD);
    nanoComm.init(RXD2, TXD2, NANO_BAUD);
    
    Serial.println("\nESP32 Booting...");
    
    wifiManager.connect(WIFI_SSID, WIFI_PASSWORD);
    
    // Optional: the website can also use smarthome.local instead of the IP
    if (MDNS.begin("smarthome")) {
        MDNS.addService("ws", "tcp", WS_PORT);
        Serial.println("mDNS: smarthome.local");
    }

    wsHandler = new WebSocketHandler(WS_PORT);
    wsHandler->begin();
    
    apiClient = new APIClient(FLASK_SERVER);
    
    Serial.println("WebSocket server started");
    Serial.println("Ready to log commands and sensors!");
}

void loop() {
    wsHandler->loop();
    wifiManager.maintain();
    apiClient->process();
    
    // Forward responses from Nano
    if (nanoComm.available()) {
        String response = nanoComm.readLine();
        
        if (response.length() > 0) {
            Serial.print("From Nano: ");
            Serial.println(response);
            
            wsHandler->broadcast(response);
            
            // Parse and log sensor events
            String sensor, event, details;
            nanoComm.parseSensorMessage(response, sensor, event, details);
            
            if (sensor.length() > 0) {
                apiClient->logSensorEvent(sensor, event, details);
            }
        }
    }
}