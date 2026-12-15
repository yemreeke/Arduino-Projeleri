// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 DHT11 Web Thermometer: See the Temperature and Humidity of Your Room on Your Phone
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and measures the temperature and
// humidity of the room with a DHT11. Open the board's IP address in the
// browser of any phone on the same network: the page shows the temperature
// and the humidity and updates itself every two seconds. If the sensor
// cannot be read you see dashes instead of numbers.
//
// Pins:
//   GND         -> DHT11 GND (-)
//   3V3         -> DHT11 VCC (+)
//   D2 (GPIO4)  -> DHT11 DATA (S, OUT)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DHT.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// D3, D4 and D8 have a special job while the board starts; the sensor uses the spare pin D2.
const uint8_t PIN_DHT = D2;               // GPIO4
const unsigned long READ_MS = 2000;       // ms

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Room Thermometer";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
p{font-size:84px;font-weight:bold;margin:0 0 20px;color:#fb923c}
p.h{color:#38bdf8}
</style></head><body>)rawliteral";

// The script of the page: every two seconds it asks the board for /value and gets a short text like
// 23 45: the temperature and the humidity. When the sensor cannot be read the answer is a dash.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
setInterval(function(){
fetch('/value').then(function(r){return r.text()}).then(function(t){
var p=t.split(' ');
document.getElementById('t').textContent=p[0];
document.getElementById('h').textContent=p[1]||'-';
})},2000);
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
DHT dht(PIN_DHT, DHT11);
int temperature = 0;
int humidity = 0;
bool sensorOk = false;
bool failShown = false;
unsigned long lastRead = 0;
bool wifiUp = false;
bool hintDone = false;

// Reads the sensor every two seconds; a DHT11 asked more often returns errors. When a read fails
// (NAN) the old values are not shown and the page writes dashes.
void readSensor() {
  if (millis() - lastRead < READ_MS) {
    return;
  }
  lastRead = millis();
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h)) {
    sensorOk = false;
    if (!failShown) {
      failShown = true;
      Serial.println("Sensor read failed");
    }
    return;
  }
  sensorOk = true;
  failShown = false;
  temperature = lround(t);
  humidity = lround(h);
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" C  ");
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println("%");
}

// Joins the temperature and the humidity into one text: 23 45. A dash when the sensor cannot be
// read.
String valueText() {
  if (!sensorOk) {
    return "-";
  }
  String text = String(temperature);
  text += " ";
  text += humidity;
  return text;
}

// Builds the page with the current values and sends it to the browser; the script keeps it up to
// date after that.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><p><span id=\"t\">";
  html += sensorOk ? String(temperature) : String("-");
  html += "</span> &deg;C</p><p class=\"h\"><span id=\"h\">";
  html += sensorOk ? String(humidity) : String("-");
  html += "</span> %</p>";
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
  dht.begin();
  Serial.println();
  Serial.println("DHT11 web thermometer");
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
  readSensor();
  server.handleClient();                  // Handles a waiting request
}
