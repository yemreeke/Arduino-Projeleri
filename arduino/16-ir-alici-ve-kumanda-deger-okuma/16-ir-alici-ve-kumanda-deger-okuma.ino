// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   IR Alıcı Ve Kumanda Değer Okuma
// ─────────────────────────────────────────
// Kızılötesi (IR) alıcı, kumandada basılan tuşun kodunu çözer ve Serial
// Monitor'e HEX olarak yazar. Bu kodlar IR projelerinde tuş eşlemek için
// kullanılır.
//
// Pinler:
//   D8 -> IR alıcı sinyal (OUT)
//   IR alıcı VCC -> 5V, GND -> GND

#include <IRremote.h>   // IR kod çözme kütüphanesi

IRrecv irrecv(8);          // IR alıcı D8'de
decode_results results;    // Çözülen kod burada tutulur

void setup() {
  irrecv.enableIRIn();     // Alıcının dinlemesini başlat
  Serial.begin(9600);
}

void loop() {
  if (irrecv.decode(&results)) {          // Yeni kod geldi mi?
    Serial.println(results.value, HEX);   // Kodu HEX yaz
    irrecv.resume();                      // Sonraki kodu bekle
  }
}
