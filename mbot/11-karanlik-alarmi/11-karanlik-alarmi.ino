// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Karanlık Alarmı: Işık Kesilince Öten Buzzer
// ─────────────────────────────────────────
// mBot'un kartındaki ışık sensörü ortam ışığını ölçer. Ortam kararınca
// buzzer aralıklı bip sesleriyle öter, aydınlanınca susar. Ek parça
// gerekmez.
//
// Pinler:
//   D8 -> Kart üstü buzzer
//   A6 (PORT_6) -> Kart üstü ışık sensörü

#include <MeMCore.h>

// ============ AYARLAR ============
const int DARK_LIMIT = 300;               // Bu değerin altında alarm başlar
const int BRIGHT_LIMIT = 450;             // Bu değerin üstünde alarm susar
const uint16_t ALARM_HZ = 880;            // Bip sesinin frekansı (Hz)
const unsigned long BEEP_MS = 200;        // Bir bip süresi (ms)
const unsigned long GAP_MS = 200;         // İki nota arası sessizlik (ms)
const unsigned long READ_MS = 100;        // Ölçüm aralığı (ms)

MeBuzzer buzzer;
MeLightSensor lightSensor(PORT_6);
bool alarmOn = false;                     // Alarm şu an çalıyor mu

void setup() {
  Serial.begin(9600);
}

void loop() {
  int light = lightSensor.read();         // 0 karanlık, 1023 çok aydınlık
  Serial.println(light);
  // Alarm yalnız karanlık eşiğinin altında başlar ve yalnız aydınlık eşiğinin üstünde susar.
  if (!alarmOn && light < DARK_LIMIT) {
    alarmOn = true;
  } else if (alarmOn && light > BRIGHT_LIMIT) {
    alarmOn = false;
  }
  if (alarmOn) {
    buzzer.tone(ALARM_HZ, BEEP_MS);
    delay(GAP_MS);
  } else {
    delay(READ_MS);
  }
}
