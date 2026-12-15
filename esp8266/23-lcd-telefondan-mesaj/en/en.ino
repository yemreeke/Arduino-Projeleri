// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 Send Messages to an LCD from Your Phone: Your Text on a 16x2 I2C Screen
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi and serves a page with a single text
// box. Open the board's IP address on your phone, type up to 32 characters
// and send: the message shows up at once on the 16x2 I2C LCD, split into
// two lines. Once connected, the LCD shows the board's address.
//
// Pins:
//   D1 (GPIO5)  -> LCD SCL
//   D2 (GPIO4)  -> LCD SDA
//   VIN (5 V)   -> LCD VCC
//   GND         -> LCD GND

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// The small board on the back of the LCD talks over the two wires of the I2C bus: SDA data, SCL
// clock. The LCD needs 5 V, so it goes to VIN.
const uint8_t PIN_SDA = D2;               // GPIO4
const uint8_t PIN_SCL = D1;               // GPIO5

// ============ LCD ============
// Most of these boards answer at 0x27; some at 0x3F. Try the other one if the screen stays blank.
const uint8_t LCD_ADDRESS = 0x27;
const int LCD_COLUMNS = 16;
const int LCD_ROWS = 2;
const int MESSAGE_MAX = LCD_COLUMNS * LCD_ROWS;

// ============ PAGE TEXTS ============
const char TEXT_TITLE[] = "Message to the Screen";
const char TEXT_SEND[] = "Send";
const char TEXT_NOT_FOUND[] = "Page not found";

// ============ WEB PAGE ============
// The fixed top of the page: UTF-8 encoding, a phone-friendly width and the looks (CSS).
const char PAGE_HEAD[] = R"rawliteral(<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>ESP8266</title>
<style>
body{margin:0;padding:28px 20px;background:#0f172a;color:#f8fafc;font-family:sans-serif;
text-align:center}
h1{font-size:24px;margin:0 0 22px}
pre{display:inline-block;margin:0 0 22px;padding:12px 16px;background:#1e3a8a;color:#e0f2fe;
font-size:20px;border-radius:8px;text-align:left}
input{width:100%;max-width:320px;font-size:20px;padding:12px;border-radius:10px;border:0}
button{margin-top:14px;font-size:20px;padding:12px 32px;border:0;border-radius:10px;
background:#34d399;color:#0f172a}
</style></head><body>)rawliteral";

ESP8266WebServer server(80);              // Port 80: the web default
LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);
bool lcdFound = false;
String message = "";
bool wifiUp = false;
bool hintDone = false;

// The LCD only knows plain Latin letters. Every letter outside ASCII in the text from the phone
// (several bytes in UTF-8) becomes a single question mark; the text is cut to 32 characters.
String cleanText(const String &text) {
  String result = "";
  for (unsigned int i = 0; i < text.length() && (int)result.length() < MESSAGE_MAX; i++) {
    uint8_t c = text.charAt(i);
    if (c >= 32 && c <= 126) {
      result += (char)c;
    } else if (c >= 0xC0) {
      result += '?';                      // First byte of a UTF-8 letter
    }
  }
  return result;
}

// Splits the message into two lines: the first 16 characters on top, the next 16 below.
void showMessage() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(message.substring(0, LCD_COLUMNS));
  lcd.setCursor(0, 1);
  lcd.print(message.substring(LCD_COLUMNS));
}

// Builds the page: the title, a two-line preview of the message on the LCD and the box to send.
void sendPage() {
  String html = PAGE_HEAD;
  html += "<h1>";
  html += TEXT_TITLE;
  html += "</h1><pre>";
  html += message.substring(0, LCD_COLUMNS);
  html += "\n";
  html += message.substring(LCD_COLUMNS);
  html += "</pre><form action=\"/msg\" method=\"post\"><input name=\"t\" maxlength=\"32\" autocomplete=\"off\">";
  html += "<br><button>";
  html += TEXT_SEND;
  html += "</button></form></body></html>";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", html);
}

// Every address has its own function; it runs when the browser asks for that address.
void handleRoot() {
  sendPage();
}

// The text sent by the form arrives in the field t. It is cleaned and written to the LCD; the
// browser goes back to the main page with a 303, so a reload does not send the form again.
void handleMessage() {
  if (server.hasArg("t")) {
    message = cleanText(server.arg("t"));
    showMessage();
    Serial.print("Message: ");
    Serial.println(message);
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleNotFound() {
  server.send(404, "text/plain; charset=utf-8", TEXT_NOT_FOUND);
}

// Watches the connection: once joined it prints the IP address to the Serial port and the LCD, and
// reports a drop. The ESP8266 rejoins a lost network by itself.
void checkWifi() {
  bool up = WiFi.status() == WL_CONNECTED;
  if (up && !wifiUp) {
    hintDone = true;
    Serial.println("Wi-Fi connected");
    Serial.print("Open in your browser: ");
    Serial.print("http://");
    Serial.println(WiFi.localIP());
    if (message.length() == 0) {
      lcd.clear();
      lcd.print("http://");
      lcd.setCursor(0, 1);
      lcd.print(WiFi.localIP());
    }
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
  Serial.println("Phone to screen");
  // Starts the I2C bus and calls the address of the LCD: an answer means the screen is connected.
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.beginTransmission(LCD_ADDRESS);
  lcdFound = Wire.endTransmission() == 0;
  if (!lcdFound) {
    Serial.println("Screen not found. Check the SDA and SCL wires");
  }
  lcd.init();
  lcd.backlight();
  lcd.print("Wi-Fi...");
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Put your Wi-Fi name and password in the code");
  }
  Serial.println("Connecting to Wi-Fi");
  // The board opens no network of its own, it joins yours
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  server.on("/", handleRoot);
  server.on("/msg", HTTP_POST, handleMessage);
  server.onNotFound(handleNotFound);
  server.begin();
}

// loop never waits: a long delay would freeze the page and can drop the Wi-Fi.
void loop() {
  checkWifi();
  server.handleClient();                  // Handles a waiting request
}
