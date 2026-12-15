// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   First Melody with mBot: Play Notes on the Buzzer
// ─────────────────────────────────────────
// The buzzer on the mBot's board plays the first two lines of "Twinkle
// Twinkle Little Star", waits 2 seconds and starts over. Every note is a
// frequency and a length; the melody lives in two lists. No extra parts
// are needed.
//
// Pins:
//   D8 -> Onboard buzzer

#include <MeMCore.h>

// Note frequencies (Hz): C, D, E, F, G, A.
const uint16_t NOTE_C4 = 262;
const uint16_t NOTE_D4 = 294;
const uint16_t NOTE_E4 = 330;
const uint16_t NOTE_F4 = 349;
const uint16_t NOTE_G4 = 392;
const uint16_t NOTE_A4 = 440;

// ============ SETTINGS ============
const unsigned long BEAT_MS = 400;        // Length of one beat (ms)
const unsigned long GAP_MS = 50;          // Silence between two notes (ms)
const unsigned long REPEAT_MS = 2000;     // Wait after the melody (ms)

// The melody: the frequency of every note and how many beats it lasts. Both lists must have the
// same number of items.
const uint16_t MELODY[] = {NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4,
                           NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_C4};
const uint8_t BEATS[] = {1, 1, 1, 1, 1, 1, 2,
                         1, 1, 1, 1, 1, 1, 2};
const uint8_t NOTE_COUNT = sizeof(MELODY) / sizeof(MELODY[0]);

MeBuzzer buzzer;

void setup() {
  // The buzzer needs no setup; the library prepares the pin itself.
}

void loop() {
  for (uint8_t i = 0; i < NOTE_COUNT; i++) {
    // tone waits until the note is over. The short silence after it keeps the notes apart.
    buzzer.tone(MELODY[i], BEATS[i] * BEAT_MS - GAP_MS);
    delay(GAP_MS);
  }
  delay(REPEAT_MS);
}
