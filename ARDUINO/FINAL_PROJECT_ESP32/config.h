#ifndef CONFIG_H
#define CONFIG_H

// Include secrets (not tracked in git)
#include "secrets.h"

// Serial configuration
#define SERIAL_BAUD 115200
#define NANO_BAUD 9600
#define RXD2 16
#define TXD2 17
#define SERIAL_TIMEOUT 50

// WebSocket configuration
#define WS_PORT 80

#endif