// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Pil Ne Durumda? Li-Po Pil Gerilimini RGB LED ile Göster
// ─────────────────────────────────────────
// Karta takılı Li-Po pilin gerilimini ölçer ve RGB LED ile gösterir:
// doluysa yeşil, yarıya yakınsa sarı, bitmek üzereyse kırmızı. Kartın
// içinde pil ucu iki eşit dirençle (100K + 100K) yarıya bölünüp A8 (BAT)
// pinine gelir, kod ölçüleni 2 ile çarpar. Seri Port Ekranı'nda (115200)
// gerilim ve kaba bir yüzde yazar. Pil ölçümü yalnız Kart 1A v2 ve Kart
// v2'de vardır.
//
// Pinler:
//   A8 (BAT) -> Kart içi pil ölçümü (100K/100K bölücü)
//   Li-Po       -> Kart üstü Li-Po konnektörü (JST-PH 2.0)
//   D9 (RGBLED) -> Kart üstü RGB LED

// ============ AYARLAR ============
const int GOOD_MV = 3900;                 // Bu ve üstü yeşil (mV)
const int LOW_MV = 3600;                  // Bunun altı kırmızı (mV)
const int EMPTY_MV = 3300;                // Yüzde 0 sayılan gerilim (mV)
const int FULL_MV = 4200;                 // Yüzde 100 sayılan gerilim (mV)
const int NO_BATTERY_MV = 2500;           // Bunun altı pil yok (mV)
const int SAMPLES = 16;                   // Ortalama için okuma sayısı
const unsigned long READ_MS = 2000;       // İki ölçüm arası (ms)

// Rengi kartın LED'ine yazar. Adreslenebilir LED'li kartlarda rgbLedWrite, Mini'de üç bacağa ayrı
// analogWrite kullanılır. Deneyap Kart'ta kırmızı ve yeşil bacak Seri Port'un RX/TX pinleriyle
// ortak olduğu için yalnız mavi bacak kullanılır.
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
#if defined(RGB_BUILTIN)
  rgbLedWrite(RGBLED, red, green, blue);
#elif defined(ARDUINO_DYDK)
  // Deneyap Kart'ta LED LOW ile yanar (ortak anot)
  analogWrite(LEDB, 255 - (green > red ? green : red));
  (void)blue;
#else
  analogWrite(LEDR, red);
  analogWrite(LEDG, green);
  analogWrite(LEDB, blue);
#endif
}

// Pil gerilimini milivolt olarak ölçer: 16 okumanın ortalaması, bölücü yüzünden 2 ile çarpılır. Pil
// ölçüm pini olmayan kartlarda (BAT_VOLT_PIN tanımsız) -1 döndürür.
int readBatteryMv() {
#ifdef BAT_VOLT_PIN
  long sum = 0;
  for (int i = 0; i < SAMPLES; i++) {
    sum += analogReadMilliVolts(BAT_VOLT_PIN);
  }
  return sum / SAMPLES * 2;
#else
  return -1;
#endif
}

void setup() {
  Serial.begin(115200);
  setColor(0, 0, 0);                      // LED sönük başlasın
}

void loop() {
  int batteryMv = readBatteryMv();
  if (batteryMv < 0) {                    // Bu kartta pil ölçümü yok
    Serial.println("Bu kartta pil ölçümü yok");
    delay(5000);
    return;
  }
  if (batteryMv < NO_BATTERY_MV) {        // Pil takılı değil
    setColor(0, 0, 0);
    Serial.println("Pil takılı değil");
    delay(READ_MS);
    return;
  }

  // Kaba yüzde: 3.3 V'u 0, 4.2 V'u 100 sayan doğrusal bir tahmin.
  int percent = constrain(map(batteryMv, EMPTY_MV, FULL_MV, 0, 100), 0, 100);
  Serial.print("Pil (mV): ");
  Serial.println(batteryMv);
  Serial.print("Yaklaşık yüzde: ");
  Serial.println(percent);

  if (batteryMv >= GOOD_MV) {
    setColor(0, 64, 0);                   // Yeşil
  } else if (batteryMv >= LOW_MV) {
    setColor(64, 40, 0);                  // Sarı
  } else {
    setColor(64, 0, 0);                   // Kırmızı
  }
  delay(READ_MS);
}
