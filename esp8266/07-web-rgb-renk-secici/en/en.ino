// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 RGB LED Color Picker on the Web: Pick a Color on Your Phone and a NodeMCU Shows It at Once
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and serves a page with a color picker.
// Open the board's IP address in the browser of a phone on the same
// network and pick a color: the RGB LED shows it. Every color is a mix of
// red, green and blue; the board sets the three brightness values with
// PWM.
//
// Pins:
//   D7 (GPIO13) -> 220 ohm resistor -> RGB LED red leg
//   D6 (GPIO12) -> 220 ohm resistor -> RGB LED green leg
//   D5 (GPIO14) -> 220 ohm resistor -> RGB LED blue leg
//   GND         -> RGB LED long leg (common cathode)

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// D3, D4 and D8 have a special job while the board starts; the three colors use the spare pins D5,
// D6 and D7.
const uint8_t PIN_RED = D7;               // GPIO13
const uint8_t PIN_GREEN = D6;             // GPIO12
const uint8_t PIN_BLUE = D5;              // GPIO14

// ============ RGB LED TYPE ============
// Common cathode: the long leg goes to GND, keep false. Common anode: the long leg goes to 3V,
// write true and the code turns every value upside down (0 is full brightness, 255 is off).
const bool COMMON_ANODE = false;
// The top PWM value. Core 3.x counts to 255 by default, older cores to 1023; setup fixes the range
// so the code works the same on both.
const int PWM_MAX = 255;

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Color Picker";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:26px;margin:0 0 28px}
input{width:220px;height:220px;padding:0;border:0;border-radius:24px;background:none}
p{font-size:40px;font-weight:bold;margin:24px 0 0;font-family:monospace}
</style></head><body>)rawliteral";

// The script of the page: every new color shows its code and asks the board for /set?c=RRGGBB.
// While one request is on its way it only remembers the newest color and sends it next, so the
// board is never flooded.
const char PAGE_SCRIPT[] = R"rawliteral(<script>
var busy=false,next='';
function send(v){
document.getElementById('p').textContent=v;
if(busy){next=v;return}
busy=true;
fetch('/set?c='+v.substring(1)).then(done,done);
}
function done(){busy=false;if(next){var v=next;next='';send(v)}}
</script></body></html>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
long color = 0;                           // 0xRRGGBB
bool wifiUp = false;
bool hintDone = false;

// Writes one color channel (0-255). A common anode LED lights while the pin is LOW, so its value is
// turned upside down.
void writeChannel(uint8_t pin, int level) {
  analogWrite(pin, COMMON_ANODE ? PWM_MAX - level : level);
}

// The color as text for the page and the Serial port, for example #ff8800.
String colorCode() {
  char text[8];
  snprintf(text, sizeof(text), "#%06lx", color);
  return String(text);
}

// Splits the color into red, green and blue (0-255 each) and writes the three pins.
void setColor(long value) {
  color = value & 0xFFFFFF;
  writeChannel(PIN_RED, (color >> 16) & 0xFF);
  writeChannel(PIN_GREEN, (color >> 8) & 0xFF);
  writeChannel(PIN_BLUE, color & 0xFF);
  Serial.print("Color: ");
  Serial.println(colorCode());
}

// Builds the page for the current color and sends it to the browser: the color picker and the color
// code.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><input type=\"color\" value=\"";
  html += colorCode();
  html += "\" oninput=\"send(this.value)\"><p id=\"p\">";
  html += colorCode();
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

// The color picker asks for this address: c is the new color as six hex digits. The answer is just
// the color code, the page stays where it is.
void handleSet() {
  if (server.hasArg("c")) {
    setColor(strtol(server.arg("c").c_str(), nullptr, 16));
  }
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain", colorCode());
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
  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_BLUE, OUTPUT);
  analogWriteRange(PWM_MAX);
  writeChannel(PIN_RED, 0);               // Start with the LED off
  writeChannel(PIN_GREEN, 0);
  writeChannel(PIN_BLUE, 0);
  Serial.println();
  Serial.println("Web RGB color picker");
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
