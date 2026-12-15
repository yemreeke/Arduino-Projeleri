// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Akıllı Gece Lambası: LDR Modülüyle Karanlıkta Yumuşakça Yanan LED
// ─────────────────────────────────────────
// LDR ışık sensörü modülü ortamın ne kadar karanlık olduğunu A0'dan ölçer.
// Oda kararınca kartın RGB LED'i sıcak beyaz renkte yavaşça yanar,
// aydınlanınca yavaşça söner. İki ayrı eşik (histerezis) sayesinde
// alacakaranlıkta lamba titremez. Seri Port Ekranı'nda (115200) iki
// saniyede bir karanlık değeri yazar.
//
// Pinler:
//   A0 -> LDR modülü AO
//   3V3         -> LDR modülü VCC
//   GND         -> LDR modülü GND
//   D9 (RGBLED) -> Kart üstü RGB LED (lamba)

const uint8_t PIN_LDR = A0;

// ============ AYARLAR ============
const bool DARK_IS_HIGH = true;           // Karanlıkta AO artıyorsa true
const int ON_LEVEL = 2800;                // Bu karanlığı geçince yanar
const int OFF_LEVEL = 2300;               // Bu karanlığın altında söner
const int MAX_LEVEL = 64;                 // Lamba parlaklığı (0-255)
const unsigned long STEP_MS = 20;         // İki parlaklık adımı arası (ms)
const unsigned long PRINT_MS = 2000;      // Seri yazı aralığı (ms)

bool lampOn = false;                      // Lamba yanmalı mı
int level = 0;                            // Şu anki parlaklık
unsigned long lastPrint = 0;              // Son Seri yazı zamanı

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

// A0'dan 8 okumanın ortalamasını alır. Karanlık arttıkça büyüyen bir sayı (0-4095) döndürür.
int readDarkness() {
  long sum = 0;
  for (int i = 0; i < 8; i++) sum += analogRead(PIN_LDR);
  int value = sum / 8;
  return DARK_IS_HIGH ? value : 4095 - value;
}

void setup() {
  Serial.begin(115200);
  setColor(0, 0, 0);                      // LED sönük başlasın
  Serial.println("Gece lambası hazır");
}

void loop() {
  int darkness = readDarkness();

  // Histerezis: yanmak için ON_LEVEL'i geçmeli, sönmek için OFF_LEVEL'in altına inmeli. Aradaki
  // değerlerde lamba olduğu gibi kalır.
  if (!lampOn && darkness > ON_LEVEL) {
    lampOn = true;
    Serial.println("Hava karardı, lamba yanıyor");
  } else if (lampOn && darkness < OFF_LEVEL) {
    lampOn = false;
    Serial.println("Hava aydınlandı, lamba sönüyor");
  }

  // Parlaklığı her adımda hedefe 1 yaklaştır: yanma da sönme de yaklaşık 1.3 sn sürer.
  int target = lampOn ? MAX_LEVEL : 0;
  if (level != target) {
    level += level < target ? 1 : -1;
    setColor(level, level * 3 / 4, level / 4);   // Sıcak beyaz
  }

  if (millis() - lastPrint >= PRINT_MS) {
    lastPrint = millis();
    Serial.print("Karanlık (0-4095): ");
    Serial.println(darkness);
  }
  delay(STEP_MS);
}
