// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 OLED Weather Display: Your City's Weather from Open-Meteo with an Icon
// ─────────────────────────────────────────
// The NodeMCU joins your home Wi-Fi, fetches the current weather of your
// city from the keyless Open-Meteo service and shows it on a 0.96 inch
// OLED screen with an icon: sun, cloud, rain, snow, storm or fog, the
// temperature beside it and the humidity and wind below. The weather is
// refreshed every 10 minutes.
//
// Pins:
//   D1 (GPIO5)  -> OLED SCL
//   D2 (GPIO4)  -> OLED SDA
//   3V3         -> OLED VCC
//   GND         -> OLED GND

#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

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

// ============ LOCATION ============
// The latitude and longitude of your city (Istanbul here). Tap your city on a map and copy the two
// numbers. The name on the screen is written with plain Latin letters.
const char *const LATITUDE = "41.01";
const char *const LONGITUDE = "28.98";
const char *const CITY_NAME = "ISTANBUL";

// ============ OPEN-METEO ============
// Open-Meteo needs no key. Only four current values are asked for, so the answer stays small.
const char *const API_URL = "http://api.open-meteo.com/v1/forecast";
const char *const API_FIELDS = "temperature_2m,relative_humidity_2m,wind_speed_10m,weather_code";
const unsigned long UPDATE_MS = 10UL * 60 * 1000;  // 10 minutes
const unsigned long RETRY_MS = 60UL * 1000;        // After an error

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
bool oledFound = false;
bool haveWeather = false;
float temperature = 0;
int humidity = 0;
float windSpeed = 0;
int weatherCode = 0;
int lastError = 0;
unsigned long nextFetch = 0;
bool wifiUp = false;
bool hintDone = false;

// Turns the WMO weather code into one of six icons. 0 clear, 1-3 cloudy, 45-48 fog, 51-67 and 80-82
// rain, 71-77 and 85-86 snow, 95 and above storm.
enum Icon { ICON_SUN, ICON_CLOUD, ICON_FOG, ICON_RAIN, ICON_SNOW, ICON_STORM };
Icon iconFor(int code) {
  if (code == 0) return ICON_SUN;
  if (code <= 3) return ICON_CLOUD;
  if (code == 45 || code == 48) return ICON_FOG;
  if ((code >= 51 && code <= 67) || (code >= 80 && code <= 82)) return ICON_RAIN;
  if ((code >= 71 && code <= 77) || code == 85 || code == 86) return ICON_SNOW;
  if (code >= 95) return ICON_STORM;
  return ICON_CLOUD;
}

// Draws the icon from ready shapes: circles, lines and triangles. (x, y) is the centre of the icon.
void drawCloud(int x, int y) {
  display.fillCircle(x - 11, y + 3, 6, SSD1306_WHITE);
  display.fillCircle(x, y - 2, 9, SSD1306_WHITE);
  display.fillCircle(x + 11, y + 3, 6, SSD1306_WHITE);
  display.fillRect(x - 11, y + 3, 23, 7, SSD1306_WHITE);
}

void drawIcon(Icon icon, int x, int y) {
  if (icon == ICON_SUN) {
    display.fillCircle(x, y, 8, SSD1306_WHITE);
    for (int i = 0; i < 8; i++) {
      float a = i * PI / 4;
      display.drawLine(x + cos(a) * 11, y + sin(a) * 11, x + cos(a) * 15, y + sin(a) * 15, SSD1306_WHITE);
    }
  } else if (icon == ICON_FOG) {
    for (int i = 0; i < 4; i++) {
      display.drawFastHLine(x - 14 + (i % 2) * 4, y - 9 + i * 6, 24, SSD1306_WHITE);
    }
  } else {
    drawCloud(x, y - 4);
    if (icon == ICON_RAIN) {
      for (int i = 0; i < 3; i++) {
        display.drawLine(x - 6 + i * 7, y + 9, x - 9 + i * 7, y + 15, SSD1306_WHITE);
      }
    } else if (icon == ICON_SNOW) {
      for (int i = 0; i < 3; i++) {
        display.fillCircle(x - 7 + i * 7, y + 12 + (i % 2) * 3, 1, SSD1306_WHITE);
      }
    } else if (icon == ICON_STORM) {
      display.fillTriangle(x + 1, y + 7, x - 5, y + 14, x, y + 14, SSD1306_WHITE);
      display.fillTriangle(x - 1, y + 13, x + 4, y + 13, x - 3, y + 20, SSD1306_WHITE);
    }
  }
}

