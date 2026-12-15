// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Kumanda Piyanosu: Tuşlara Bas, Nota Çalsın
// ─────────────────────────────────────────
// mBot'un kızılötesi kumandası küçük bir piyanoya dönüşür: 1'den 8'e kadar
// tuşlar sırayla do, re, mi, fa, sol, la, si ve ince do notalarını çalar.
// Ek parça gerekmez.
//
// Pinler:
//   D8 -> Kart üstü buzzer
//   D2 -> Kart üstü kumanda alıcısı

#include <MeMCore.h>

// ============ AYARLAR ============
const unsigned long NOTE_MS = 250;        // Bir notanın süresi (ms)

// Kumanda tuşları ve notaları: 1'den 8'e kadar tuşlar sırayla do, re, mi, fa, sol, la, si ve ince
// do çalar. Sayılar notaların frekansıdır (Hz).
const uint8_t KEYS[] = {IR_BUTTON_1, IR_BUTTON_2, IR_BUTTON_3, IR_BUTTON_4,
                        IR_BUTTON_5, IR_BUTTON_6, IR_BUTTON_7, IR_BUTTON_8};
const uint16_t NOTES[] = {262, 294, 330, 349, 392, 440, 494, 523};
const uint8_t KEY_COUNT = sizeof(KEYS) / sizeof(KEYS[0]);

MeBuzzer buzzer;
MeIR ir;

// Bir nota çalar. Kumanda alıcısı arka planda kesmeyle çalışır; ses titremesin diye nota çalarken
// kesmeler kapatılır, sonra yeniden açılır.
void playNote(uint16_t frequency) {
  cli();
  buzzer.tone(frequency, NOTE_MS);
  sei();
}

void setup() {
  ir.begin();                             // Kumanda alıcısını başlat
}

void loop() {
  // decode, kumandadan yeni bir tuş geldiyse true döner; tuşun kodu value içindedir.
  if (ir.decode()) {
    uint8_t code = (ir.value >> 16) & 0xff;
    for (uint8_t i = 0; i < KEY_COUNT; i++) {
      if (code == KEYS[i]) {
        playNote(NOTES[i]);
      }
    }
  }
}
