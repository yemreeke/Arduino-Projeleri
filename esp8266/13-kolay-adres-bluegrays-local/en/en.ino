// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Easy Address: No IP to Remember, Type bluegrays.local and Switch the LED from Your Phone
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and gives itself a name on the
// network. Without memorising the IP address, type bluegrays.local in the
// browser of a phone on the same network: the page that switches the LED
// opens. A service called mDNS announces the name to the phones; the IP
// address is printed to the Serial port as well.
//
// Pins:
//   D5 (GPIO14) -> 220 ohm resistor -> LED anode (long leg)
//   GND         -> LED cathode (short leg, minus rail)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ EASY ADDRESS ============
// The name of the board on the network: http://bluegrays.local in the browser opens this board. Two
// boards on one network need different names.
const char *const HOST_NAME = "bluegrays";

// ============ PINS ============
// D3, D4 and D8 have a special job while the board starts; the LED uses the spare pin D5.
const uint8_t PIN_LED = D5;               // GPIO14

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Easy Address";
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
a.on{background:#facc15;color:#0f172a}
</style></head><body>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
bool ledOn = false;
bool mdnsUp = false;
bool wifiUp = false;
bool hintDone = false;

// Switches the LED on or off.
void setLed(bool on) {
  ledOn = on;
  digitalWrite(PIN_LED, on ? HIGH : LOW);
}

// Announces the easy address. mDNS can only start while the Wi-Fi is up, so this runs on joining,
// not in setup.
void startMdns() {
  if (!mdnsUp && MDNS.begin(HOST_NAME)) {
    mdnsUp = true;
    MDNS.addService("http", "tcp", 80);
  }
  if (mdnsUp) {
    Serial.print("Easy address: ");
    Serial.print("http://");
    Serial.print(HOST_NAME);
    Serial.println(".local");
  }
}

// Builds the page and sends it to the browser: one big button that shows the current state.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += ledOn ? "</h1><a class=\"on\" href=\"/toggle\">" : "</h1><a href=\"/toggle\">";
  html += ledOn ? TEXT_ON : TEXT_OFF;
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
  setLed(!ledOn);
  Serial.println(ledOn ? "LED is on" : "LED is off");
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
    startMdns();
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
  setLed(false);
  Serial.println();
  Serial.println("Easy address: bluegrays.local");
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
  MDNS.update();                          // Answers the name questions
  server.handleClient();                  // Handles a waiting request
}
