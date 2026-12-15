// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 LDR Modülü ile Işık Şiddeti Okuma
// ─────────────────────────────────────────
// LDR modülünün analog çıkışı (AO) 12 bit ADC ile okunur ve kalibrasyon
// değerlerine göre 0-100 arası ışık yüzdesine çevrilir. Sonuç 0.5 sn'de
// bir Serial Monitor'e (115200 baud) yazılır.
//
// Pinler:
//   GPIO 34 (klasik ESP32) / GPIO 1 (ESP32-S2/S3) -> LDR modülü AO
//   LDR modülü VCC -> 3V3, GND -> GND

#if defined(CONFIG_IDF_TARGET_ESP32S2) || defined(CONFIG_IDF_TARGET_ESP32S3)
  const int LDR_PIN = 1;   // ESP32-S2/S3: ADC1_CH0
#else
  // Klasik ESP32 DevKit V1: ADC1_CH6, yalnız giriş. GPIO 1 burada Serial TX ile çakışır
  const int LDR_PIN = 34;
#endif

// Kalibrasyon: kendi ortamında ölç, buraya yaz. LDR modülünde aydınlık arttıkça AO voltajı (ve raw)
// DÜŞER.
const int RAW_DARK  = 4000;  // Karanlık raw
const int RAW_LIGHT = 100;   // Aydınlık raw

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);  // 12 bit ADC sabitle
  Serial.println("LDR Okuma");
  Serial.println("-----------------------------");
}

void loop() {
  int raw = analogRead(LDR_PIN);
  // Değeri kalibrasyon aralığına kırp, karanlık = %0
  int clipped = constrain(raw, RAW_LIGHT, RAW_DARK);
  int percent = map(clipped, RAW_DARK, RAW_LIGHT, 0, 100);

  Serial.print("Raw: ");
  Serial.print(raw);
  Serial.print(" | Light: %");
  Serial.println(percent);

  delay(500);
}
