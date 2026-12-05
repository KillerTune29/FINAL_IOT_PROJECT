#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>

class WiFiManager {
public:
    void connect(const char* ssid, const char* password);
    void maintain();            // call from loop(): re-connects if WiFi drops
    bool isConnected();
    String getIPAddress();
};

#endif
