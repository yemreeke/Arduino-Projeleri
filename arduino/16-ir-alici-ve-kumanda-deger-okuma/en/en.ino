// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Reading IR Remote Control Codes
// ─────────────────────────────────────────
// The infrared (IR) receiver decodes the button pressed on the remote and
// prints its code in HEX to the Serial Monitor. Use these codes to map the
// buttons in IR projects.
//
// Pins:
//   D8 -> IR receiver signal (OUT)
//   IR receiver VCC to 5V, GND to GND

#include <IRremote.h>   // IR decoding library

IRrecv irrecv(8);          // IR receiver on D8
decode_results results;    // Holds the decoded code

void setup() {
  irrecv.enableIRIn();     // Start the receiver
  Serial.begin(9600);
}

void loop() {
  if (irrecv.decode(&results)) {          // Got a new code?
    Serial.println(results.value, HEX);   // Print the code in HEX
    irrecv.resume();                      // Wait for the next code
  }
}
