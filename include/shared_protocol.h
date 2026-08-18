#ifndef SHARED_PROTOCOL_H
#define SHARED_PROTOCOL_H

#include <Arduino.h>

const uint8_t CAR_ID = 5;

// Protocol Timings (in microseconds)
const uint16_t CARRIER_KHZ   = 38;
const uint16_t PULSE_BURST   = 300;  // Constant active IR burst
const uint16_t SPACE_BIT_0   = 300;  // Short gap represents 0
const uint16_t SPACE_BIT_1   = 600;  // Long gap represents 1
const uint16_t START_BIT_GAP = 1200; // Distinct header identifier

#endif