// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   LED Blink
// ─────────────────────────────────────────
// Blinks a single LED on and off every 1000 ms. Shows the basic use of the
// digitalWrite and delay functions.
//
// Pins:
//   D9 -> LED (with a 220 ohm resistor)

void setup() {
  pinMode(9,OUTPUT);     // LED pin as output
}

void loop() {
  digitalWrite(9,HIGH);  // Turn the LED on
  delay(1000);           // Wait 1000 ms (1 s)
  digitalWrite(9,LOW);   // Turn the LED off
  delay(1000);
}
