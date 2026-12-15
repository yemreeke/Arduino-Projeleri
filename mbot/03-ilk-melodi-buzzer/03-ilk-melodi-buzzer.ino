// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile İlk Melodi: Buzzer'la Nota Çal
// ─────────────────────────────────────────
// mBot'un kartındaki buzzer "Daha Dün Annemizin" (Twinkle Twinkle Little
// Star) melodisinin ilk iki dizesini çalar, 2 saniye bekler ve baştan
// başlar. Her nota bir frekans ve bir süredir; melodi iki listede durur.
// Ek parça gerekmez.
//
// Pinler:
//   D8 -> Kart üstü buzzer

#include <MeMCore.h>

// Nota frekansları (Hz): do, re, mi, fa, sol, la.
const uint16_t NOTE_C4 = 262;
const uint16_t NOTE_D4 = 294;
const uint16_t NOTE_E4 = 330;
const uint16_t NOTE_F4 = 349;
const uint16_t NOTE_G4 = 392;
const uint16_t NOTE_A4 = 440;

// ============ AYARLAR ============
const unsigned long BEAT_MS = 400;        // Bir vuruşun süresi (ms)
const unsigned long GAP_MS = 50;          // İki nota arası sessizlik (ms)
const unsigned long REPEAT_MS = 2000;     // Melodi bitince bekleme (ms)

// Melodi: her notanın frekansı ve kaç vuruş sürdüğü. İki listede aynı sayıda eleman olmalı.
const uint16_t MELODY[] = {NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4,
                           NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_C4};
const uint8_t BEATS[] = {1, 1, 1, 1, 1, 1, 2,
                         1, 1, 1, 1, 1, 1, 2};
const uint8_t NOTE_COUNT = sizeof(MELODY) / sizeof(MELODY[0]);

MeBuzzer buzzer;

void setup() {
  // Buzzer için hazırlık gerekmez; kütüphane pini kendisi ayarlar.
}

void loop() {
  for (uint8_t i = 0; i < NOTE_COUNT; i++) {
    // tone, nota bitene kadar bekler. Sonundaki kısa sessizlik notaları birbirinden ayırır.
    buzzer.tone(MELODY[i], BEATS[i] * BEAT_MS - GAP_MS);
    delay(GAP_MS);
  }
  delay(REPEAT_MS);
}
