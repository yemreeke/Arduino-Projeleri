// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   mBot ile Işığa Giden Robot: Ara, En Aydınlık Yöne Git
// ─────────────────────────────────────────
// Butona basınca mBot ışığı arar: olduğu yerde sekiz adımda tam tur döner
// ve her adımda ışık sensörünü okur. En aydınlık yöne dönüp bir süre ileri
// gider, sonra yeniden arar. Işık çok yakına geldiğinde durur. Ek parça
// gerekmez; karanlık bir odada bir el feneriyle dene.
//
// Pinler:
//   M1 (D6, D7) -> Sol motor
//   M2 (D5, D4) -> Sağ motor
//   A6 (PORT_6) -> Kart üstü ışık sensörü
//   A7 -> Kart üstü buton

#include <MeMCore.h>

const uint8_t PIN_BUTTON = A7;            // Kart üstü buton

// ============ AYARLAR ============
const int TURN_SPEED = 120;               // Dönüş hızı, 0-255
const unsigned long STEP_MS = 190;        // Bir arama adımı, sekizde bir tur (ms)
const uint8_t STEPS = 8;                  // Bir turdaki adım sayısı
const unsigned long SETTLE_MS = 80;       // Okumadan önce durma (ms)
const int DRIVE_SPEED = 150;              // Düz gidiş hızı, 0-255
const unsigned long DRIVE_MS = 1000;      // Işığa doğru bir sürüş (ms)
const int ARRIVED = 600;                  // Bundan aydınlık: vardı, dur
const unsigned long START_DELAY_MS = 1000; // Butondan sonra bekleme (ms)
const int PRESS_LIMIT = 100;              // Bu değerin altı basılı demek
const unsigned long POLL_MS = 20;         // Butona bakma aralığı (ms)

MeDCMotor motorLeft(M1);                  // Sol motor
MeDCMotor motorRight(M2);                 // Sağ motor
MeLightSensor lightSensor(PORT_6);
bool running = false;                     // Robot ışık arıyor mu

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

// Robotu bir adım sağa çevirir (sekizde bir tur), durdurur ve ışık sensörü sakin okusun diye
// bekler.
void turnStep() {
  motorLeft.run(-TURN_SPEED);
  motorRight.run(-TURN_SPEED);
  delay(STEP_MS);
  stopMotors();
  delay(SETTLE_MS);
}

void setup() {
  stopMotors();                           // Motorlar durarak başlasın
}

void loop() {
  if (!running) {
    // Butona basılmadıysa hiçbir şey yapma, biraz sonra yeniden bak.
    if (!isPressed()) {
      delay(POLL_MS);
      return;
    }
    delay(START_DELAY_MS);                // Elini çekmen için zaman
    running = true;
  }
  // Ara: sekiz adımda tam tur dön, her adımda ışığı oku ve en aydınlık adımı hatırla. Sensör kartın
  // ön tarafında olduğu için robot ışığa bakarken sensör ışığa en yakın olur.
  int best = -1;
  uint8_t bestStep = 0;
  for (uint8_t i = 0; i < STEPS; i++) {
    int value = lightSensor.read();
    if (value > best) {
      best = value;
      bestStep = i;
    }
    turnStep();
  }
  // Işık çok yakınsa dur ve butonu bekle.
  if (best > ARRIVED) {
    running = false;
    return;
  }
  // Tam turdan sonra robot başladığı yöne bakar; en aydınlık adıma kadar dön ve ileri git.
  for (uint8_t i = 0; i < bestStep; i++) {
    turnStep();
  }
  forward(DRIVE_SPEED);
  delay(DRIVE_MS);
  stopMotors();
}
