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
    server->onEvent(handleEvent);
    server->begin();
    // Built-in ping/pong: drops dead clients and keeps idle connections alive,
    // so the website no longer needs to send a keep-alive message.
    server->enableHeartbeat(15000, 3000, 2);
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
            Serial2.println("status");   // Nano replies with its real state; broadcast to clients

            break;
            
        case WStype_TEXT: {
            String cmd = String((char*)payload);
            cmd.trim();
            cmd.toLowerCase();

            // Ignore empty messages and "# ..." comments (old keep-alive)
            if (cmd.length() == 0 || cmd.startsWith("#")) {
                break;
            }

            // The website marks spoken commands with "voice:" so the log is accurate
            String source = "web";
            if (cmd.startsWith("voice:")) {
                source = "voice";
                cmd = cmd.substring(6);
                cmd.trim();
                if (cmd.length() == 0) {
                    break;
                }
            }

            Serial.print("From Client (");
            Serial.print(source);
            Serial.print("): ");
            Serial.println(cmd);

            // Send command to Nano
            Serial2.println(cmd);
            globalWSHandler->sendToClient(num, "Command sent to Nano");

            // Log command to database (status polls are not worth logging)
            if (cmd != "status") {
                logCommand(cmd, source);
            }
            break;
        }

        case WStype_DISCONNECTED:
            Serial.println("Client disconnected");
            break;
            
        default:
            break;
    }
}