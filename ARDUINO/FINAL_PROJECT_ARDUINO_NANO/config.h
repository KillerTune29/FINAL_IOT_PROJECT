#ifndef CONFIG_H
#define CONFIG_H

// Serial configuration
#define SERIAL_BAUD 9600
#define SERIAL_TIMEOUT 50

// Servo angles
const int LOCK_OPEN_ANGLE = 90;
const int LOCK_CLOSE_ANGLE = 0;

// LDR check interval (milliseconds)
const unsigned long LDR_CHECK_INTERVAL = 2000;

// Loop delay (milliseconds)
const unsigned long LOOP_DELAY = 50;

#endif
