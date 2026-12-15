// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Rain Alert: The Page on Your Phone Tells You When It Starts to Rain
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and checks a rain sensor every two
// seconds. Open the board's IP address in the browser of a phone on the
// same network: when water drops on the sensor the page says it is
// raining. The sensor only gets power at the moment of a measurement, so
// its plate does not corrode.
//
// Pins:
//   D5 (GPIO14) -> rain sensor module VCC
//   GND         -> rain sensor module GND
//   D2 (GPIO4)  -> rain sensor module DO

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// D3, D4 and D8 have a special job while the board starts; the sensor uses the spare pins D5 and
// D2. The module draws a few milliamps, which one pin can supply.
const uint8_t PIN_POWER = D5;             // GPIO14
const uint8_t PIN_RAIN = D2;              // GPIO4
const unsigned long MEASURE_MS = 2000;    // ms
const unsigned long SETTLE_MS = 100;      // ms

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Rain Alert";
const char TEXT_RAIN[] = "IT IS RAINING";
const char TEXT_DRY[] = "NO RAIN";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
p{max-width:300px;margin:0 auto;padding:64px 0;border-radius:24px;font-size:28px;font-weight:bold;
background:#334155}
p.a{display:none;background:#38bdf8;color:#0f172a}
.on p.a{display:block}
.on p.b{display:none}
</style></head>)rawliteral";

// The script of the page: once a second it asks the board for /value; the answer is 1 when it rains
// and 0 when it does not. It switches the look of the page to match.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/value').then(function(r){return r.text()}).then(function(t){
document.body.className=t=='1'?'on':'';
})},1000);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
bool raining = false;
bool powered = false;
unsigned long lastMeasure = 0;
bool wifiUp = false;
bool hintDone = false;

// Powers the sensor only while measuring: a sensor plate that carries current all the time
// corrodes. It switches the power on, reads the DO leg SETTLE_MS later and cuts the power. The
// module pulls DO LOW while the plate is wet.
void measureRain() {
  if (!powered) {
    if (millis() - lastMeasure < MEASURE_MS) {
      return;
    }
    lastMeasure = millis();
    digitalWrite(PIN_POWER, HIGH);
    powered = true;
    return;
  }
  if (millis() - lastMeasure < SETTLE_MS) {
    return;
  }
  bool wet = digitalRead(PIN_RAIN) == LOW;
  digitalWrite(PIN_POWER, LOW);
  powered = false;
  if (wet != raining) {
    raining = wet;
    Serial.println(raining ? "Rain started" : "Rain stopped");
  }
}

// Builds the page for the current state and sends it to the browser. Both sentences are in the
// page; the looks (CSS) pick the one that shows.
void sendPage() {
  String html = PAGE_HEAD;
  html += raining ? "<body class=\"on\"><h1>" : "<body><h1>";
  html += TEXT_TITLE;
  html += "</h1><p class=\"a\">";
  html += TEXT_RAIN;
  html += "</p><p class=\"b\">";
  html += TEXT_DRY;
  html += "</p>";
  html += PAGE_SCRIPT;
  // The browser must not keep a copy of the page; every tap has to reach the board.
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", html);
}

// Every address has its own function; it runs when the browser asks for that address.
void handleRoot() {
  sendPage();
}

// The script asks for this address. The answer is a short text, the page stays where it is.
void handleValue() {
  String text = raining ? "1" : "0";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain", text);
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
  pinMode(PIN_POWER, OUTPUT);
  digitalWrite(PIN_POWER, LOW);
  pinMode(PIN_RAIN, INPUT);
  Serial.println();
  Serial.println("Web rain alert");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Put your Wi-Fi name and password in the code");
  }
  Serial.println("Connecting to Wi-Fi");
  // The board opens no network of its own, it joins yours
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/value", handleValue);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop never waits: a long delay would freeze the page and can drop the Wi-Fi.
void loop() {
  checkWifi();
  measureRain();
  server.handleClient();                  // Handles a waiting request
}
