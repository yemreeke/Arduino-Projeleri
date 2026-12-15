// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Breathing Lamp with the Deneyap Kart: an LED that Glows and Fades Slowly with PWM
// ─────────────────────────────────────────
// The LED on the board glows up slowly in 2 seconds like the light of a
// sleeping computer, fades out slowly in 2 seconds, waits in the dark for
// a moment and starts again. Brightness grows with the square of the step,
// which looks more natural to the eye. No extra parts are needed. The
// Serial Monitor (115200) shows which way the breath is going.
//
// Pins:
//   D9 (RGBLED) -> Onboard RGB LED

// ============ SETTINGS ============
const int MAX_LEVEL = 128;                // Maximum brightness (0-255)
const int STEPS = 100;                    // Steps in one direction
const unsigned long STEP_MS = 20;         // Step time (ms)
const unsigned long PAUSE_MS = 400;       // Pause in the dark (ms)

// Writes a brightness to the board's LED. Boards with an addressable LED (like the 1A v2) use
// rgbLedWrite with three equal colours (white), boards with a three-leg RGB LED (Deneyap Kart,
// Mini) use analogWrite on the blue leg. On the first Deneyap Kart the LED is common anode and
// lights with LOW, so the value is flipped (255 minus).
void setLevel(int level) {
#ifdef RGB_BUILTIN
  rgbLedWrite(RGBLED, level, level, level);
#elif defined(ARDUINO_DYDK)
  analogWrite(LED_BUILTIN, 255 - level);
#else
  analogWrite(LED_BUILTIN, level);
#endif
}

// The eye does not see brightness linearly: squaring the step makes the breath look smoother.
int levelFor(int step) {
  return (long)MAX_LEVEL * step * step / ((long)STEPS * STEPS);
}

void setup() {
  Serial.begin(115200);
  setLevel(0);                            // Start with the LED off
}

void loop() {
  Serial.println("Breathe in");
  for (int step = 0; step <= STEPS; step++) {
    setLevel(levelFor(step));
    delay(STEP_MS);
  }

  Serial.println("Breathe out");
  for (int step = STEPS; step >= 0; step--) {
    setLevel(levelFor(step));
    delay(STEP_MS);
  }
  delay(PAUSE_MS);
}
