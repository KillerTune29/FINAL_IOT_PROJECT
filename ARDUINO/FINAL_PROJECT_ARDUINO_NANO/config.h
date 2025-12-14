#ifndef CONFIG_H
#define CONFIG_H

// Serial configuration
#define SERIAL_BAUD 9600
#define SERIAL_TIMEOUT 50

// Servo angles
const int LOCK_OPEN_ANGLE = 90;
const int LOCK_CLOSE_ANGLE = 0;

// Delays
const unsigned long SERVO_DELAY = 500;
const unsigned long STARTUP_DELAY = 100;

// LDR check interval (milliseconds)
const unsigned long LDR_CHECK_INTERVAL = 2000;

// Loop delay (milliseconds)
const unsigned long LOOP_DELAY = 50;

// WebSocket keep-alive (milliseconds)
const unsigned long WS_KEEPALIVE_INTERVAL = 30000;

#endif