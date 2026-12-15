// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Yürüyen Led
// ─────────────────────────────────────────
// 6 LED sırayla 150 ms yanar, ışık LED'ler boyunca yürüyor gibi görünür.
// Dizi ve for döngüsüyle çoklu pin kontrolünü gösterir.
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
  // Her LED'i sırayla 150 ms yak
  for(int i = 0; i < 6; i++) {
    digitalWrite(ledPins[i], HIGH);
    delay(150);
    digitalWrite(ledPins[i], LOW);
  }
}
