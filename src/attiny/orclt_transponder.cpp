// The transponder is meant to be attached to an rc car. It has the goal of:
// - transmit a unique (to the race) IR signal that can be read by the orclt_receiver
// - (optional) hardware to switch the IR signal transmitted

#include <Arduino.h>
#include "shared_protocol.h"

#define IR_LED_PIN 5 // Physical Pin 2 on ATtiny85 (PB3)

// Generates an active 38kHz IR carrier signal for a specific duration
void ir_transmit(uint16_t duration_us) {
    // This will flash the IR bulb at 38khz for the duration of the pulse
    // This is a technique used to rediuce various IR noise, which is often continuous
    long startTime = micros();
    while (micros() - startTime < duration_us) {
        digitalWrite(IR_LED_PIN, HIGH);
        delayMicroseconds(13); // ~38kHz is roughly 13us HIGH and 13us LOW
        digitalWrite(IR_LED_PIN, LOW);
        delayMicroseconds(13);
    }
}

// Sends a passive blank space pause
void ir_delay(uint16_t duration_us) {
    digitalWrite(IR_LED_PIN, LOW);
    delayMicroseconds(duration_us);
}

// Transmits the unique 4-bit Car ID (Values 0 - 15)
void sendCarID(uint8_t id) {
    // 1. Send Preamble / Start Sync Signal
    ir_transmit(PULSE_BURST);
    ir_delay(START_BIT_GAP);

    // 2. Send 4 Data Bits (MSB first)
    for (int i = 3; i >= 0; i--) {
        ir_transmit(PULSE_BURST);
        if ((id >> i) & 0x01) {
            ir_delay(SPACE_BIT_1);
        } else {
            ir_delay(SPACE_BIT_0);
        }
    }
    // Finalizing mark to bound the last bit
    ir_transmit(PULSE_BURST);
    ir_delay(0);
}

void setup() {
    pinMode(IR_LED_PIN, OUTPUT);
}

void loop() {
    sendCarID(CAR_ID);
    delay(30); // Small cooldown gap before repeating the beacon
}