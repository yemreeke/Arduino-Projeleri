// ┌───────────────────────────┐
// │ BlueGrays · bluegrays.com │
// │ Bluetooth · ESP32         │
// │ BG-Araba                  │
// └───────────────────────────┘
// Araba kumandası
// Arduino IDE kartı: ESP32 Dev Module
// BLE kütüphanesi ESP32 kart paketiyle gelir, ayrıca kurulmaz

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLE2902.h>

const char BLE_NAME[] = "BG-Araba";  // kart bu adla yayın yapar, uygulama onu listede bu adla bulur

// Pinler: farklı bağladıysan buradan değiştir
const int ENA = 14, IN1 = 27, IN2 = 26;  // A motoru (ENA, IN1, IN2) sol teker, B motoru (ENB, IN3, IN4) sağ teker
const int ENB = 32, IN3 = 25, IN4 = 33;
const unsigned long COMMAND_TIMEOUT_MS = 500;  // Güvenlik: 500 ms komut gelmezse motorlar durur (sürerken uygulama komutu tekrarlar)

void btWrite(const char *text);
void onValue(const char *key, const char *value);
void sendAll();
void onLinkLost();

// ── Uygulama "anahtar=değer" satırları yollar; "?" gelince kart bütün değerlerini gönderir ──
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
      btWrite("@v=1.0\n");  // "@v" satırı uygulamaya kod sürümünü bildirir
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
// gelen baytlar Bluetooth görevinden loop()'a küçük bir halka tamponla geçer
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

// satırlar 20 baytlık paketlerle gider (her telefonla çalışır)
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
int speedLimit = 80;  // uygulamadan gelen hız sınırı (%0–100)
unsigned long lastCommandMs = 0;
bool moving = false;

// araba ters giderse o motorun iki kablosunun yerini değiştir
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
  if (is(key, "joy")) {  // Joystick: y ileri-geri, x dönüş; sol ve sağ teker hızına çevrilir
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
  drive(0, 0);  // Bağlantı koptu: motorlar durur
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
