// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 LED Fade with PWM
// ─────────────────────────────────────────
// Uses analogWrite() PWM to raise the LED brightness smoothly from 0 to
// 255, then lower it smoothly back to 0.
//
// Pins:
//   GPIO 5 -> Blue LED (with a 330 ohm resistor)
//   GND    -> LED short leg (cathode)

const int LED_PIN = 5;   // PWM output

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  // Fade in
  for (int brightness = 0; brightness <= 255; brightness++) {
    analogWrite(LED_PIN, brightness);
    delay(8);   // 8 ms per step, ~2 s in total
  }
  // Fade out
  for (int brightness = 255; brightness >= 0; brightness--) {
    analogWrite(LED_PIN, brightness);
    delay(8);
  }
}
