// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 RGB LED Control
// ─────────────────────────────────────────
// PWM from analogWrite() drives the R, G and B legs of a common cathode
// RGB LED to show 7 colors in turn, 0.8 s each.
//
// Pins:
//   GPIO 5  -> R leg
//   GPIO 18 -> G leg
//   GPIO 19 -> B leg
//   GND     -> Common cathode (longest leg)
//   Each of R, G, B with a 330 ohm resistor

const int RED = 5;
const int GREEN = 18;
const int BLUE = 19;

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);
}

// Set the color, each channel 0-255
void setColor(int r, int g, int b) {
  analogWrite(RED, r);
  analogWrite(GREEN, g);
  analogWrite(BLUE, b);
}

void loop() {
  setColor(255, 0, 0);   delay(800); // Red
  setColor(0, 255, 0);   delay(800); // Green
  setColor(0, 0, 255);   delay(800); // Blue
  setColor(255, 255, 0); delay(800); // Yellow
  setColor(0, 255, 255); delay(800); // Cyan
  setColor(255, 0, 255); delay(800); // Magenta
  setColor(255, 255, 255); delay(800); // White
}
