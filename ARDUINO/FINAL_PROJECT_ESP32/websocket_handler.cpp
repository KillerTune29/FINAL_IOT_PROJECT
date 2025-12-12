#include "websocket_handler.h"

// Global pointer for static callback
WebSocketHandler* globalWSHandler = nullptr;
extern HardwareSerial Serial2;

WebSocketHandler::WebSocketHandler(int port) {
    server = new WebSocketsServer(port);
    globalWSHandler = this;
}

WebSocketHandler::~WebSocketHandler() {
    if (server) {
        delete server;
    }
}

void WebSocketHandler::begin() {
    server->begin();
    server->onEvent(handleEvent);
}

void WebSocketHandler::loop() {
    server->loop();
}

void WebSocketHandler::broadcast(String message) {
    server->broadcastTXT(message);
}

void WebSocketHandler::sendToClient(uint8_t num, String message) {
    server->sendTXT(num, message);
}

void WebSocketHandler::handleEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
    switch (type) {
        case WStype_CONNECTED:
            globalWSHandler->sendToClient(num, "Connected to ESP32");
            Serial.println("Client connected");
            break;
            
        case WStype_TEXT: {
            String cmd = String((char*)payload);
            cmd.trim();
            String cmdLower = cmd;
            cmdLower.toLowerCase();
            
            Serial.print("From Client: ");
            Serial.println(cmd);
            
            // Send command to Nano
            Serial2.println(cmdLower);
            globalWSHandler->sendToClient(num, "Command sent to Nano");
            
            // Log command to database
            logCommand(cmdLower, "web");
            break;
        }
        
        case WStype_DISCONNECTED:
            Serial.println("Client disconnected");
            break;
            
        default:
            break;
    }
}