// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Two LEDs Blinking Alternately
// ─────────────────────────────────────────
// Lights two LEDs in turn every 200 ms (flip-flop effect). Shows how to
// control more than one output pin.
//
// Pins:
//   D8 -> LED 1 (with a 220 ohm resistor)
//   D9 -> LED 2 (with a 220 ohm resistor)

void setup() {
  pinMode(8,OUTPUT);     // LED 1 output
  pinMode(9,OUTPUT);     // LED 2 output
}

void loop() {
  // LED 1 on, LED 2 off
  digitalWrite(8,HIGH);
  digitalWrite(9,LOW);
  delay(200);
  // Swap: LED 1 off, LED 2 on
  digitalWrite(8,LOW);
  digitalWrite(9,HIGH);
  delay(200);
}
