// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Wi-Fi Signal Strength Bar: Find the Best Wi-Fi Spot at Home with a NodeMCU and 5 LEDs
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and shows the signal strength of the
// router on a bar of five LEDs, like the Wi-Fi icon of a phone. Run the
// board from a power bank and walk around the house: the more LEDs light
// up, the better the spot. The first LED blinks while the board is still
// looking for the network.
//
// Pins:
//   D7 D6 D5 D2 D1 -> 220 ohm resistor -> anode of LED 1 to 5
//   GND            -> cathodes of the five LEDs (minus rail)

#include <ESP8266WiFi.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// The five LEDs of the bar from the first to the fifth. D3, D4 and D8 have a special job while the
// board starts, so they are left out.
const uint8_t BAR_PINS[] = {D7, D6, D5, D2, D1};
const uint8_t BAR_COUNT = 5;

// ============ SIGNAL LEVELS ============
// Signal strength is measured in dBm and is a negative number: the closer to zero, the stronger.
// Every level the signal reaches lights one more LED.
const int LEVEL_DBM[] = {-90, -80, -70, -60, -50};
const unsigned long MEASURE_MS = 500;     // ms

float signalDbm = -100;                   // dBm
unsigned long lastMeasure = 0;
bool blinkOn = false;
bool wifiUp = false;
bool hintDone = false;

// Lights the first LEDs of the bar and turns the rest off.
void showBars(uint8_t count) {
  for (uint8_t i = 0; i < BAR_COUNT; i++) {
    digitalWrite(BAR_PINS[i], i < count ? HIGH : LOW);
  }
}

// Runs twice a second without waiting. No connection: the first LED blinks. Connected: reads the
// signal, smooths it so the bar does not flicker and lights one LED for every level reached.
void measure() {
  if (millis() - lastMeasure < MEASURE_MS) {
    return;
  }
  lastMeasure = millis();
  if (!wifiUp) {
    blinkOn = !blinkOn;
    showBars(blinkOn ? 1 : 0);
    return;
  }
  int rssi = WiFi.RSSI();
  // The new reading counts for 30 percent, the old average for 70 percent.
  signalDbm = signalDbm * 0.7f + rssi * 0.3f;
  int level = lround(signalDbm);
  uint8_t bars = 0;
  for (uint8_t i = 0; i < BAR_COUNT; i++) {
    if (level >= LEVEL_DBM[i]) {
      bars++;
    }
  }
  showBars(bars);
  Serial.print("Signal: ");
  Serial.print(rssi);
  Serial.print(" dBm  ");
  Serial.print(bars);
  Serial.println("/5");
}

// Watches the connection: reports when it is made and when it drops. The ESP8266 rejoins a lost
// network by itself.
void checkWifi() {
  bool up = WiFi.status() == WL_CONNECTED;
  if (up && !wifiUp) {
    hintDone = true;
    signalDbm = WiFi.RSSI();
    Serial.println("Wi-Fi connected");
  } else if (!up && wifiUp) {
    Serial.println("Wi-Fi lost. Reconnecting");
  }
  wifiUp = up;

  if (!up && !hintDone && millis() > WIFI_HINT_MS) {
    hintDone = true;
    Serial.println("Could not join the Wi-Fi");
    Serial.println("Check the network name and password");
    Serial.println("The ESP8266 only sees 2.4 GHz networks");
  }
}

void setup() {
  Serial.begin(115200);
  for (uint8_t i = 0; i < BAR_COUNT; i++) {
    pinMode(BAR_PINS[i], OUTPUT);
  }
  showBars(0);                            // Start with the LEDs off
  Serial.println();
  Serial.println("Wi-Fi signal bar");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Put your Wi-Fi name and password in the code");
  }
  Serial.println("Connecting to Wi-Fi");
  // The board opens no network of its own, it joins yours
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

// loop never waits: both jobs only look at the clock.
void loop() {
  checkWifi();
  measure();
}
