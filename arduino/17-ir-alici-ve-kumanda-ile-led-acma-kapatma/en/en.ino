// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Led On/Off with IR Receiver and Remote Control
// ─────────────────────────────────────────
// Buttons 1, 2 and 3 on the remote turn the three LEDs on one by one, and
// buttons 4, 5 and 6 turn them off in the same order. Power turns all of
// them on, Mute turns all of them off.
//
// Pins:
//   D8  -> IR receiver signal (OUT)
//   D11 -> Blue LED
//   D12 -> Red LED
//   D13 -> Green LED
//   Each LED with a 330 ohm resistor
//   IR receiver VCC to 5V, GND to GND

#include <IRremote.h>   // IR decoding library

IRrecv irrecv(8);          // IR receiver on D8
decode_results results;    // Holds the decoded code

int led1 = 11;   // Blue LED
int led2 = 12;   // Red LED
int led3 = 13;   // Green LED

// The button codes belong to this remote. Read your own remote's codes on the Serial Monitor and
// put them here
#define BUTTON1 0x1CE36897
#define BUTTON2 0x1CE3A25D
#define BUTTON3 0x1CE36A95
#define BUTTON4 0x1CE3EA15
#define BUTTON5 0x1CE30AF5
#define BUTTON6 0x1CE3AA55
#define BUTTON_POWER 0x1CE3F00F
#define BUTTON_MUTE 0x1CE332CD

void setup() {
  irrecv.enableIRIn();   // Start the receiver
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
}

void loop() {
  if (irrecv.decode(&results)) {   // Got a new code?
    if (results.value == BUTTON1) {
      digitalWrite(led1, HIGH);    // 1: blue on
    } else if (results.value == BUTTON2) {
      digitalWrite(led2, HIGH);    // 2: red on
    } else if (results.value == BUTTON3) {
      digitalWrite(led3, HIGH);    // 3: green on
    } else if (results.value == BUTTON4) {
      digitalWrite(led1, LOW);     // 4: blue off
    } else if (results.value == BUTTON5) {
      digitalWrite(led2, LOW);     // 5: red off
    } else if (results.value == BUTTON6) {
      digitalWrite(led3, LOW);     // 6: green off
    } else if (results.value == BUTTON_POWER) {
      // Power: all on
      digitalWrite(led1, HIGH);
      digitalWrite(led2, HIGH);
      digitalWrite(led3, HIGH);
    } else if (results.value == BUTTON_MUTE) {
      // Mute: all off
      digitalWrite(led1, LOW);
      digitalWrite(led2, LOW);
      digitalWrite(led3, LOW);
    }

    irrecv.resume();   // Wait for the next code
  }
}
