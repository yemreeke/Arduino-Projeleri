// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Remote Piano: Press a Key, Play a Note
// ─────────────────────────────────────────
// The mBot's infrared remote turns into a small piano: the keys 1 to 8
// play the notes C, D, E, F, G, A, B and high C in turn. No extra parts
// are needed.
//
// Pins:
//   D8 -> Onboard buzzer
//   D2 -> Onboard IR receiver

#include <MeMCore.h>

// ============ SETTINGS ============
const unsigned long NOTE_MS = 250;        // Length of one note (ms)

// The remote keys and their notes: keys 1 to 8 play C, D, E, F, G, A, B and high C in turn. The
// numbers are the note frequencies (Hz).
const uint8_t KEYS[] = {IR_BUTTON_1, IR_BUTTON_2, IR_BUTTON_3, IR_BUTTON_4,
                        IR_BUTTON_5, IR_BUTTON_6, IR_BUTTON_7, IR_BUTTON_8};
const uint16_t NOTES[] = {262, 294, 330, 349, 392, 440, 494, 523};
const uint8_t KEY_COUNT = sizeof(KEYS) / sizeof(KEYS[0]);

MeBuzzer buzzer;
MeIR ir;

// Plays one note. The remote receiver works in the background with an interrupt; so that the sound
// does not wobble, interrupts are turned off while the note plays and turned on again afterwards.
void playNote(uint16_t frequency) {
  cli();
  buzzer.tone(frequency, NOTE_MS);
  sei();
}

void setup() {
  ir.begin();                             // Start the remote receiver
}

void loop() {
  // decode returns true when a new key has arrived from the remote; the key code is inside value.
  if (ir.decode()) {
    uint8_t code = (ir.value >> 16) & 0xff;
    for (uint8_t i = 0; i < KEY_COUNT; i++) {
      if (code == KEYS[i]) {
        playNote(NOTES[i]);
      }
    }
  }
}
