// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Oda İklim Lambası: DHT11 ile Sıcaklık ve Nem, Soğukta Mavi Sıcakta Kırmızı LED
// ─────────────────────────────────────────
// DHT11 sensörü odanın sıcaklığını ve nemini ölçer. Kartın RGB LED'i serin
// odada mavi, ısındıkça mor, sıcak odada kırmızı yanar. Seri Port
// Ekranı'nda (115200) iki saniyede bir sıcaklık ve nem yazar. Kütüphane:
// "DHT sensor library" (Adafruit).
//
// Pinler:
//   D0          -> DHT11 DATA
//   3V3         -> DHT11 VCC
//   GND         -> DHT11 GND
//   D9 (RGBLED) -> Kart üstü RGB LED

#include <DHT.h>

const uint8_t PIN_DHT = D0;
DHT dht(PIN_DHT, DHT11);

// ============ AYARLAR ============
const float COLD_C = 18.0;                // Bu ve altı tam mavi
const float HOT_C = 28.0;                 // Bu ve üstü tam kırmızı
const uint8_t MAX_LEVEL = 64;             // En yüksek parlaklık (0-255)
const unsigned long READ_MS = 2000;       // DHT11 en fazla saniyede bir okunur

// Rengi kartın LED'ine yazar. Deneyap Kart'ta kırmızı ve yeşil bacak Seri Port'un RX/TX pinleri
// olduğu için yalnız mavi bacak kullanılır: serinde parlak, sıcakta sönük.
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#if defined(RGB_BUILTIN)
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  // Deneyap Kart'ta LED LOW ile yanar (ortak anot)
  analogWrite(LEDB, 255 - blue);
  (void)red;
  (void)green;
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  setColor(0, 0, 0);                      // LED sönük başlasın
}

void loop() {
  delay(READ_MS);                         // Sensör açılışta da 2 sn ister

  float tempC = dht.readTemperature();
  float humidity = dht.readHumidity();
  if (isnan(tempC) || isnan(humidity)) {  // Okuma başarısız
    Serial.println("Sensör okunamadı, kabloları kontrol et");
    setColor(0, 0, 0);
    return;
  }

  Serial.print("Sıcaklık (°C): ");
  Serial.println(tempC, 1);
  Serial.print("Nem (yüzde): ");
  Serial.println(humidity, 0);

  // Sıcaklığı 0-1 arasına indir: COLD_C'de 0, HOT_C'de 1. Aradaki değerler mavi ile kırmızı
  // arasında karışık renk verir.
  float ratio = (tempC - COLD_C) / (HOT_C - COLD_C);
  ratio = constrain(ratio, 0.0, 1.0);
  uint8_t red = ratio * MAX_LEVEL;
  uint8_t blue = MAX_LEVEL - red;
  setColor(red, 0, blue);
}
