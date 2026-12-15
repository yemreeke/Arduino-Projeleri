// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Buzzer Kullanımı
// ─────────────────────────────────────────
// Buzzer 400 Hz tonla 0.3 sn ötüp 0.3 sn susar ve bu döngü sürekli tekrar
// eder. tone() ve noTone() fonksiyonlarının kullanımını gösterir.
//
// Pinler:
//   D7 -> Buzzer + (diğer bacak GND)

int frequency = 400;   // Ton frekansı (Hz)
int buzzerPin = 7;     // Buzzer çıkış pini

void setup() {
  // tone() pini kendisi çıkış yapar
}

void loop() {
  tone(buzzerPin, frequency);   // 400 Hz ton başlat
  delay(300);
  noTone(buzzerPin);            // Sesi kes
  delay(300);
}
