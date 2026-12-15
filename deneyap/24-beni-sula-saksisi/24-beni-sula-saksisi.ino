// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Beni Sula Saksısı: Toprak Nem Sensörü ve Kalibrasyonla Kuruyunca Yanıp Sönen LED
// ─────────────────────────────────────────
// Toprak nem sensörü saksıdaki toprağın nemini A0'dan ölçer. Kuru ve ıslak
// kalibrasyon değerleriyle ölçüm yüzdeye çevrilir. Toprak kuruyunca kartın
// RGB LED'i kırmızı yanıp söner, sulayınca sakin yeşile döner. Seri Port
// Ekranı'nda (115200) iki saniyede bir ham değer ve nem yüzdesi yazar.
//
// Pinler:
//   A0 -> Toprak nem modülü AO
//   3V3         -> Toprak nem modülü VCC
//   GND         -> Toprak nem modülü GND
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_SOIL = A0;

// ============ AYARLAR ============
const int DRY_RAW = 3500;                 // Prob havadayken ham değer
const int WET_RAW = 1500;                 // Prob sudayken ham değer
const int THIRSTY_PERCENT = 30;           // Bunun altında "beni sula"
const int OK_PERCENT = 40;                // Sulayınca bunu geçmeli
const uint8_t MAX_LEVEL = 64;             // En yüksek parlaklık (0-255)
const unsigned long READ_MS = 2000;       // İki okuma arası (ms)
const unsigned long BLINK_MS = 300;       // Yanıp sönme yarım periyodu (ms)

bool thirsty = false;                     // Toprak kuru mu
bool blinkOn = false;                     // Yanıp sönmede LED yanık mı
unsigned long lastRead = 0;               // Son ölçüm zamanı
unsigned long lastBlink = 0;              // Son yanıp sönme zamanı

// Rengi kartın LED'ine yazar. Deneyap Kart'ta kırmızı ve yeşil bacak Seri Port'un RX/TX pinleri
// olduğu için yalnız mavi bacak kullanılır, renk yerine parlaklık görünür.
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#if defined(RGB_BUILTIN)
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  // Deneyap Kart'ta LED LOW ile yanar (ortak anot)
  uint8_t top = red > green ? red : green;
  analogWrite(LEDB, 255 - (blue > top ? blue : top));
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

// 16 okumanın ortalamasını alır ve kalibrasyonla yüzdeye çevirir: DRY_RAW %0, WET_RAW %100.
int readMoisture() {
  long sum = 0;
  for (int i = 0; i < 16; i++) sum += analogRead(PIN_SOIL);
  int raw = sum / 16;
  Serial.print("Ham değer: ");
  Serial.println(raw);
  int percent = map(raw, DRY_RAW, WET_RAW, 0, 100);
  return constrain(percent, 0, 100);
}

// Nemi ölçer ve durumu günceller. Histerezis: kurumak için THIRSTY_PERCENT'in altına inmeli,
// yeniden iyi olmak için OK_PERCENT'i geçmeli.
void checkSoil() {
  int percent = readMoisture();
  Serial.print("Toprak nemi (yüzde): ");
  Serial.println(percent);
  if (!thirsty && percent < THIRSTY_PERCENT) {
    thirsty = true;
    Serial.println("Toprak kurudu, beni sula!");
  } else if (thirsty && percent > OK_PERCENT) {
    thirsty = false;
    Serial.println("Teşekkürler, toprak nemli");
    setColor(0, MAX_LEVEL / 8, 0);        // Sakin yeşil
  }
}

void setup() {
  Serial.begin(115200);
  setColor(0, MAX_LEVEL / 8, 0);          // Sakin yeşille başla
  checkSoil();
}

void loop() {
  if (millis() - lastRead >= READ_MS) {
    lastRead = millis();
    checkSoil();
  }

  // Toprak kuruyken LED her BLINK_MS'de yanar ya da söner.
  if (thirsty && millis() - lastBlink >= BLINK_MS) {
    lastBlink = millis();
    blinkOn = !blinkOn;
    setColor(blinkOn ? MAX_LEVEL : 0, 0, 0);
  }
  delay(10);
}
