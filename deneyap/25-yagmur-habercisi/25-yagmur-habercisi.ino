// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Yağmur Habercisi: Yağmur Sensörü ve Buzzer ile İlk Damlada Çamaşırları Topla Uyarısı
// ─────────────────────────────────────────
// Yağmur sensörü plakasına ilk damla düşünce A0'daki değer düşer. Kart
// açılışta plakanın kuru değerini ölçer; değer bundan yüzde DROP_PERCENT
// aşağı inince buzzer üç kez öter ve RGB LED mavi yanar: çamaşırları
// topla! Yağmur sürerken dakikada bir hatırlatır. Seri Port Ekranı'nda
// (115200) iki saniyede bir sensör değeri yazar.
//
// Pinler:
//   A0 -> Yağmur modülü AO
//   3V3         -> Yağmur modülü VCC
//   GND         -> Yağmur modülü GND
//   D0          -> Buzzer +
//   GND         -> Buzzer -
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_RAIN = A0;
const uint8_t PIN_BUZZER = D0;

// ============ AYARLAR ============
const int DROP_PERCENT = 10;              // Kuru değerden bu kadar düşüş yağmurdur (%)
const unsigned int BEEP_HZ = 2000;        // Uyarı sesi (Hz)
const unsigned long REMIND_MS = 60000;    // Yağmur sürerken hatırlatma (ms)
const unsigned long READ_MS = 100;        // İki okuma arası (ms)
const unsigned long PRINT_MS = 2000;      // Seri yazı aralığı (ms)
const uint8_t MAX_LEVEL = 64;             // En yüksek parlaklık (0-255)

int rainLevel = 0;                        // Bunun altında yağmur
int dryLevel = 0;                         // Bunun üstünde yeniden kuru
bool raining = false;                     // Yağmur yağıyor mu
unsigned long lastBeep = 0;               // Son uyarı zamanı
unsigned long lastPrint = 0;              // Son Seri yazı zamanı

// Rengi kartın LED'ine yazar. Deneyap Kart'ta kırmızı ve yeşil bacak Seri Port'un RX/TX pinleri
// olduğu için yalnız mavi bacak kullanılır.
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

// A0'dan 8 okumanın ortalaması. Plaka ıslandıkça değer düşer.
int readRain() {
  long sum = 0;
  for (int i = 0; i < 8; i++) sum += analogRead(PIN_RAIN);
  return sum / 8;
}

// count kez kısa bip: buzzer 150 ms öter, 100 ms susar.
void beep(int count) {
  for (int i = 0; i < count; i++) {
    tone(PIN_BUZZER, BEEP_HZ);
    delay(150);
    noTone(PIN_BUZZER);
    delay(100);
  }
}

void setup() {
  Serial.begin(115200);
  setColor(0, 0, 0);                      // LED sönük başlasın

  // Kalibrasyon: plaka kuruyken 16 ölçümün ortalaması kuru değer olur. Yağmur eşiği bundan
  // DROP_PERCENT aşağıda, kuruma eşiği bunun yarısı kadar aşağıdadır (histerezis).
  long sum = 0;
  for (int i = 0; i < 16; i++) {
    sum += readRain();
    delay(10);
  }
  int dryValue = sum / 16;
  rainLevel = dryValue * (100 - DROP_PERCENT) / 100;
  dryLevel = dryValue * (100 - DROP_PERCENT / 2) / 100;
  Serial.print("Kuru değer: ");
  Serial.println(dryValue);
}

void loop() {
  int value = readRain();

  if (!raining && value < rainLevel) {
    raining = true;
    Serial.println("Yağmur başladı, çamaşırları topla!");
    setColor(0, 0, MAX_LEVEL);
    beep(3);
    lastBeep = millis();
  } else if (raining && value > dryLevel) {
    raining = false;
    Serial.println("Yağmur durdu");
    setColor(0, 0, 0);
  } else if (raining && millis() - lastBeep >= REMIND_MS) {
    beep(1);                              // Hatırlatma
    lastBeep = millis();
  }

  if (millis() - lastPrint >= PRINT_MS) {
    lastPrint = millis();
    Serial.print("Sensör değeri: ");
    Serial.println(value);
  }
  delay(READ_MS);
}
