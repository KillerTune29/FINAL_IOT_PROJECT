#ifndef CONFIG_H
#define CONFIG_H

// WiFi credentials
const char* WIFI_SSID = "PLDTHOMEFIBRadd70";
const char* WIFI_PASSWORD = "PLDTWIFI-5228f";

// Flask server configuration
const char* FLASK_SERVER = "http://192.168.1.5:5000";

// Serial configuration
#define SERIAL_BAUD 115200
#define NANO_BAUD 9600
#define RXD2 16
#define TXD2 17
#define SERIAL_TIMEOUT 50

// WebSocket configuration
#define WS_PORT 80

#endif