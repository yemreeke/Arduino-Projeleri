// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Web Light Meter: Measure the Room Light with an LDR and See It as a Percentage on Your Phone
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and measures the light in the room.
// Open the board's IP address in the browser of a phone on the same
// network: the page shows the light level as a percentage. Cover the LDR
// with your hand and the number drops; shine a light on it and it rises.
// The page asks the board for the value twice a second.
//
// Pins:
//   3V3         -> one leg of the LDR
//   A0 -> the other leg of the LDR + 10k resistor
//   GND         -> the other leg of the 10k resistor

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
const unsigned long READ_MS = 250;        // ms

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Light Meter";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
p{font-size:84px;font-weight:bold;margin:0 0 28px;color:#facc15}
div{max-width:300px;height:28px;margin:0 auto;border-radius:14px;background:#334155;overflow:hidden}
i{display:block;height:28px;background:#facc15}
</style></head><body>)rawliteral";

// The script of the page: twice a second it asks the board for /value, writes the percentage it
// gets and fills the bar that far.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/value').then(function(r){return r.text()}).then(function(t){
document.getElementById('n').textContent=t+'%';
document.getElementById('b').style.width=t+'%';
})},500);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
int lightPercent = 0;
unsigned long lastRead = 0;
bool wifiUp = false;
bool hintDone = false;

// Measures the light: turns the A0 value (0 to 1023) into a percentage. The more light the LDR
// gets, the lower its resistance and the higher the voltage on A0.
void readLight() {
  if (millis() - lastRead < READ_MS) {
    return;
  }
  lastRead = millis();
  int percent = map(analogRead(A0), 0, 1023, 0, 100);
  if (percent != lightPercent) {
    lightPercent = percent;
    Serial.print("Light: ");
    Serial.print(lightPercent);
    Serial.println("%");
  }
}

// Builds the page with the current value and sends it to the browser; the script keeps it up to
// date after that.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p id=\"n\">";
  html += lightPercent;
  html += "%</p><div><i id=\"b\" style=\"width:";
  html += lightPercent;
  html += "%\"></i></div>";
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
  String text = String(lightPercent);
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
  Serial.println("Web light meter");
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
  readLight();
  server.handleClient();                  // Handles a waiting request
}
