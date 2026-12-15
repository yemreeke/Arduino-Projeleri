// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 OLED NTP Dijital Saat: Saat, Tarih ve Gün Adı 0,96 İnç Ekranda
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır, saati internetteki bir NTP sunucusundan
// öğrenir ve 0,96 inç OLED ekranda saati, tarihi ve gün adını gösterir.
// Ekran her saniye yenilenir; pil ya da saat modülü gerekmez.
//
// Pinler:
//   D1 (GPIO5)  -> OLED SCL
//   D2 (GPIO4)  -> OLED SDA
//   3V3         -> OLED VCC
//   GND         -> OLED GND

#include <ESP8266WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <time.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ PİNLER ============
// OLED, I2C hattıyla iki kablodan konuşur: SDA veriyi, SCL saat sinyalini taşır. D1 ve D2
// ESP8266'nın varsayılan I2C pinleridir.
const uint8_t PIN_SDA = D2;               // GPIO4
const uint8_t PIN_SCL = D1;               // GPIO5

// ============ OLED ============
// 0,96 inç OLED'lerin çoğu 0x3C adresindedir; ekran boş kalırsa 0x3D dene.
const uint8_t OLED_ADDRESS = 0x3C;
const int SCREEN_WIDTH = 128;             // piksel
const int SCREEN_HEIGHT = 64;             // piksel

// ============ SAAT ============
// Saat dilimi saniye olarak: Türkiye UTC+3'tür ve yaz saati uygulamaz. Başka bir ülke için 3'ü
// değiştir.
const long UTC_OFFSET_S = 3 * 3600;
const char *const NTP_SERVER = "pool.ntp.org";
// Kart saati öğrenene kadar time küçük bir sayı verir; bu tarihten (2020) büyükse saat gelmiştir.
const time_t CLOCK_SET_AFTER = 1600000000;
// Gün adları Pazar ile başlar. OLED'in yazı tipinde yalnız düz Latin harfleri var; kendi dilinde
// yazacaksan aksansız harf kullan.
const char *const DAY_NAMES[7] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
bool oledFound = false;
bool clockSet = false;
time_t shownTime = -1;            // İlk turda hemen çiz
bool wifiUp = false;
bool hintDone = false;

// Saat gelene kadar ekranda neyin beklendiği yazar: önce Wi-Fi, sonra NTP. Noktalar her saniye bir
// artar; kartın çalıştığını gösterir.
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

// Ekranı baştan çizer: üstte gün adı ve tarih, ortada büyük saat ve dakika, yanında saniye, altta
// dakikayı dolduran saniye çubuğu.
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

// Her turda saate bakar ama ekranı yalnız saniye değişince çizer. Beklemez; delay yok.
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
    Serial.println("Saat alindi");
  }
  drawClock(now);
}

// Bağlantıyı izler: kurulunca ve kopunca haber verir. ESP8266 kopan ağa kendiliğinden yeniden
// bağlanır.
void checkWifi() {
  bool up = WiFi.status() == WL_CONNECTED;
  if (up && !wifiUp) {
    hintDone = true;
    Serial.println("Wi-Fi baglandi");
  } else if (!up && wifiUp) {
    Serial.println("Wi-Fi koptu. Yeniden baglaniyor");
  }
  wifiUp = up;

  if (!up && !hintDone && millis() > WIFI_HINT_MS) {
    hintDone = true;
    Serial.println("Wi-Fi'ye baglanamadi");
    Serial.println("Ag adini ve sifreyi kontrol et");
    Serial.println("ESP8266 yalniz 2.4 GHz aglari gorur");
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("NTP dijital saat");
  // I2C hattını başlatır ve OLED'in adresine seslenir: cevap gelirse ekran bağlıdır.
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.beginTransmission(OLED_ADDRESS);
  oledFound = Wire.endTransmission() == 0;
  if (!oledFound) {
    Serial.println("Ekran bulunamadi. SDA ve SCL kablolarini kontrol et");
  }
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  display.setTextColor(SSD1306_WHITE);
  if (strncmp(WIFI_SSID, "YOUR_", 5) == 0) {
    Serial.println("Koda Wi-Fi adini ve sifresini yaz");
  }
  Serial.println("Wi-Fi'ye baglaniyor");
  // Kart kendi ağını kurmaz, ev ağına bağlanır
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  // Saat dilimini ve sunucuyu bildirir. Kart Wi-Fi'ye bağlanınca saati kendisi ister ve arada bir
  // yeniler.
  configTime(UTC_OFFSET_S, 0, NTP_SERVER);
}

// loop hiç beklemez: uzun bir delay saati dondurur ve Wi-Fi'yi koparabilir.
void loop() {
  checkWifi();
  updateScreen();
}
