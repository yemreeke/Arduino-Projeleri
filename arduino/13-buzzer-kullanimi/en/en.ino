// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Using a Buzzer
// ─────────────────────────────────────────
// The buzzer beeps at 400 Hz for 0.3 s, stays silent for 0.3 s and keeps
// repeating. Shows how to use tone() and noTone().
//
// Pins:
//   D7 -> Buzzer + (other leg to GND)

int frequency = 400;   // Tone frequency (Hz)
int buzzerPin = 7;     // Buzzer output pin

void setup() {
  // tone() sets the pin as an output itself
}

void loop() {
  tone(buzzerPin, frequency);   // Start the 400 Hz tone
  delay(300);
  noTone(buzzerPin);            // Stop the sound
  delay(300);
}
