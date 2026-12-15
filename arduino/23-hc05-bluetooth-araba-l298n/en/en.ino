// ┌────────────────────────────────────┐
// │ BlueGrays · bluegrays.com          │
// │ Bluetooth · Arduino Uno + HC-05/06 │
// │ BG-Araba                           │
// └────────────────────────────────────┘
// Car remote
// Arduino IDE board: Arduino Uno
// HC-05/06 is classic Bluetooth: Android only, iPhones can't connect. Its name is changed in AT mode (optional).

#include <SoftwareSerial.h>

const char BLE_NAME[] = "BG-Araba";  // the board advertises with this name, the app finds it in the list by it

// Pins: change them here if you wired differently
const int ENA = 5, IN1 = 7, IN2 = 8;  // Motor A (ENA, IN1, IN2) is the left wheel, motor B (ENB, IN3, IN4) the right one
const int ENB = 6, IN3 = 9, IN4 = 10;
const unsigned long COMMAND_TIMEOUT_MS = 500;  // Safety: the motors stop if no command arrives for 500 ms (the app repeats it while you drive)

void btWrite(const char *text);
void onValue(const char *key, const char *value);
void sendAll();
void onLinkLost();

// ── The app sends "key=value" lines; on "?" the board sends all its values ──
char line[65];
uint8_t lineLen = 0;
unsigned long lastRxMs = 0;

bool is(const char *a, const char *b) { return strcmp(a, b) == 0; }
bool isOn(const char *v) { return v[0] == '1'; }

void sendText(const char *key, const char *value) {
  char out[72];
  snprintf(out, sizeof(out), "%s=%s\n", key, value);
  btWrite(out);
}

void sendInt(const char *key, long value) {
  char text[12];
  snprintf(text, sizeof(text), "%ld", value);
  sendText(key, text);
}

void sendFloat(const char *key, float value) {
  char text[16];
  dtostrf(value, 1, 1, text);
  sendText(key, text);
}

void handleLine(char *text) {
  char *eq = strchr(text, '=');
  if (eq == nullptr) {
    if (text[strlen(text) - 1] == '?') {
      btWrite("@v=1.0\n");  // the "@v" line tells the app the code version
      sendAll();
    }
    return;
  }
  *eq = '\0';
  onValue(text, eq + 1);
}

void feed(char c) {
  lastRxMs = millis();
  if (c == '\n' || c == '\r') {
    if (lineLen == 0) return;
    line[lineLen] = '\0';
    lineLen = 0;
    handleLine(line);
  } else if (lineLen < sizeof(line) - 1) {
    line[lineLen++] = c;
  }
}

// ── Bluetooth (SoftwareSerial) ──
SoftwareSerial bt(2, 3);  // module TXD → D2, RXD → D3 (through a 1k/2k divider), 9600 baud

void btWrite(const char *text) { bt.print(text); }

void btBegin() { bt.begin(9600); }

void btPoll() {
  while (bt.available()) feed(bt.read());
}

// ── Arduino Uno + HC-05/06 ──
int speedLimit = 80;  // speed limit from the app (0–100 %)
unsigned long lastCommandMs = 0;
bool moving = false;

// if the car drives backwards, swap that motor's two wires
void motor(int en, int a, int b, int power) {
  power = constrain(power, -100, 100);
  digitalWrite(a, power > 0 ? HIGH : LOW);
  digitalWrite(b, power < 0 ? HIGH : LOW);
  analogWrite(en, abs(power) * speedLimit * 255L / 10000);
}

void drive(int left, int right) {
  motor(ENA, IN1, IN2, left);
  motor(ENB, IN3, IN4, right);
  moving = left != 0 || right != 0;
  lastCommandMs = millis();
}

void onValue(const char *key, const char *value) {
  if (is(key, "joy")) {  // Joystick: y is forward/back, x turns; mixed into left and right wheel speeds
    const char *comma = strchr(value, ',');
    int x = atoi(value), y = comma ? atoi(comma + 1) : 0;
    drive(constrain(y + x, -100, 100), constrain(y - x, -100, 100));
  } else if (is(key, "yon")) {
    if (is(value, "ileri")) drive(100, 100);
    else if (is(value, "geri")) drive(-100, -100);
    else if (is(value, "sol")) drive(-70, 70);
    else if (is(value, "sag")) drive(70, -70);
    else drive(0, 0);
  } else if (is(key, "hiz")) {
    speedLimit = constrain(atoi(value), 0, 100);
  }
}

void sendAll() {
  sendInt("hiz", speedLimit);
}

void onLinkLost() {
  drive(0, 0);  // Connection lost: the motors stop
}

void setup() {
  Serial.begin(115200);
  int pins[] = { ENA, IN1, IN2, ENB, IN3, IN4 };
  for (int pin : pins) pinMode(pin, OUTPUT);
  drive(0, 0);
  btBegin();
  Serial.print(F("BlueGrays Bluetooth: "));
  Serial.println(BLE_NAME);
}

void loop() {
  btPoll();
  if (moving && millis() - lastCommandMs > COMMAND_TIMEOUT_MS) drive(0, 0);
}
