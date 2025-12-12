#ifndef WEBSOCKET_HANDLER_H
#define WEBSOCKET_HANDLER_H

#include <WebSocketsServer.h>

// Forward declarations
void logCommand(String command, String source);

class WebSocketHandler {
private:
    WebSocketsServer* server;
    
public:
    WebSocketHandler(int port);
    ~WebSocketHandler();
    void begin();
    void loop();
    void broadcast(String message);
    void sendToClient(uint8_t num, String message);
    
    static void handleEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length);
};

#endif