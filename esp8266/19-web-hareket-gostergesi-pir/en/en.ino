// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Motion Indicator: The Page on Your Phone Turns Red When the PIR Sensor Sees Motion
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and watches a PIR sensor. Open the
// board's IP address in the browser of a phone on the same network: when
// the sensor sees motion the page turns red and writes which motion it was
// and at what time. The sensor warms up for 30 seconds after power-up;
// signals that arrive in that time do not count.
//
// Pins:
//   GND         -> PIR sensor GND
//   D2 (GPIO4)  -> PIR sensor OUT
//   VIN (5 V)   -> PIR sensor VCC

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// D3, D4 and D8 have a special job while the board starts; the sensor uses the spare pin D2.
const uint8_t PIN_PIR = D2;               // GPIO4
// After power-up the HC-SR501 takes a while to learn the room and may give false signals meanwhile.
const unsigned long WARMUP_MS = 30000;    // ms

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Motion Indicator";
const char TEXT_MOTION[] = "MOTION";
const char TEXT_QUIET[] = "NO MOTION";
const char TEXT_WARMUP[] = "WARMING UP";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
p{display:none;max-width:300px;margin:0 auto;padding:44px 0;border-radius:24px;font-size:26px;
font-weight:bold;background:#334155}
p.a{background:#ef4444}
p.c{background:#a16207}
.on p.a,.off p.b,.wait p.c{display:block}
div{font-size:72px;font-weight:bold;margin:24px 0 0;color:#38bdf8}
span{display:block;font-size:26px;margin:8px 0 0;color:#94a3b8}
</style></head>)rawliteral";

// The script of the page: twice a second it asks the board for /value and gets a short text like 1
// 3 12: the state (0 no motion, 1 motion, 2 warming up), the motion count and the seconds since the
// last motion. It works out the time of the last motion from the phone's own clock.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/value').then(function(r){return r.text()}).then(function(t){
var p=t.split(' ');
document.body.className=['off','on','wait'][p[0]];
document.getElementById('n').textContent=p[1];
if(p[1]>0)document.getElementById('s').textContent=new Date(Date.now()-p[2]*1000).toLocaleTimeString();
})},500);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
bool ready = false;
bool motion = false;
unsigned int motionCount = 0;
unsigned long lastMotion = 0;
bool wifiUp = false;
bool hintDone = false;

// Reads the sensor. The HC-SR501 drives its OUT leg HIGH when it sees motion and holds it for a few
// seconds. Signals that arrive before the warm-up is over do not count.
void readMotion() {
  if (!ready) {
    if (millis() < WARMUP_MS) {
      return;
    }
    ready = true;
    Serial.println("Sensor ready");
  }
  bool now = digitalRead(PIN_PIR) == HIGH;
  if (now == motion) {
    return;
  }
  motion = now;
  if (motion) {
    motionCount++;
    lastMotion = millis();
    Serial.print("Motion: ");
    Serial.println(motionCount);
  } else {
    Serial.println("Motion ended");
  }
}

// Packs the state into one text: the state, the motion count and the seconds since the last motion.
String valueText() {
  String text = !ready ? "2 " : motion ? "1 " : "0 ";
  text += motionCount;
  text += " ";
  text += (millis() - lastMotion) / 1000;
  return text;
}

// Builds the page for the current state and sends it to the browser. All three sentences are in the
// page; the looks (CSS) pick the one that shows.
void sendPage() {
  String html = PAGE_HEAD;
  html += !ready ? "<body class=\"wait\">" : motion ? "<body class=\"on\">" : "<body class=\"off\">";
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p class=\"a\">";
  html += TEXT_MOTION;
  html += "</p><p class=\"b\">";
  html += TEXT_QUIET;
  html += "</p><p class=\"c\">";
  html += TEXT_WARMUP;
  html += "</p><div id=\"n\">";
  html += motionCount;
  html += "</div><span id=\"s\"></span>";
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
  String text = valueText();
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
  pinMode(PIN_PIR, INPUT);
  Serial.println();
  Serial.println("Web motion indicator");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Put your Wi-Fi name and password in the code");
  }
  Serial.println("Connecting to Wi-Fi");
  // The board opens no network of its own, it joins yours
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.println("Sensor warming up");

  server.on("/", handleRoot);
  server.on("/value", handleValue);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop never waits: a long delay would freeze the page and can drop the Wi-Fi.
void loop() {
  checkWifi();
  readMotion();
  server.handleClient();                  // Handles a waiting request
}
