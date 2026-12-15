// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Nefes Alan Lamba: PWM ile Yavaşça Parlayıp Sönen LED
// ─────────────────────────────────────────
// Kartın üzerindeki LED uyuyan bir bilgisayarın ışığı gibi 2 saniyede
// yavaşça parlar, 2 saniyede yavaşça söner, kısa bir an karanlıkta bekler
// ve yeniden başlar. Parlaklık adımın karesiyle artar, göze daha doğal
// gelir. Ek parça gerekmez. Seri Port Ekranı'nda (115200) nefesin hangi
// yönde olduğu yazar.
//
// Pinler:
//   D9 (RGBLED) -> Kart üstü RGB LED

// ============ AYARLAR ============
const int MAX_LEVEL = 128;                // En yüksek parlaklık (0-255)
const int STEPS = 100;                    // Bir yöndeki adım sayısı
const unsigned long STEP_MS = 20;         // Adım süresi (ms)
const unsigned long PAUSE_MS = 400;       // Karanlıkta bekleme (ms)

// Parlaklığı kartın LED'ine yazar. Adreslenebilir LED'li kartlarda (1A v2 gibi) rgbLedWrite ile üç
// renk eşit (beyaz), üç bacaklı RGB LED'li kartlarda (Deneyap Kart, Mini) mavi bacağa analogWrite.
// İlk Deneyap Kart'ta LED ortak anotludur, LOW ile yanar: değer 255'ten çıkarılarak ters çevrilir.
void setLevel(int level) {
#ifdef RGB_BUILTIN
  rgbLedWrite(RGBLED, level, level, level);
#elif defined(ARDUINO_DYDK)
  analogWrite(LED_BUILTIN, 255 - level);
#else
  analogWrite(LED_BUILTIN, level);
#endif
}

// Göz parlaklığı doğrusal algılamaz: adımın karesini almak nefesi daha yumuşak gösterir.
int levelFor(int step) {
  return (long)MAX_LEVEL * step * step / ((long)STEPS * STEPS);
}

void setup() {
  Serial.begin(115200);
  setLevel(0);                            // LED sönük başlasın
}

void loop() {
  Serial.println("Nefes al");
  for (int step = 0; step <= STEPS; step++) {
    setLevel(levelFor(step));
    delay(STEP_MS);
  }

  Serial.println("Nefes ver");
  for (int step = STEPS; step >= 0; step--) {
    setLevel(levelFor(step));
    delay(STEP_MS);
  }
  delay(PAUSE_MS);
}
