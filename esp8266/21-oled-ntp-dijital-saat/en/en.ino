// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 OLED NTP Digital Clock: Time, Date and Day Name on a 0.96 Inch Screen
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi, learns the time from an NTP server on
// the internet and shows the time, the date and the day name on a 0.96
// inch OLED screen. The screen is redrawn every second; no battery or
// clock module is needed.
//
// Pins:
//   D1 (GPIO5)  -> OLED SCL
//   D2 (GPIO4)  -> OLED SDA
//   3V3         -> OLED VCC
//   GND         -> OLED GND

#include <ESP8266WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <time.h>

// ============ WI-FI NETWORK ============
// Write the name and password of your own network inside the quotes. The ESP8266 only joins 2.4 GHz
// networks.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Time until the hint (ms)

// ============ PINS ============
// The OLED talks over the two wires of the I2C bus: SDA carries the data, SCL the clock signal. D1
// and D2 are the default I2C pins of the ESP8266.
const uint8_t PIN_SDA = D2;               // GPIO4
const uint8_t PIN_SCL = D1;               // GPIO5

// ============ OLED ============
// Most 0.96 inch OLEDs answer at address 0x3C; try 0x3D if the screen stays blank.
const uint8_t OLED_ADDRESS = 0x3C;
const int SCREEN_WIDTH = 128;             // pixels
const int SCREEN_HEIGHT = 64;             // pixels

// ============ CLOCK ============
// The time zone in seconds: Turkiye is UTC+3 with no daylight saving. Change the 3 for another
// country.
const long UTC_OFFSET_S = 3 * 3600;
const char *const NTP_SERVER = "pool.ntp.org";
// Until the board learns the time, time returns a small number; past this date (2020) the clock is
// set.
const time_t CLOCK_SET_AFTER = 1600000000;
// The day names start with Sunday. The OLED font only has plain Latin letters; use letters without
// accents for your own language.
const char *const DAY_NAMES[7] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
bool oledFound = false;
bool clockSet = false;
time_t shownTime = -1;            // Draw on the very first pass
bool wifiUp = false;
bool hintDone = false;

// Until the time arrives the screen shows what the board waits for: first Wi-Fi, then NTP. The dots
// grow by one every second; they show that the board is running.
void drawWaiting(time_t now) {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(4, 18);
  display.print(wifiUp ? "NTP" : "Wi-Fi");
  for (int i = 0; i < now % 4; i++) {
    display.fillRect(4 + i * 12, 44, 6, 6, SSD1306_WHITE);
  }
  display.display();
}

// Draws the whole screen: the day name and the date on top, big hours and minutes in the middle
// with the seconds beside them, and a seconds bar at the bottom that fills up every minute.
void drawClock(time_t now) {
  struct tm *t = localtime(&now);
  char text[12];
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(DAY_NAMES[t->tm_wday]);
  strftime(text, sizeof(text), "%d.%m.%Y", t);
  display.setCursor(SCREEN_WIDTH - 60, 0);
  display.print(text);
  strftime(text, sizeof(text), "%H:%M", t);
  display.setTextSize(3);
  display.setCursor(4, 22);
  display.print(text);
  strftime(text, sizeof(text), "%S", t);
  display.setTextSize(2);
  display.setCursor(100, 29);
  display.print(text);
  display.fillRect(0, 60, (t->tm_sec + 1) * SCREEN_WIDTH / 60, 4, SSD1306_WHITE);
  display.display();
}

// Looks at the clock on every pass but redraws the screen only when the second changes. It never
// waits; there is no delay.
void updateScreen() {
  time_t now = time(nullptr);
  if (now == shownTime) {
    return;
  }
  shownTime = now;
  if (now < CLOCK_SET_AFTER) {
    drawWaiting(now);
    return;
  }
  if (!clockSet) {
    clockSet = true;
    Serial.println("Time received");
  }
  drawClock(now);
}

// Watches the connection: reports when it is made and when it drops. The ESP8266 rejoins a lost
// network by itself.
void checkWifi() {
  bool up = WiFi.status() == WL_CONNECTED;
  if (up && !wifiUp) {
    hintDone = true;
    Serial.println("Wi-Fi connected");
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
  Serial.println("NTP digital clock");
  // Starts the I2C bus and calls the address of the OLED: an answer means the screen is connected.
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.beginTransmission(OLED_ADDRESS);
  oledFound = Wire.endTransmission() == 0;
  if (!oledFound) {
    Serial.println("Screen not found. Check the SDA and SCL wires");
  }
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  display.setTextColor(SSD1306_WHITE);
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Put your Wi-Fi name and password in the code");
  }
  Serial.println("Connecting to Wi-Fi");
  // The board opens no network of its own, it joins yours
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  // Tells the board the time zone and the server. Once on Wi-Fi the board asks for the time by
  // itself and refreshes it now and then.
  configTime(UTC_OFFSET_S, 0, NTP_SERVER);
}

// loop never waits: a long delay would freeze the clock and can drop the Wi-Fi.
void loop() {
  checkWifi();
  updateScreen();
}
