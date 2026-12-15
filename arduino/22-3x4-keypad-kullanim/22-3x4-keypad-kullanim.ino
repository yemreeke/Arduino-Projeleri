// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   3x4 Keypad Kullanım
// ─────────────────────────────────────────
// 3x4 tuş takımından basılan tuş okunur ve Serial Monitor'a yazılır (9600
// baud). Keypad kütüphanesi satır ve sütunları tarar.
//
// Pinler:
//   D8, D7, D6, D5 -> Keypad satır 1-4
//   D4, D3, D2     -> Keypad sütun 1-3

#include <Keypad.h>

const byte ROWS = 4;   // Satır sayısı
const byte COLS = 3;   // Sütun sayısı

// Tuş takımı yerleşimi
char keys[ROWS][COLS] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};

byte rowPins[ROWS] = {8, 7, 6, 5};   // Satır pinleri
byte colPins[COLS] = {4, 3, 2};      // Sütun pinleri

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(9600);
  Serial.println("Keypad Initialized...");
}

void loop() {
  // Basılan tuşu al, yoksa NO_KEY döner
  char pressedKey = keypad.getKey();

  if (pressedKey != NO_KEY) {
    Serial.print("Pressed Key: ");
    Serial.println(pressedKey);
  }
}
