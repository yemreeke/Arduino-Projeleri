// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   Deneyap Kart ile Meyve Piyanosu: Dokunmatik Pinler ve Pasif Buzzer ile Do Re Mi Fa
// ─────────────────────────────────────────
// Dört meyveyi jumper kablolarla dört dokunmatik pine (T0-T3, 1A v2'de
// A0-A3) bağla. Bir meyveye dokununca pasif buzzer o meyvenin notasını
// çalar (Do, Re, Mi, Fa) ve LED yanar; elini çekince susar. Açılışta her
// pinin dokunulmamış değeri ölçülür. Seri Port Ekranı'nda (115200) çalan
// notanın frekansı yazar. Kart G'de dokunmatik pin yoktur.
//
// Pinler:
//   A0 (T0) -> 1. meyve (Do)
//   A1 (T1) -> 2. meyve (Re)
//   A2 (T2) -> 3. meyve (Mi)
//   A3 (T3) -> 4. meyve (Fa)
//   D0          -> Pasif buzzer +
//   GND         -> Pasif buzzer -
//   D9 (RGBLED) -> Kart üstü RGB LED

const uint8_t PIN_BUZZER = D0;
const uint8_t PIN_LED = LED_BUILTIN;
// Deneyap Kart'ta LED LOW ile yanar (ortak anot)
#ifdef ARDUINO_DYDK
const uint8_t LED_ON = LOW;
const uint8_t LED_OFF = HIGH;
#else
const uint8_t LED_ON = HIGH;
const uint8_t LED_OFF = LOW;
#endif

const int KEY_COUNT = 4;                  // Meyve sayısı
#if SOC_TOUCH_SENSOR_SUPPORTED
const uint8_t TOUCH_PINS[KEY_COUNT] = {T0, T1, T2, T3};   // Dokunmatik pinler
#endif
const unsigned int NOTES[KEY_COUNT] = {262, 294, 330, 349};  // Do Re Mi Fa (Hz)

// ============ AYARLAR ============
const int THRESHOLD_PERCENT = 20;         // Dokunma eşiği (%)
const int CALIBRATION_READS = 16;         // Kalibrasyon okuma sayısı
const unsigned long READ_MS = 20;         // İki tarama arası (ms)

uint32_t baseline[KEY_COUNT];             // Dokunulmamış değerler
int playing = -1;                         // Çalan meyve, -1 hiçbiri

// Bir pinin dokunma değerini okur. Kart G'de dokunmatik olmadığı için 0 döndürür.
uint32_t readTouch(int key) {
#if SOC_TOUCH_SENSOR_SUPPORTED
  return touchRead(TOUCH_PINS[key]);
#else
  (void)key;
  return 0;
#endif
}

// Dokunulan ilk meyvenin sırasını döndürür, hiçbiri yoksa -1.
int findTouchedKey() {
  for (int i = 0; i < KEY_COUNT; i++) {
    uint32_t value = readTouch(i);
    uint32_t change = value > baseline[i] ? value - baseline[i] : baseline[i] - value;
    if (change > baseline[i] * THRESHOLD_PERCENT / 100) return i;
  }
  return -1;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LED_OFF);         // LED sönük başlasın
#if SOC_TOUCH_SENSOR_SUPPORTED
  // Kalibrasyon: meyvelere dokunmadan her pinden birkaç okuma al, ortalamaları taban değer olur.
  Serial.println("Kalibrasyon, meyvelere dokunma");
  for (int i = 0; i < KEY_COUNT; i++) {
    uint32_t sum = 0;
    for (int n = 0; n < CALIBRATION_READS; n++) {
      sum += readTouch(i);
      delay(5);
    }
    baseline[i] = sum / CALIBRATION_READS;
  }
  Serial.println("Hazır, bir meyveye dokun");
#endif
}

void loop() {
  if (baseline[0] == 0) {                 // Dokunmatik yok (Kart G)
    Serial.println("Bu kartta dokunmatik pin yok");
    delay(5000);
    return;
  }

  int key = findTouchedKey();
  if (key != playing) {                   // Yalnız değişince
    playing = key;
    if (key < 0) {
      noTone(PIN_BUZZER);
      digitalWrite(PIN_LED, LED_OFF);
    } else {
      tone(PIN_BUZZER, NOTES[key]);       // Nota susturulana kadar çalar
      digitalWrite(PIN_LED, LED_ON);
      Serial.print("Nota (Hz): ");
      Serial.println(NOTES[key]);
    }
  }
  delay(READ_MS);
}
