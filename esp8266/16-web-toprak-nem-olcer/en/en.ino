// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Soil Moisture Meter: See the Moisture of Your Plant Pot on Your Phone and Know When to Water
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and measures the moisture of the soil
// in a plant pot. Open the board's IP address in the browser of a phone on
// the same network: the page shows the moisture as a percentage and warns
// that it is time to water once the soil gets dry. You set the dry and wet
// values for your own sensor.
//
// Pins:
//   GND         -> soil moisture sensor GND
//   3V3         -> soil moisture sensor VCC
//   A0 -> soil moisture sensor AO (AOUT)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ MEASUREMENT ============
// A0 is the only analog input of the board; the NodeMCU reads 0 to 3.3 V as 0 to 1023. Reading A0
// on every pass disturbs the Wi-Fi, so the readings are spaced out.
const unsigned long READ_MS = 1000;       // ms

// ============ CALIBRATION ============
// Write the raw values you see on the Serial port with the sensor in air and in a glass of water
// here. A capacitive sensor reads high when dry and low when wet.
const int DRY_VALUE = 850;
const int WET_VALUE = 400;
const int WATER_BELOW = 30;               // %

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Soil Moisture";
const char TEXT_WATER[] = "TIME TO WATER";
const char TEXT_MOIST[] = "SOIL IS MOIST";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
div{font-size:84px;font-weight:bold;margin:0 0 28px;color:#38bdf8}
p{max-width:300px;margin:0 auto;padding:32px 0;border-radius:24px;font-size:24px;font-weight:bold;
background:#166534}
p.a{display:none;background:#f97316;color:#0f172a}
.dry p.a{display:block}
.dry p.b{display:none}
</style></head>)rawliteral";

// The script of the page: once a second it asks the board for /value and gets a short text like 42
// 0: the moisture percentage, then 1 if the plant needs water. It writes the number and shows or
// hides the warning.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/value').then(function(r){return r.text()}).then(function(t){
var p=t.split(' ');
document.getElementById('n').textContent=p[0]+'%';
document.body.className=p[1]=='1'?'dry':'';
})},1000);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
int moisture = 0;
bool needsWater = false;
unsigned long lastRead = 0;
bool wifiUp = false;
bool hintDone = false;

// Measures the soil: turns the raw value into 0 to 100 percent between dry and wet (values outside
// the range are pulled to the limit) and decides whether the plant needs water. The raw value is
// printed to the Serial port too, for calibration.
void readSoil() {
  if (millis() - lastRead < READ_MS) {
    return;
  }
  lastRead = millis();
  int raw = analogRead(A0);
  moisture = map(constrain(raw, WET_VALUE, DRY_VALUE), DRY_VALUE, WET_VALUE, 0, 100);
  needsWater = moisture < WATER_BELOW;
  Serial.print("Moisture: ");
  Serial.print(moisture);
  Serial.print("% (");
  Serial.print(raw);
  Serial.println(")");
}

// Builds the page for the current state and sends it to the browser. Both sentences are in the
// page; the looks (CSS) pick the one that shows.
void sendPage() {
  String html = PAGE_HEAD;
  html += needsWater ? "<body class=\"dry\"><h1>" : "<body><h1>";
  html += TEXT_TITLE;
  html += "</h1><div id=\"n\">";
  html += moisture;
  html += "%</div><p class=\"a\">";
  html += TEXT_WATER;
  html += "</p><p class=\"b\">";
  html += TEXT_MOIST;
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
  String text = String(moisture);
  text += needsWater ? " 1" : " 0";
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
  Serial.println();
  Serial.println("Web soil moisture meter");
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
  readSoil();
  server.handleClient();                  // Handles a waiting request
}
