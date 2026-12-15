// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot Dans Eden Robot: Müzik, Işık ve Hareket
// ─────────────────────────────────────────
// Butona basınca mBot kısa bir dans yapar: sekiz adımlık figürü iki kez
// yineler, her adımda bir nota çalar ve LED'lerin rengi değişir. İleri,
// geri, sola ve sağa adımlar robotun olduğu yerde kalacağı kadar kısadır.
// Ek parça gerekmez.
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

// ============ AYARLAR ============
const int SPEED = 120;                    // Motor hızı, 0-255
const uint8_t LEVEL = 60;                 // Parlaklık, 0-255
const unsigned long BEAT_MS = 300;        // Bir vuruşun süresi (ms)
const unsigned long GAP_MS = 80;          // Hareketler arası durma (ms)
const uint8_t REPEATS = 2;                // Kaç kez yinelenir
const unsigned long START_DELAY_MS = 1000; // Butondan sonra bekleme (ms)
const int PRESS_LIMIT = 100;              // Bu değerin altı basılı demek
const unsigned long POLL_MS = 20;         // Butona bakma aralığı (ms)

// Dans: her adımın hareketi ve notası (Hz). F ileri, B geri, L sola, R sağa. İki listede aynı
// sayıda adım olmalı.
const char MOVES[] = {'F', 'B', 'L', 'R', 'L', 'R', 'F', 'B'};
const uint16_t NOTES[] = {262, 330, 392, 330, 392, 440, 392, 262};
const uint8_t STEP_COUNT = sizeof(MOVES) / sizeof(MOVES[0]);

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

// Robotu düz geri sürer: iki motor da ileri gidişin tersine döner.
void backward(int speed) {
  motorLeft.run(speed);
  motorRight.run(-speed);
}

// Robotu olduğu yerde sağa çevirir: sol teker ileri, sağ teker geri döner.
void turnRight(int speed) {
  motorLeft.run(-speed);
  motorRight.run(-speed);
}

// Robotu olduğu yerde sola çevirir: sağ teker ileri, sol teker geri döner.
void turnLeft(int speed) {
  motorLeft.run(speed);
  motorRight.run(speed);
}

// İki motoru da durdurur.
void stopMotors() {
  motorLeft.stop();
  motorRight.stop();
}

// Adımın harfine göre motorları çalıştırır.
void startMove(char move) {
  if (move == 'F') {
    forward(SPEED);
  } else if (move == 'B') {
    backward(SPEED);
  } else if (move == 'L') {
    turnLeft(SPEED);
  } else {
    turnRight(SPEED);
  }
}

// Adım numarasına göre LED rengini değiştirir: kırmızı, yeşil, mavi, sonra yine kırmızı.
void showStepColor(uint8_t step) {
  uint8_t color = step % 3;
  led.setColor(ALL_LEDS, color == 0 ? LEVEL : 0, color == 1 ? LEVEL : 0, color == 2 ? LEVEL : 0);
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
  for (uint8_t repeat = 0; repeat < REPEATS; repeat++) {
    for (uint8_t i = 0; i < STEP_COUNT; i++) {
      showStepColor(i);
      startMove(MOVES[i]);
      buzzer.tone(NOTES[i], BEAT_MS);
      stopMotors();
      delay(GAP_MS);
    }
  }
  led.setColor(ALL_LEDS, 0, 0, 0);        // Söndür
  led.show();
}
