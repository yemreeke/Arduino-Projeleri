// ┌────────────────────────────────────┐
// │ BlueGrays · bluegrays.com          │
// │ Bluetooth · Arduino Uno + HC-05/06 │
// │ BG-Lamba                           │
// └────────────────────────────────────┘
// LED and relay
// Arduino IDE board: Arduino Uno
// HC-05/06 is classic Bluetooth: Android only, iPhones can't connect. Its name is changed in AT mode (optional).

#include <SoftwareSerial.h>

const char BLE_NAME[] = "BG-Lamba";  // the board advertises with this name, the app finds it in the list by it

// Pins: change them here if you wired differently
const int LED_PIN = 5;
const int RELAY_PIN = 6;
const bool RELAY_ACTIVE_LOW = true;  // most relay modules switch on LOW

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
bool ledOn = false, relayOn = false;

void setRelay(bool on) {
  if (RELAY_ACTIVE_LOW) {
    if (on) { pinMode(RELAY_PIN, OUTPUT); digitalWrite(RELAY_PIN, LOW); }
    else { pinMode(RELAY_PIN, INPUT); }  // off releases the pin: a 3.3 V HIGH is not enough to turn a 5 V module off
  } else {
    pinMode(RELAY_PIN, OUTPUT); digitalWrite(RELAY_PIN, on ? HIGH : LOW);
  }
}

void apply() {
  digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
  setRelay(relayOn);
}

void onValue(const char *key, const char *value) {
  if (is(key, "led")) ledOn = isOn(value);
  else if (is(key, "role")) relayOn = isOn(value);
  apply();
}

void sendAll() {
  sendInt("led", ledOn);
  sendInt("role", relayOn);
}

void onLinkLost() {
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  apply();
  btBegin();
  Serial.print(F("BlueGrays Bluetooth: "));
  Serial.println(BLE_NAME);
}

void loop() {
  btPoll();
}
