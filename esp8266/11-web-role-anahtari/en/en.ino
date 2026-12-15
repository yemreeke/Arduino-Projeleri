// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Relay Switch: Tap on Your Phone and the NodeMCU Switches the Relay
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and serves a page with a single
// button. Open the board's IP address in the browser of a phone on the
// same network and tap the button: the relay pulls in, and another tap
// releases it. A relay is a switch; it turns the fan or lamp wired to its
// COM and NO terminals on and off.
//
// Pins:
//   D5 (GPIO14) -> relay module IN (S)
//   GND         -> relay module GND (-)
//   VIN (5 V)   -> relay module VCC (+)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// D3, D4 and D8 have a special job while the board starts; a relay there can click on and off
// during boot. The relay uses the spare pin D5.
const uint8_t PIN_RELAY = D5;             // GPIO14
// Most relay modules work inverted: the relay pulls in when the IN leg goes LOW. Write false if
// yours pulls in on HIGH.
const bool RELAY_ACTIVE_LOW = true;

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Relay Switch";
const char TEXT_ON[] = "ON";
const char TEXT_OFF[] = "OFF";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
a{display:block;width:240px;height:240px;margin:0 auto;border-radius:50%;background:#334155;
color:#f8fafc;font-size:36px;font-weight:bold;line-height:240px;text-decoration:none}
a.on{background:#22c55e;color:#0f172a}
</style></head><body>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
bool relayOn = false;
bool wifiUp = false;
bool hintDone = false;

// Switches the relay on or off. The level written to the pin depends on the kind of module.
void setRelay(bool on) {
  relayOn = on;
  digitalWrite(PIN_RELAY, on == RELAY_ACTIVE_LOW ? LOW : HIGH);
}

// Builds the page and sends it to the browser: one big button that shows the current state.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += relayOn ? "</h1><a class=\"on\" href=\"/toggle\">" : "</h1><a href=\"/toggle\">";
  html += relayOn ? TEXT_ON : TEXT_OFF;
  html += "</a></body></html>";
  // The browser must not keep a copy of the page; every tap has to reach the board.
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", html);
}

// An address that has done its job sends the browser back to the root page (303). The address bar
// always shows / and reloading the page does not repeat the last tap.
void goHome() {
  server.sendHeader("Location", "/");
  server.send(303);
}

// Every address has its own function; it runs when the browser asks for that address.
void handleRoot() {
  sendPage();
}

// The address of the button: flips the state (off if it was on, on if it was off).
void handleToggle() {
  setRelay(!relayOn);
  Serial.println(relayOn ? "Relay on" : "Relay off");
  goHome();
}

void handleNotFound() {
  server.send(404, "text/plain; charset=utf-8", TEXT_NOT_FOUND);
}

// Watches the connection: prints the IP address once connected and reports a drop. The ESP8266
// rejoins a lost network by itself.
void checkWifi() {
  bool up = WiFi.status() == WL_CONNECTED;
  if (up && !wifiUp) {
    hintDone = true;
    Serial.println("Wi-Fi connected");
    Serial.print("Open in your browser: ");
    Serial.print("http://");
    Serial.println(WiFi.localIP());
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
  // The level is written first and the pin becomes an output after that, so the relay does not
  // click even for a moment at start.
  setRelay(false);
  pinMode(PIN_RELAY, OUTPUT);
  Serial.println();
  Serial.println("Web relay switch");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Put your Wi-Fi name and password in the code");
  }
  Serial.println("Connecting to Wi-Fi");
  // The board opens no network of its own, it joins yours
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/toggle", handleToggle);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop never waits: a long delay would freeze the page and can drop the Wi-Fi.
void loop() {
  checkWifi();
  server.handleClient();                  // Handles a waiting request
}
