// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Hız Ayarlı Yürüyen Led
// ─────────────────────────────────────────
// Yürüyen LED efektinin hızını potansiyometre ayarlar. Her adımda A0
// okunur ve 0-1023 değeri doğrudan bekleme süresi (ms) olur.
//
// Pinler:
//   D2, D3, D4, D5, D6, D7 -> 6 LED (sırayla)
//   Her LED 330 ohm dirençle
//   A0 -> Potansiyometre orta bacak
//   (diğer iki bacak 5V ve GND)

int ledPins[] = {2, 3, 4, 5, 6, 7};   // LED pinleri, yanma sırasıyla
int potValue;                         // Pot değeri = bekleme (ms)

void setup() {
  // Tüm LED pinlerini çıkış yap
  for(int i = 0; i < 6; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
}

void loop() {
  for(int i = 0; i < 6; i++) {
    potValue = analogRead(A0);        // Hızı oku (0-1023)
    digitalWrite(ledPins[i], HIGH);
    delay(potValue);                  // Pot değeri kadar ms bekle
    digitalWrite(ledPins[i], LOW);
  }
}
