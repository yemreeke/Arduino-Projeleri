// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Page LED Control: Turn an LED On and Off from Your Phone with a NodeMCU
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and serves a small web page. Open the
// board's IP address in the browser of a phone on the same network and you
// get one big button; every tap turns the LED on the breadboard on or off.
// The IP address is printed to the Serial Monitor (115200).
//
// Pins:
//   D1 (GPIO5) -> 220 ohm resistor -> LED anode (long leg)
//   GND        -> LED cathode (short leg)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// D3, D4 and D8 have a special job while the board starts; the LED uses a spare pin such as D1.
const uint8_t PIN_LED = D1;               // GPIO5

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "LED Control";
const char TEXT_LED_ON[] = "LED is on";
const char TEXT_LED_OFF[] = "LED is off";
const char TEXT_TURN_ON[] = "TURN ON";
const char TEXT_TURN_OFF[] = "TURN OFF";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266 LED</title>
<style>
body{margin:0;padding:40px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 8px}
p{font-size:20px;color:#94a3b8;margin:0 0 40px}
a{display:block;max-width:300px;margin:0 auto;padding:48px 0;border-radius:28px;background:#334155;
color:#f8fafc;font-size:32px;font-weight:bold;text-decoration:none}
a.on{background:#facc15;color:#1f2937}
</style></head><body>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
bool ledOn = false;
bool wifiUp = false;
bool hintDone = false;

// Turns the LED on or off and reports it on the Serial port.
void setLed(bool on) {
  ledOn = on;
  digitalWrite(PIN_LED, on ? HIGH : LOW);
  Serial.println(on ? "LED on" : "LED off");
}

// Builds the page for the current LED state and sends it to the browser. The button is a link: it
// leads to /on while the LED is off and to /off while it is on.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p>";
  html += ledOn ? TEXT_LED_ON : TEXT_LED_OFF;
  html += "</p>";
  html += ledOn ? "<a class=\"on\" href=\"/off\">" : "<a href=\"/on\">";
  html += ledOn ? TEXT_TURN_OFF : TEXT_TURN_ON;
  html += "</a></body></html>";
  // The browser must not keep a copy of the page; every tap has to reach the board.
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", html);
}

// Every address has its own function; it runs when the browser asks for that address.
void handleRoot() {
  sendPage();
}

void handleOn() {
  setLed(true);
  sendPage();
}

void handleOff() {
  setLed(false);
  sendPage();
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
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);             // Start with the LED off
  Serial.println();
  Serial.println("LED from a web page");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Put your Wi-Fi name and password in the code");
  }
  Serial.println("Connecting to Wi-Fi");
  // The board opens no network of its own, it joins yours
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop never waits: a long delay would freeze the page and can drop the Wi-Fi.
void loop() {
  checkWifi();
  server.handleClient();                  // Handles a waiting request
}
