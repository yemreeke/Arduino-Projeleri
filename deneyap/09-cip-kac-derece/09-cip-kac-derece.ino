// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Çip Kaç Derece? İşlemci Sıcaklığı RGB LED Renginde
// ─────────────────────────────────────────
// Kartın işlemci çipinin içindeki sıcaklık sensörünü okur ve RGB LED'in
// rengine çevirir: soğuksa mavi, ısındıkça mora, sıcaksa kırmızıya döner.
// Seri Port Ekranı'nda (115200) her saniye çip sıcaklığı yazar. Bu oda
// sıcaklığı değil, çipin kendi sıcaklığıdır; genelde odadan birkaç derece
// yüksektir. Deneyap Kart ve Kart 1A'nın klasik ESP32 çipinde bu sensör
// kullanılamaz.
//
// Pinler:
//   D9 (RGBLED) -> Kart üstü RGB LED

// ============ AYARLAR ============
const float COLD_C = 25.0;                // Bu ve altı tam mavi
const float HOT_C = 45.0;                 // Bu ve üstü tam kırmızı
const uint8_t MAX_LEVEL = 64;             // En yüksek parlaklık (0-255)
const unsigned long READ_MS = 1000;       // İki ölçüm arası (ms)

// Rengi kartın LED'ine yazar. Adreslenebilir LED'li kartlarda rgbLedWrite, Mini'de üç bacağa ayrı
// analogWrite kullanılır. Deneyap Kart'ta kırmızı ve yeşil bacak Seri Port'un RX/TX pinleriyle
// ortak olduğu için yalnız mavi bacak kullanılır.
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#if defined(RGB_BUILTIN)
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  // Deneyap Kart'ta LED LOW ile yanar (ortak anot)
  analogWrite(LEDB, 255 - (blue > red ? blue : red));
  (void)green;
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

// Çip sıcaklığını derece C olarak okur. Klasik ESP32'de (Deneyap Kart, 1A) sensör kullanılamadığı
// için NAN (sayı değil) döndürür.
float readChipC() {
#if SOC_TEMP_SENSOR_SUPPORTED
  return temperatureRead();
#else
  return NAN;
#endif
}

void setup() {
  Serial.begin(115200);
  setColor(0, 0, 0);                      // LED sönük başlasın
}

void loop() {
  float chipC = readChipC();
  if (isnan(chipC)) {                     // Ölçüm yok
    Serial.println("Çip sıcaklığı okunamıyor");
    delay(5000);
    return;
  }

  Serial.print("Çip sıcaklığı (°C): ");
  Serial.println(chipC, 1);

  // Sıcaklığı 0-1 arasına indir: COLD_C'de 0, HOT_C'de 1. Aradaki değerler mavi ile kırmızı
  // arasında karışık renk verir.
  float ratio = (chipC - COLD_C) / (HOT_C - COLD_C);
  ratio = constrain(ratio, 0.0, 1.0);
  uint8_t red = ratio * MAX_LEVEL;
  uint8_t blue = MAX_LEVEL - red;
  setColor(red, 0, blue);

  delay(READ_MS);
}
