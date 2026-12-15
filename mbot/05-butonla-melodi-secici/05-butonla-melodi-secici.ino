// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Melodi Seçici: Butona Bas, Şarkıyı Değiştir
// ─────────────────────────────────────────
// mBot'un kartındaki butona her basışta buzzer sıradaki melodiyi çalar. Üç
// kısa melodi var; üçüncüden sonra yeniden birinciye dönülür. Melodi
// çalarken butona basmak bir şey değiştirmez, çünkü nota bitene kadar kod
// bekler. Ek parça gerekmez.
//
// Pinler:
//   D8 -> Kart üstü buzzer
//   A7 -> Kart üstü buton

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Kart üstü buton

// Nota frekansları (Hz): do, re, mi, fa, sol, la.
const uint16_t NOTE_C4 = 262;
const uint16_t NOTE_D4 = 294;
const uint16_t NOTE_E4 = 330;
const uint16_t NOTE_F4 = 349;
const uint16_t NOTE_G4 = 392;
const uint16_t NOTE_A4 = 440;
const uint16_t REST = 0;                  // Es: ses yok

// ============ AYARLAR ============
const unsigned long BEAT_MS = 400;        // Bir vuruşun süresi (ms)
const unsigned long GAP_MS = 50;          // İki nota arası sessizlik (ms)
const int PRESS_LIMIT = 100;              // Bu değerin altı basılı demek
const unsigned long DEBOUNCE_MS = 30;     // Buton titreşimi için bekleme (ms)

// Melodiler: her satır bir melodi, her melodi sekiz vuruş. REST o vuruşta sessizlik demek.
const uint8_t MELODY_COUNT = 3;
const uint8_t NOTE_COUNT = 8;
const uint16_t MELODIES[MELODY_COUNT][NOTE_COUNT] = {
  {NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4, REST},
  {NOTE_E4, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_G4, NOTE_F4, NOTE_E4, NOTE_D4},
  {NOTE_C4, NOTE_D4, NOTE_E4, NOTE_C4, NOTE_C4, NOTE_D4, NOTE_E4, NOTE_C4},
};

MeBuzzer buzzer;
uint8_t melodyIndex = 0;                  // Sıradaki melodi

// Butona basılıysa true döner. Buton A7'yi GND'ye çeker, bu yüzden basılıyken okunan değer
// küçüktür.
bool isPressed() {
  return analogRead(PIN_BUTTON) < PRESS_LIMIT;
}

// Seçilen melodinin sekiz vuruşunu sırayla çalar. Es için tone çağrılmaz, yalnız beklenir.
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
  // Buzzer ve buton için hazırlık gerekmez.
}

void loop() {
  if (isPressed()) {
    playMelody(melodyIndex);
    melodyIndex = (melodyIndex + 1) % MELODY_COUNT;
    // Buton hâlâ basılıysa bırakılana kadar bekle; yoksa sıradaki melodi hemen başlardı.
    while (isPressed()) {
      delay(DEBOUNCE_MS);
    }
  }
  delay(DEBOUNCE_MS);
}
