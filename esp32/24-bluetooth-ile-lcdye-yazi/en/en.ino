// ┌───────────────────────────┐
// │ BlueGrays · bluegrays.com │
// │ Bluetooth · ESP32         │
// │ BG-Ekran                  │
// └───────────────────────────┘
// Text on an LCD
// Arduino IDE board: ESP32 Dev Module
// the BLE library comes with the ESP32 board package, nothing extra to install

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLE2902.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>  // Library Manager: 'LiquidCrystal I2C' (Frank de Brabander)

const char BLE_NAME[] = "BG-Ekran";  // the board advertises with this name, the app finds it in the list by it

// Pins: change them here if you wired differently
const int SDA_PIN = 21, SCL_PIN = 22;
const int LCD_COLS = 16, LCD_ROWS = 2;  // LCD size: columns × rows
const uint8_t LCD_ADDRESS = 0x27;  // most I2C LCD backpacks use 0x27; try 0x3F if the screen stays blank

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
// if you only see boxes, turn the blue trimmer on the back (contrast)
LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLS, LCD_ROWS);
char rows[LCD_ROWS][LCD_COLS + 1];
bool lightOn = true;

// the LCD only knows basic Latin letters: accented ones are simplified (é → e), others become ?
const char FOLD[] = "AAAAAAACEEEEIIIIDNOOOOOxOUUUUYPsaaaaaaaceeeeiiiidnooooo/ouuuuypyAaAaAaCcCcCcCcDdDdEeEeEeEeEeGgGgGgGgHhHhIiIiIiIiIiJjJjKkkLlLlLlLlLlNnNnNnnNnOoOoOoOoRrRrRrSsSsSsSsTtTtTtUuUuUuUuUuUuWwYyYZzZzZzs";

void toAscii(const char *in, char *out, size_t size) {
  size_t n = 0;
  const unsigned char *p = (const unsigned char *)in;
  while (*p && n + 1 < size) {
    unsigned char c = *p;
    if (c < 0x80) { out[n++] = c >= 32 ? c : ' '; p++; continue; }
    int len = c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : c >= 0xC0 ? 2 : 1;
    unsigned int code = (len == 2 && p[1]) ? ((c & 0x1F) << 6) | (p[1] & 0x3F) : 0;
    out[n++] = (code >= 0xC0 && code <= 0x17F) ? FOLD[code - 0xC0] : '?';
    for (int k = 0; k < len && *p; k++) p++;
  }
  out[n] = '\0';
}

void showRows() {
  for (int r = 0; r < LCD_ROWS; r++) {
    lcd.setCursor(0, r);
    bool ended = false;
    for (int c = 0; c < LCD_COLS; c++) {
      if (rows[r][c] == '\0') ended = true;
      lcd.write(ended ? ' ' : rows[r][c]);
    }
  }
}

// "yazi=" flows the text over the rows, "satir1=" … replaces a single row
void setText(const char *text) {
  char flat[LCD_COLS * LCD_ROWS + 1];
  toAscii(text, flat, sizeof(flat));
  int len = strlen(flat);
  for (int r = 0; r < LCD_ROWS; r++) {
    int start = r * LCD_COLS;
    int n = len > start ? min(LCD_COLS, len - start) : 0;
    memcpy(rows[r], flat + start, n);
    rows[r][n] = '\0';
  }
}

void onValue(const char *key, const char *value) {
  if (is(key, "yazi")) {
    setText(value);
    showRows();
  } else if (strncmp(key, "satir", 5) == 0) {
    int r = atoi(key + 5) - 1;
    if (r < 0 || r >= LCD_ROWS) return;
    toAscii(value, rows[r], LCD_COLS + 1);
    showRows();
  } else if (is(key, "isik")) {
    lightOn = isOn(value);
    if (lightOn) lcd.backlight(); else lcd.noBacklight();
  }
}

void sendAll() {
  char flat[LCD_COLS * LCD_ROWS + 1];
  snprintf(flat, sizeof(flat), rows[1][0] ? "%-16s%s" : "%s", rows[0], rows[1]);
  if (flat[0]) sendText("yazi", flat);
  sendInt("isik", lightOn);
}

void onLinkLost() {
}

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
  lcd.init();
  lcd.backlight();
  setText("BlueGrays");
  strncpy(rows[1], BLE_NAME, LCD_COLS);
  rows[1][LCD_COLS] = '\0';
  showRows();
  btBegin();
  Serial.print(F("BlueGrays Bluetooth: "));
  Serial.println(BLE_NAME);
}

void loop() {
  btPoll();
}
