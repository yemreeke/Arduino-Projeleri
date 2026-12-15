// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Melody Picker: Press the Button, Change the Tune
// ─────────────────────────────────────────
// Every press of the button on the mBot's board makes the buzzer play the
// next melody. There are three short melodies; after the third it goes
// back to the first. Pressing the button while a melody plays changes
// nothing, because the code waits until each note is over. No extra parts
// are needed.
//
// Pins:
//   D8 -> Onboard buzzer
//   A7 -> Onboard button

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Onboard button

// Note frequencies (Hz): C, D, E, F, G, A.
const uint16_t NOTE_C4 = 262;
const uint16_t NOTE_D4 = 294;
const uint16_t NOTE_E4 = 330;
const uint16_t NOTE_F4 = 349;
const uint16_t NOTE_G4 = 392;
const uint16_t NOTE_A4 = 440;
const uint16_t REST = 0;                  // Rest: no sound

// ============ SETTINGS ============
const unsigned long BEAT_MS = 400;        // Length of one beat (ms)
const unsigned long GAP_MS = 50;          // Silence between two notes (ms)
const int PRESS_LIMIT = 100;              // Below this value means pressed
const unsigned long DEBOUNCE_MS = 30;     // Wait for button bounce (ms)

// The melodies: one melody per row, eight beats each. REST means silence on that beat.
const uint8_t MELODY_COUNT = 3;
const uint8_t NOTE_COUNT = 8;
const uint16_t MELODIES[MELODY_COUNT][NOTE_COUNT] = {
  {NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4, REST},
  {NOTE_E4, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_G4, NOTE_F4, NOTE_E4, NOTE_D4},
  {NOTE_C4, NOTE_D4, NOTE_E4, NOTE_C4, NOTE_C4, NOTE_D4, NOTE_E4, NOTE_C4},
};

MeBuzzer buzzer;
uint8_t melodyIndex = 0;                  // The melody that plays next

// Returns true while the button is down. The button pulls A7 to GND, so the reading is small while
// pressed.
bool isPressed() {
  return analogRead(PIN_BUTTON) < PRESS_LIMIT;
}

// Plays the eight beats of the chosen melody in order. For a rest tone is not called, the code just
// waits.
void playMelody(uint8_t index) {
  for (uint8_t i = 0; i < NOTE_COUNT; i++) {
    uint16_t note = MELODIES[index][i];
    if (note == REST) {
      delay(BEAT_MS);
    } else {
      buzzer.tone(note, BEAT_MS - GAP_MS);
      delay(GAP_MS);
    }
  }
}

void setup() {
  // The buzzer and the button need no setup.
}

void loop() {
  if (isPressed()) {
    playMelody(melodyIndex);
    melodyIndex = (melodyIndex + 1) % MELODY_COUNT;
    // If the button is still down, wait until it is released; otherwise the next melody would start
    // at once.
    while (isPressed()) {
      delay(DEBOUNCE_MS);
    }
  }
  delay(DEBOUNCE_MS);
}