// Draws the whole screen: the city on top, the icon on the left, the big temperature on the right
// and the humidity and wind below.
void drawWeather() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(CITY_NAME);
  drawIcon(iconFor(weatherCode), 22, 30);
  // A three-character temperature such as -12 gets one size smaller so that it still fits.
  String degrees = String(lround(temperature));
  display.setTextSize(degrees.length() <= 2 ? 3 : 2);
  display.setCursor(50, 18);
  display.print(degrees);
  display.setTextSize(1);
  display.write(247);
  display.print("C");
  display.setCursor(0, 56);
  display.print(humidity);
  display.print("%");
  display.setCursor(64, 56);
  display.print(lround(windSpeed));
  display.print(" km/h");
  display.display();
}

// A waiting text until the data arrives; after a failed request it also shows the error code.
void drawWaiting() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(4, 18);
  display.print(wifiUp ? "API" : "Wi-Fi");
  if (lastError != 0) {
    display.setTextSize(1);
    display.setCursor(4, 48);
    display.print("HTTP ");
    display.print(lastError);
  }
  display.display();
}

// Asks Open-Meteo and reads the answer. GET waits until the answer arrives (usually less than half
// a second). On success it stores the four values and returns true.
bool fetchWeather() {
  String url = API_URL;
  url += "?latitude=";
  url += LATITUDE;
  url += "&longitude=";
  url += LONGITUDE;
  url += "&current=";
  url += API_FIELDS;

  WiFiClient client;
  HTTPClient http;
  http.begin(client, url);
  int code = http.GET();
  if (code != HTTP_CODE_OK) {
    http.end();
    lastError = code;
    Serial.print("Weather request failed, code: ");
    Serial.println(code);
    return false;
  }
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, http.getString());
  http.end();
  if (error) {
    lastError = code;
    Serial.println("Could not read the answer");
    return false;
  }
  JsonObject current = doc["current"];
  temperature = current["temperature_2m"];
  humidity = current["relative_humidity_2m"];
  windSpeed = current["wind_speed_10m"];
  weatherCode = current["weather_code"];
  lastError = 0;
  Serial.print("Weather: ");
  Serial.print(temperature, 1);
  Serial.print(" C, ");
  Serial.print(humidity);
  Serial.print(" %, ");
  Serial.print(windSpeed, 1);
  Serial.print(" km/h, WMO ");
  Serial.println(weatherCode);
  return true;
}

// Refreshes the weather when it is time: after a success it asks again in 10 minutes, after an
// error in 1 minute.
void updateWeather() {
  if (!wifiUp || millis() < nextFetch) {
    return;
  }
  if (fetchWeather()) {
    haveWeather = true;
    nextFetch = millis() + UPDATE_MS;
    drawWeather();
  } else {
    nextFetch = millis() + RETRY_MS;
    if (!haveWeather) {
      drawWaiting();
    }
  }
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
  if (up != wifiUp && !haveWeather) {
    wifiUp = up;
    drawWaiting();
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
  Serial.println("Weather screen");
  // Starts the I2C bus and calls the address of the OLED: an answer means the screen is connected.
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.beginTransmission(OLED_ADDRESS);
  oledFound = Wire.endTransmission() == 0;
  if (!oledFound) {
    Serial.println("Screen not found. Check the SDA and SCL wires");
  }
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  display.setTextColor(SSD1306_WHITE);
  drawWaiting();
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Put your Wi-Fi name and password in the code");
  }
  Serial.println("Connecting to Wi-Fi");
  // The board opens no network of its own, it joins yours
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

// loop only checks and does what is due; the only wait is the weather request, once every 10
// minutes.
void loop() {
  checkWifi();
  updateWeather();
}
