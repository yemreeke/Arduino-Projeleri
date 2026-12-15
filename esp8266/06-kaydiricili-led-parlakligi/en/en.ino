// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 LED Brightness with a Web Slider: PWM Dimming from Your Phone with a NodeMCU
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and serves a page with a single
// slider. Open the board's IP address in the browser of a phone on the
// same network and move the slider: the LED follows your finger. The board
// sets the brightness with PWM: it switches the pin on and off very fast,
// and the longer the on share, the brighter the LED looks.
//
// Pins:
//   D5 (GPIO14) -> 220 ohm resistor -> LED anode (long leg)
//   GND         -> LED cathode (short leg, minus rail)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// D3, D4 and D8 have a special job while the board starts; the LED uses the spare pin D5.
const uint8_t PIN_LED = D5;               // GPIO14

// ============ BRIGHTNESS ============
// The top PWM value. Core 3.x counts to 255 by default, older cores to 1023; setup fixes the range
// so the code works the same on both.
const int PWM_MAX = 255;

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "LED Brightness";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
p{font-size:72px;font-weight:bold;margin:0 0 28px;color:#facc15}
input{width:100%;max-width:320px;height:56px;accent-color:#facc15}
</style></head><body>)rawliteral";

// The script of the page: every slider move shows the number and asks the board for /set?v=NUMBER.
// While one request is on its way it only remembers the newest value and sends it next, so the
// board is never flooded.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
var busy=false,next=-1;
function send(v){
document.getElementById('p').textContent=v+'%';
if(busy){next=v;return}
busy=true;
fetch('/set?v='+v).then(done,done);
}
function done(){busy=false;if(next>=0){var v=next;next=-1;send(v)}}
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
int percent = 0;
bool wifiUp = false;
bool hintDone = false;

// Turns the percentage (0-100) into a PWM value and writes it to the LED pin.
void setBrightness(int value) {
  percent = constrain(value, 0, 100);
  analogWrite(PIN_LED, map(percent, 0, 100, 0, PWM_MAX));
  Serial.print("Brightness: ");
  Serial.print(percent);
  Serial.println("%");
}

// Builds the page for the current brightness and sends it to the browser: the number and the
// slider.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p id=\"p\">";
  html += percent;
  html += "%</p><input type=\"range\" min=\"0\" max=\"100\" value=\"";
  html += percent;
  html += "\" oninput=\"send(this.value)\">";
  html += PAGE_SCRIPT;
  // The browser must not keep a copy of the page; every tap has to reach the board.
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", html);
}

// Every address has its own function; it runs when the browser asks for that address.
void handleRoot() {
  sendPage();
}

// The slider asks for this address: v is the new percentage. The answer is just the number, the
// page stays where it is.
void handleSet() {
  if (server.hasArg("v")) {
    setBrightness(server.arg("v").toInt());
  }
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain", String(percent));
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
  analogWriteRange(PWM_MAX);
  digitalWrite(PIN_LED, LOW);             // Start with the LED off
  Serial.println();
  Serial.println("Slider LED");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Put your Wi-Fi name and password in the code");
  }
  Serial.println("Connecting to Wi-Fi");
  // The board opens no network of its own, it joins yours
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/set", handleSet);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop never waits: a long delay would freeze the page and can drop the Wi-Fi.
void loop() {
  checkWifi();
  server.handleClient();                  // Handles a waiting request
}
