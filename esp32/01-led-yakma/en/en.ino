// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   LED Blink with ESP32
// ─────────────────────────────────────────
// Blinks an LED on GPIO 5 of the ESP32 every 500 ms. It is the ESP32
// version of the classic Arduino blink sketch; only the pin number
// changes.
//
// Pins:
//   GPIO 5 -> Red LED (with a 220 ohm resistor)
//   GND    -> LED short leg (cathode)

void setup() {
  pinMode(5, OUTPUT);     // LED pin as output
}

void loop() {
  digitalWrite(5, HIGH);  // Turn the LED on
  delay(500);             // Wait 0.5 s
  digitalWrite(5, LOW);   // Turn the LED off
  delay(500);
}
