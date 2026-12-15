// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP32 Wi-Fi STA Connection (with LCD Screen)
// ─────────────────────────────────────────
// The ESP32 joins a Wi-Fi network as a station (STA); the IP address and
// the RSSI signal strength take turns on the 16x2 I2C LCD every 3 s. If
// the link drops it retries every 30 s. The built-in LED shows the link
// status.
//
// Pins:
//   GPIO 2  -> Built-in LED (connection status)
//   GPIO 21 -> LCD SDA, GPIO 22 -> LCD SCL
//   LCD VCC -> 5V (VIN), GND -> GND

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>

// Wi-Fi credentials. If secrets.h exists in the sketch folder (defining WIFI_SSID and WIFI_PASS) it
// is used, keep it out of Git. Otherwise the Wokwi default applies; for real hardware put your own
// SSID and password!
#if __has_include("secrets.h")
#include "secrets.h"
#else
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";   // Wokwi-GUEST has no password
#endif

// Pin and timing settings
#define LED_PIN              2          // Onboard LED
#define WIFI_TIMEOUT_MS      15000      // Initial connect timeout
#define WIFI_RECOVER_MS      30000      // Reconnect interval
#define SCREEN_SWITCH_MS     3000       // Screen switch period

LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long lastReconnect = 0;      // Last retry (ms)
unsigned long lastScreenSwitch = 0;   // Last screen switch (ms)
bool showIpScreen = true;             // IP or RSSI screen

// RSSI -> signal quality
const char* rssiQuality(int rssi) {
  if (rssi >= -55) return "Excellent";
  if (rssi >= -65) return "Good";
  if (rssi >= -75) return "Fair";
  if (rssi >= -85) return "Weak";
  return "Very weak";
}

// Screen: connecting
void showConnecting() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Connecting...");
  lcd.setCursor(0, 1);
  lcd.print("Please wait");
}

// Screen: disconnected
void showDisconnected() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("No connection");
  lcd.setCursor(0, 1);
  lcd.print("Retrying soon");
}

// Screen: IP address
void showIpInfo() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IP:");
  lcd.setCursor(0, 1);
  lcd.print(WiFi.localIP());
}

// Screen: RSSI (dBm) and signal quality
void showRssiInfo() {
  int rssi = WiFi.RSSI();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("RSSI:");
  lcd.print(rssi);
  lcd.print(" dBm");
  lcd.setCursor(0, 1);
  lcd.print(rssiQuality(rssi));
}

// Connects in STA mode, waits up to WIFI_TIMEOUT_MS; returns true when connected
bool connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);   // Power save off
  WiFi.setHostname("bluegrays-esp32");
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < WIFI_TIMEOUT_MS) {
    delay(500);
  }
  return WiFi.status() == WL_CONNECTED;
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // DevKit V1 default I2C pins
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  // Splash screen 3 s
  lcd.setCursor(3, 0);
  lcd.print("BlueGrays");
  lcd.setCursor(2, 1);
  lcd.print("Wi-Fi STA v1");
  delay(3000);

  // If connected, the LED turns on and the IP is shown
  showConnecting();
  if (connectWiFi()) {
    digitalWrite(LED_PIN, HIGH);
    showIpInfo();
    lastScreenSwitch = millis();
  } else {
    showDisconnected();
  }
}

void loop() {
  // Without a link the LED blinks and a reconnect is tried every 30 s
  if (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_PIN, (millis() / 500) % 2);
    if (millis() - lastReconnect > WIFI_RECOVER_MS) {
      showConnecting();
      WiFi.disconnect();
      WiFi.reconnect();
      lastReconnect = millis();
      delay(3000);
      if (WiFi.status() == WL_CONNECTED) {
        digitalWrite(LED_PIN, HIGH);
        showIpInfo();
        lastScreenSwitch = millis();
      } else {
        showDisconnected();
      }
    }
    return;
  }

  // Connected: the LED stays on (setAutoReconnect may also restore the link by itself)
  digitalWrite(LED_PIN, HIGH);

  // While connected, alternate IP and RSSI screens
  if (millis() - lastScreenSwitch > SCREEN_SWITCH_MS) {
    lastScreenSwitch = millis();
    showIpScreen = !showIpScreen;
    if (showIpScreen) showIpInfo();
    else showRssiInfo();
  }

  delay(50);
}
