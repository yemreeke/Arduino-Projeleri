// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Buton İle Led Yakma (Push)
// ─────────────────────────────────────────
// Butona basılı tutulduğu sürece LED yanar, bırakılınca söner (push).
// digitalRead ile buton okumayı ve if-else kullanımını gösterir.
//
// Pinler:
//   D13 -> Buton, diğer ucu 5V
//   D13 -> 10k direnç -> GND (pull-down)
//   D7  -> LED (330 ohm dirençle)

void setup() {
  pinMode(13, INPUT);    // Buton girişi (harici pull-down)
  pinMode(7, OUTPUT);    // LED çıkışı
}

void loop() {
  if (digitalRead(13) == HIGH) {   // Butona basılı mı?
    digitalWrite(7, HIGH);         // Basılı: LED yanar
  } else {
    digitalWrite(7, LOW);          // Bırakıldı: LED söner
  }
}
