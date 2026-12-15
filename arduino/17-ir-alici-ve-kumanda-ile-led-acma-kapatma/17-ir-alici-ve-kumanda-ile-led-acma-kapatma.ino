// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   IR Alıcı Ve Kumanda İle Led Açma Kapatma
// ─────────────────────────────────────────
// Kumandanın 1, 2 ve 3 tuşları üç LED'i tek tek yakar, 4, 5 ve 6 tuşları
// aynı sırayla söndürür. Power tuşu hepsini yakar, Mute tuşu hepsini
// söndürür.
//
// Pinler:
//   D8  -> IR alıcı sinyal (OUT)
//   D11 -> Mavi LED
//   D12 -> Kırmızı LED
//   D13 -> Yeşil LED
//   Her LED 330 ohm dirençle
//   IR alıcı VCC -> 5V, GND -> GND

#include <IRremote.h>   // IR kod çözme kütüphanesi

IRrecv irrecv(8);          // IR alıcı D8'de
decode_results results;    // Çözülen kod burada tutulur

int led1 = 11;   // Mavi LED
int led2 = 12;   // Kırmızı LED
int led3 = 13;   // Yeşil LED

// Kumanda tuş kodları bu kumandaya özel. Kendi kumandanızın kodlarını Serial Monitor'den okuyup
// buraya yazın
#define BUTTON1 0x1CE36897
#define BUTTON2 0x1CE3A25D
#define BUTTON3 0x1CE36A95
#define BUTTON4 0x1CE3EA15
#define BUTTON5 0x1CE30AF5
#define BUTTON6 0x1CE3AA55
#define BUTTON_POWER 0x1CE3F00F
#define BUTTON_MUTE 0x1CE332CD

void setup() {
  irrecv.enableIRIn();   // Alıcının dinlemesini başlat
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
}

void loop() {
  if (irrecv.decode(&results)) {   // Yeni kod geldi mi?
    if (results.value == BUTTON1) {
      digitalWrite(led1, HIGH);    // 1: mavi yanar
    } else if (results.value == BUTTON2) {
      digitalWrite(led2, HIGH);    // 2: kırmızı yanar
    } else if (results.value == BUTTON3) {
      digitalWrite(led3, HIGH);    // 3: yeşil yanar
    } else if (results.value == BUTTON4) {
      digitalWrite(led1, LOW);     // 4: mavi söner
    } else if (results.value == BUTTON5) {
      digitalWrite(led2, LOW);     // 5: kırmızı söner
    } else if (results.value == BUTTON6) {
      digitalWrite(led3, LOW);     // 6: yeşil söner
    } else if (results.value == BUTTON_POWER) {
      // Power: hepsi yanar
      digitalWrite(led1, HIGH);
      digitalWrite(led2, HIGH);
      digitalWrite(led3, HIGH);
    } else if (results.value == BUTTON_MUTE) {
      // Mute: hepsi söner
      digitalWrite(led1, LOW);
      digitalWrite(led2, LOW);
      digitalWrite(led3, LOW);
    }

    irrecv.resume();   // Sonraki kodu bekle
  }
}
