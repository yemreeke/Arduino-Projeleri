// ┌───────────────────────────┐
// │ BlueGrays · bluegrays.com │
// │ Bluetooth · ESP32         │
// │ BG-Lamba                  │
// └───────────────────────────┘
// LED and relay
// Arduino IDE board: ESP32 Dev Module
// the BLE library comes with the ESP32 board package, nothing extra to install

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLE2902.h>

const char BLE_NAME[] = "BG-Lamba";  // the board advertises with this name, the app finds it in the list by it

// Pins: change them here if you wired differently
const int LED_PIN = 2;
const int RELAY_PIN = 26;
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

// ── Bluetooth (Nordic UART) ──
#define UART_SERVICE "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define UART_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define UART_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

BLECharacteristic *txChar = nullptr;
volatile bool linked = false;
volatile bool linkLost = false;
// incoming bytes move from the Bluetooth task to loop() through a small ring buffer
const int RX_SIZE = 256;
volatile uint8_t rxBuf[RX_SIZE];
volatile int rxHead = 0, rxTail = 0;

class ServerEvents : public BLEServerCallbacks {
  void onConnect(BLEServer *server) override { linked = true; }
  void onDisconnect(BLEServer *server) override { linked = false; linkLost = true; }
};

class RxEvents : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *c) override {
    auto v = c->getValue();
    for (size_t i = 0; i < v.length(); i++) {
      int next = (rxHead + 1) % RX_SIZE;
      if (next == rxTail) break;
      rxBuf[rxHead] = (uint8_t)v[i];
      rxHead = next;
    }
  }
};

// lines go out in 20-byte packets (works with every phone)
void btWrite(const char *text) {
  if (!linked || txChar == nullptr) return;
  size_t n = strlen(text);
  for (size_t i = 0; i < n; i += 20) {
    size_t len = n - i < 20 ? n - i : 20;
    txChar->setValue((uint8_t *)text + i, len);
    txChar->notify();
    delay(4);
  }
}

void btBegin() {
  BLEDevice::init(BLE_NAME);
  BLEServer *server = BLEDevice::createServer();
  server->setCallbacks(new ServerEvents());
  BLEService *uart = server->createService(UART_SERVICE);
  txChar = uart->createCharacteristic(UART_TX, BLECharacteristic::PROPERTY_NOTIFY);
  txChar->addDescriptor(new BLE2902());
  BLECharacteristic *rx = uart->createCharacteristic(UART_RX, BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  rx->setCallbacks(new RxEvents());
  uart->start();
  BLEAdvertisementData adv;
  adv.setFlags(0x06);
  adv.setCompleteServices(BLEUUID(UART_SERVICE));
  BLEAdvertisementData scan;
  scan.setName(BLE_NAME);
  BLEAdvertising *advertising = BLEDevice::getAdvertising();
  advertising->setAdvertisementData(adv);
  advertising->setScanResponseData(scan);
  BLEDevice::startAdvertising();
}

void btPoll() {
  while (rxTail != rxHead) {
    char c = (char)rxBuf[rxTail];
    rxTail = (rxTail + 1) % RX_SIZE;
    feed(c);
  }
  if (linkLost) {
    linkLost = false;
    onLinkLost();
    delay(100);
    BLEDevice::startAdvertising();
  }
}

// ── ESP32 ──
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
