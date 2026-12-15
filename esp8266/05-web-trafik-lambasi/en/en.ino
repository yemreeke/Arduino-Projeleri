// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Traffic Light: Red, Yellow, Green and an Automatic Cycle from Your Phone with a NodeMCU
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and serves a traffic light page. Open
// the board's IP address in the browser of a phone on the same network and
// you get three round lamps: tap one and that LED turns on or off. The
// button below starts the automatic cycle: red, green, yellow. The board
// keeps answering the page during the cycle because it times it with
// millis, not delay.
//
// Pins:
//   D7 (GPIO13) -> 220 ohm resistor -> red LED anode (long leg)
//   D6 (GPIO12) -> 220 ohm resistor -> yellow LED anode (long leg)
//   D5 (GPIO14) -> 220 ohm resistor -> green LED anode (long leg)
//   GND         -> cathodes of the three LEDs (short leg, minus rail)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// D3, D4 and D8 have a special job while the board starts; the lamps use the spare pins D5, D6 and
// D7.
const uint8_t PIN_RED = D7;               // GPIO13
const uint8_t PIN_YELLOW = D6;            // GPIO12
const uint8_t PIN_GREEN = D5;             // GPIO14

// ============ AUTO CYCLE ============
// How long each lamp stays on in the automatic cycle (ms). The order: red, green, yellow.
const unsigned long PHASE_MS[] = {3000, 3000, 1500};

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Traffic Light";
const char TEXT_AUTO[] = "AUTO";
const char TEXT_STOP[] = "STOP";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 20px}
div{width:136px;margin:0 auto 24px;padding:16px 0 2px;border-radius:40px;background:#1e293b}
div a{display:block;width:104px;height:104px;margin:0 auto 14px;border-radius:50%;
background:#334155}
a.red.on{background:#ef4444}
a.yellow.on{background:#facc15}
a.green.on{background:#22c55e}
a.b{display:block;max-width:300px;margin:0 auto;padding:26px 0;border-radius:24px;
background:#334155;color:#f8fafc;font-size:28px;font-weight:bold;text-decoration:none}
a.b.on{background:#38bdf8;color:#0f172a}
</style></head><body>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
bool redOn = false;
bool yellowOn = false;
bool greenOn = false;
bool autoMode = false;
uint8_t phase = 0;                        // 0 red, 1 green, 2 yellow
unsigned long phaseStart = 0;
bool wifiUp = false;
bool hintDone = false;

// Sets all three lamps at once and reports it on the Serial port: 1 is on, 0 is off.
void setLamps(bool red, bool yellow, bool green) {
  redOn = red;
  yellowOn = yellow;
  greenOn = green;
  digitalWrite(PIN_RED, red ? HIGH : LOW);
  digitalWrite(PIN_YELLOW, yellow ? HIGH : LOW);
  digitalWrite(PIN_GREEN, green ? HIGH : LOW);
  Serial.print("Red Yellow Green: ");
  Serial.print(red);
  Serial.print(yellow);
  Serial.println(green);
}

// Switches the automatic cycle off; it leaves the lamps alone.
void stopAuto() {
  if (autoMode) {
    autoMode = false;
    Serial.println("Auto cycle stopped");
  }
}

// Adds one round lamp to the page. The color name gives both the looks (CSS class) and the address:
// /red for "red". A lit lamp also gets the class "on".
void addLamp(String &html, const char *color, bool on) {
  html += "<a class=\"";
  html += color;
  html += on ? " on\" href=\"/" : "\" href=\"/";
  html += color;
  html += "\"></a>";
}

// Builds the page for the current state and sends it to the browser: three lamps and the auto
// button.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><div>";
  addLamp(html, "red", redOn);
  addLamp(html, "yellow", yellowOn);
  addLamp(html, "green", greenOn);
  html += autoMode ? "</div><a class=\"b on\" href=\"/auto\">" : "</div><a class=\"b\" href=\"/auto\">";
  html += autoMode ? TEXT_STOP : TEXT_AUTO;
  html += "</a></body></html>";
  // The browser must not keep a copy of the page; every tap has to reach the board.
  server.sendHeader("Cache-Control", "no-store");
  // During the automatic cycle the browser reloads the page every second; the lamps on the screen
  // follow the LEDs.
  if (autoMode) {
    server.sendHeader("Refresh", "1");
  }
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

// Tapping a lamp stops the automatic cycle and flips only that lamp.
void handleRed() {
  stopAuto();
  setLamps(!redOn, yellowOn, greenOn);
  goHome();
}

void handleYellow() {
  stopAuto();
  setLamps(redOn, !yellowOn, greenOn);
  goHome();
}

void handleGreen() {
  stopAuto();
  setLamps(redOn, yellowOn, !greenOn);
  goHome();
}

// The auto button: starts the cycle at red when it is off, stops it and turns the lamps off when it
// is on.
void handleAuto() {
  if (autoMode) {
    stopAuto();
    setLamps(false, false, false);
  } else {
    autoMode = true;
    phase = 0;
    phaseStart = millis();
    Serial.println("Auto cycle started");
    setLamps(true, false, false);
  }
  goHome();
}

void handleNotFound() {
  server.send(404, "text/plain; charset=utf-8", TEXT_NOT_FOUND);
}

// The clock of the automatic cycle: moves on to the next lamp once the current one has had its
// time. It never waits, it only looks at the time that has passed, so loop keeps turning and the
// page keeps working.
void runAuto() {
  if (!autoMode || millis() - phaseStart < PHASE_MS[phase]) {
    return;
  }
  phase = (phase + 1) % 3;
  phaseStart = millis();
  setLamps(phase == 0, phase == 2, phase == 1);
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
  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_YELLOW, OUTPUT);
  pinMode(PIN_GREEN, OUTPUT);
  digitalWrite(PIN_RED, LOW);             // Start with the lamps off
  digitalWrite(PIN_YELLOW, LOW);
  digitalWrite(PIN_GREEN, LOW);
  Serial.println();
  Serial.println("Web traffic light");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Put your Wi-Fi name and password in the code");
  }
  Serial.println("Connecting to Wi-Fi");
  // The board opens no network of its own, it joins yours
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/red", handleRed);
  server.on("/yellow", handleYellow);
  server.on("/green", handleGreen);
  server.on("/auto", handleAuto);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop never waits: a long delay would freeze the page and can drop the Wi-Fi.
void loop() {
  checkWifi();
  runAuto();
  server.handleClient();                  // Handles a waiting request
}
