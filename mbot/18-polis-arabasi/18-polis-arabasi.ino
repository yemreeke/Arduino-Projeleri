// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Polis Arabası: Siren, Çakar ve Sürüş
// ─────────────────────────────────────────
// Butona basınca mBot polis arabasına dönüşür: düz ileri giderken iki
// tonlu siren çalar, LED'ler kırmızı ve mavi yer değiştirerek yanar. Üç
// saniye sonra durur ve susar. Ek parça gerekmez.
//
// Pinler:
//   M1 (D6, D7) -> Sol motor
//   M2 (D5, D4) -> Sağ motor
//   D13 (PORT_7) -> Kart üstü 2 RGB LED
//   D8 -> Kart üstü buzzer
//   A7 -> Kart üstü buton

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Kart üstü buton
const uint8_t LED_COUNT = 2;              // Kart üstündeki LED sayısı
const uint8_t ALL_LEDS = 0;               // 0 numara iki LED'i birden seçer
const uint8_t RIGHT_LED = 1;              // Sağ LED
const uint8_t LEFT_LED = 2;               // Sol LED

// ============ AYARLAR ============
const int SPEED = 120;                    // Motor hızı, 0-255
const uint8_t LEVEL = 60;                 // Parlaklık, 0-255
const uint16_t SIREN_HIGH_HZ = 880;       // Sirenin ince sesi (Hz)
const uint16_t SIREN_LOW_HZ = 660;        // Sirenin kalın sesi (Hz)
const unsigned long STEP_MS = 300;        // Bir notanın süresi (ms)
const uint8_t CYCLES = 5;                 // Kaç kez yinelenir
const unsigned long START_DELAY_MS = 1000; // Butondan sonra bekleme (ms)
const int PRESS_LIMIT = 100;              // Bu değerin altı basılı demek
const unsigned long POLL_MS = 20;         // Butona bakma aralığı (ms)

MeDCMotor motorLeft(M1);                  // Sol motor
MeDCMotor motorRight(M2);                 // Sağ motor
MeRGBLed led(PORT_7, LED_COUNT);
MeBuzzer buzzer;

// Butona basılıysa true döner. Buton A7'yi GND'ye çeker, bu yüzden basılıyken okunan değer
// küçüktür.
bool isPressed() {
  return analogRead(PIN_BUTTON) < PRESS_LIMIT;
}

// Robotu düz ileri sürer. Motorlar gövdeye ayna gibi takılıdır; bu yüzden sol motor eksi, sağ motor
// artı hızla döner.
void forward(int speed) {
  motorLeft.run(-speed);
  motorRight.run(speed);
}

// İki motoru da durdurur.
void stopMotors() {
  motorLeft.stop();
  motorRight.stop();
}

// Çakar: bir LED kırmızı, diğeri mavi yanar. redOnRight true ise kırmızı sağdadır.
void showFlasher(bool redOnRight) {
  if (redOnRight) {
    led.setColor(RIGHT_LED, LEVEL, 0, 0);
    led.setColor(LEFT_LED, 0, 0, LEVEL);
  } else {
    led.setColor(RIGHT_LED, 0, 0, LEVEL);
    led.setColor(LEFT_LED, LEVEL, 0, 0);
  }
  led.show();
}

void setup() {
  stopMotors();                           // Motorlar durarak başlasın
  led.setColor(ALL_LEDS, 0, 0, 0);        // Söndür
  led.show();
}

void loop() {
  // Butona basılmadıysa hiçbir şey yapma, biraz sonra yeniden bak.
  if (!isPressed()) {
    delay(POLL_MS);
    return;
  }
  delay(START_DELAY_MS);                  // Elini çekmen için zaman
  forward(SPEED);
  // tone beklerken motorlar dönmeye devam eder; robot siren çalarken ilerler.
  for (uint8_t i = 0; i < CYCLES; i++) {
    showFlasher(true);
    buzzer.tone(SIREN_HIGH_HZ, STEP_MS);
    showFlasher(false);
    buzzer.tone(SIREN_LOW_HZ, STEP_MS);
  }
  stopMotors();
  led.setColor(ALL_LEDS, 0, 0, 0);        // Söndür
  led.show();
}
