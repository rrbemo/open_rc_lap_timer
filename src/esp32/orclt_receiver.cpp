// The primary goals of the receiver
// - Receive and decode the transponder
// - Record the car identification and current time
// - Use the recorded data to produce a database of desired metrics
//    - lap count
//    - last lap time
//    - fastes lap time
//    - average lap time (for this session)
// - On this device, I also would like to host a web server.
//    - This might be too much for a single device to handle.
//    - I could also see it writing the data to a db and using a different system to host the webserver.

#include <Arduino.h>

#define IR_RECEIVE_PIN 4 // Connect out pin of TSOP receiver to GPIO 4
#define RECORD_GAP_MICROS 2000 // Set gap limit to break up distinct passes

#include <IRremote.hpp>
#include "shared_protocol.h"

void setup() {
    Serial.begin(115200);
    while(!Serial) { delay(10); }
    
    // Initialize the high-speed background timing engine
    IrReceiver.begin(IR_RECEIVE_PIN, DISABLE_LED_FEEDBACK);
    Serial.println("--- High-Speed Custom Timing Receiver Active ---");
}

void loop() {
    if (IrReceiver.decode()) {
        uint8_t decodedID = 0;
        bool validPacket = true;

        // Loop through the 4 data bits
        for (int i = 0; i < 4; i++) {
            // Pull space increments directly from raw hardware buffer
            // Index 4 corresponds to the first data bit's trailing space interval
            uint16_t spaceTicks = IrReceiver.irparams.rawbuf[4 + (i * 2)];
            uint32_t spaceUs = spaceTicks * MICROS_PER_TICK;

            decodedID <<= 1;
            // Midpoint check between typical bit 0 and bit 1 intervals
            if (spaceUs > 450) { 
                decodedID |= 1;
            }
        }

        if (decodedID < 16) {
            Serial.print("🏁 Detected Car ID: ");
            Serial.println(decodedID);
        }

        // Re-arm the timing capture engine instantly to catch the next pass
        IrReceiver.resume(); 
    }
}