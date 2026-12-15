// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 Yürüyen LED
// ─────────────────────────────────────────
// 6 LED önce soldan sağa, sonra sağdan sola sırayla yanar (Knight Rider
// efekti). Dizi (array) ve iki yönlü for döngüsü kullanımını gösterir.
//
// Pinler:
//   GPIO 5, 18, 19, 21, 22, 23 -> 6 LED (sırayla)
//   Her LED 330 ohm dirençle, katotlar GND'ye

const int LED_PINS[] = {5, 18, 19, 21, 22, 23};   // LED pinleri, sırayla
const int LED_COUNT = 6;                          // LED sayısı
const int DELAY_MS = 100;                         // LED başına süre (ms)

void setup() {
  // Tüm LED pinlerini çıkış yap
  for (int i = 0; i < LED_COUNT; i++) {
    pinMode(LED_PINS[i], OUTPUT);
  }
}

void loop() {
  // Sağa
  for (int i = 0; i < LED_COUNT; i++) {
    digitalWrite(LED_PINS[i], HIGH);
    delay(DELAY_MS);
    digitalWrite(LED_PINS[i], LOW);
  }
  // Sola: uçtaki LED'ler tekrar yakılmaz, gidiş-geliş kesintisiz görünür
  for (int i = LED_COUNT - 2; i >= 1; i--) {
    digitalWrite(LED_PINS[i], HIGH);
    delay(DELAY_MS);
    digitalWrite(LED_PINS[i], LOW);
  }
}
