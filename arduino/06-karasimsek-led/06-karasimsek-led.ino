// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Karaşimşek Led
// ─────────────────────────────────────────
// 6 LED önce ileri, sonra geri sırayla yanar (karaşimşek, Knight Rider
// efekti). Çift yönlü for döngüsü mantığını gösterir.
//
// Pinler:
//   D2, D3, D4, D5, D6, D7 -> 6 LED (sırayla)
//   Her LED 330 ohm dirençle

int ledPins[] = {2, 3, 4, 5, 6, 7};   // LED pinleri, yanma sırasıyla

void setup() {
  // Tüm LED pinlerini çıkış yap
  for(int i = 0; i < 6; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
}

void loop() {
  // İleri: D2'den D7'ye, her LED 100 ms
  for(int i = 0; i < 6; i++) {
    digitalWrite(ledPins[i], HIGH);
    delay(100);
    digitalWrite(ledPins[i], LOW);
  }

  // Geri: D6'dan D3'e. Uçtaki LED'ler tekrar yakılmaz, gidiş-geliş kesintisiz görünür
  for(int i = 4; i > 0; i--) {
    digitalWrite(ledPins[i], HIGH);
    delay(100);
    digitalWrite(ledPins[i], LOW);
  }
}
