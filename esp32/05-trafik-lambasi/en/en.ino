// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 Traffic Light
// ─────────────────────────────────────────
// A traffic light cycle with red, yellow and green LEDs: red 3 s, red +
// yellow 0.8 s, green 3 s, yellow 0.8 s.
//
// Pins:
//   GPIO 5  -> Red LED
//   GPIO 18 -> Yellow LED
//   GPIO 19 -> Green LED
//   Each LED with a 220 ohm resistor, cathodes to GND

const int RED = 5;      // Red LED pin
const int YELLOW = 18;  // Yellow LED pin
const int GREEN = 19;   // Green LED pin

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);
}

void loop() {
  // Red
  digitalWrite(RED, HIGH);
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, LOW);
  delay(3000);

  // Red + Yellow
  digitalWrite(YELLOW, HIGH);
  delay(800);

  // Green
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, HIGH);
  delay(3000);

  // Yellow
  digitalWrite(GREEN, LOW);
  digitalWrite(YELLOW, HIGH);
  delay(800);
  digitalWrite(YELLOW, LOW);
}
