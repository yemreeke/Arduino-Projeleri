// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Dokun Yansın: Dokunmatik Pin ve Alüminyum Folyo ile LED
// ─────────────────────────────────────────
// A0 pinine (dokunmatik T0) takılan kabloya ya da kablonun ucundaki
// alüminyum folyoya dokununca kartın LED'i yanar, elini çekince söner.
// Açılışta pinin dokunulmamış değeri ölçülür (kalibrasyon), dokunma bu
// değerden sapmayla anlaşılır. Seri Port Ekranı'nda (115200) değerler
// yazar. Kart G'de dokunmatik pin yoktur.
//
// Pinler:
//   A0 (T0) -> Jumper kablo + alüminyum folyo
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_LED = LED_BUILTIN;
// Deneyap Kart'ta LED LOW ile yanar (ortak anot)
#ifdef ARDUINO_DYDK
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;
#else
const uint8_t LED_ON = HIGH;
const uint8_t LED_OFF = LOW;
#endif
#if SOC_TOUCH_SENSOR_SUPPORTED
// T0 dokunmatik kanal 0'ın pinidir; 1A v2'de A0 (GPIO4). Deneyap paketi her kart için doğru pini
// bilir. Kart G'nin ESP32-C3 çipinde dokunmatik yoktur, bu satırlar orada derlenmez.
const uint8_t PIN_TOUCH = T0;
#endif

// ============ AYARLAR ============
const int THRESHOLD_PERCENT = 20;         // Dokunma eşiği (%)
const int CALIBRATION_READS = 16;         // Kalibrasyon okuma sayısı
const unsigned long READ_MS = 50;         // İki okuma arası (ms)

uint32_t baseline = 0;                    // Dokunulmamış değer
bool touched = false;                     // Şu an dokunuluyor mu

// Dokunma değerini okur. Kart G'de dokunmatik olmadığı için 0 döndürür.
uint32_t readTouch() {
#if SOC_TOUCH_SENSOR_SUPPORTED
  return touchRead(PIN_TOUCH);
#else
  return 0;
#endif
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // LED sönük başlasın
#if SOC_TOUCH_SENSOR_SUPPORTED
  // Kalibrasyon: pine dokunmadan birkaç okuma al, ortalamaları taban değer olur.
  Serial.println("Kalibrasyon, kabloya dokunma");
  uint32_t sum = 0;
  for (int i = 0; i < CALIBRATION_READS; i++) {
    sum += readTouch();
    delay(20);
  }
  baseline = sum / CALIBRATION_READS;
  Serial.print("Taban değer: ");
  Serial.println(baseline);
#endif
}

void loop() {
  if (baseline == 0) {                    // Dokunmatik yok (Kart G)
    Serial.println("Bu kartta dokunmatik pin yok");
    delay(5000);
    return;
  }

  uint32_t value = readTouch();
  // Dokununca değer değişir: 1A v2, Kart v2, Mini ve Mini v2'de artar, Deneyap Kart ve 1A'da
  // azalır. Bu yüzden farkın yönüne değil büyüklüğüne bakılır.
  uint32_t change = value > baseline ? value - baseline : baseline - value;
  bool now = change > baseline * THRESHOLD_PERCENT / 100;

  if (now != touched) {                   // Yalnız değişince
    touched = now;
    digitalWrite(PIN_LED, touched ? LED_ON : LED_OFF);
    if (touched) {
      Serial.print("Dokunuldu, değer: ");
      Serial.println(value);
    } else {
      Serial.println("Bırakıldı");
    }
  }
  delay(READ_MS);
}
