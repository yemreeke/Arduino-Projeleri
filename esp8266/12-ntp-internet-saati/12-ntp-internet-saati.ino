// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   ESP8266 NTP İnternet Saati: NodeMCU Saati İnternetten Öğrensin, Pil ve Modül Olmadan
// ─────────────────────────────────────────
// NodeMCU ev Wi-Fi ağına bağlanır, saati internetteki bir NTP sunucusundan
// öğrenir ve saniyede bir Seri Port'a yazar. Pil ya da saat modülü
// gerekmez; kart saati kendi içinde saymaya devam eder ve arada bir
// sunucudan düzeltir.
//
// Pinler:
//   Micro USB   -> bilgisayar (güç + Seri Port)

#include <ESP8266WiFi.h>
#include <time.h>

// ============ WI-FI AĞI ============
// Kendi ağının adını ve şifresini tırnakların içine yaz. ESP8266 yalnız 2.4 GHz ağlara bağlanır.
const char *const WIFI_SSID = "YOUR_WIFI_NAME";
const char *const WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const unsigned long WIFI_HINT_MS = 20000; // Bağlanamazsa ipucu süresi (ms)

// ============ SAAT ============
// Saat dilimi saniye olarak: Türkiye UTC+3'tür ve yaz saati uygulamaz. Başka bir ülke için 3'ü
// değiştir.
const long UTC_OFFSET_S = 3 * 3600;
const char *const NTP_SERVER = "pool.ntp.org";
const unsigned long PRINT_MS = 1000;      // ms
// Kart saati öğrenene kadar time küçük bir sayı verir; bu tarihten (2020) büyükse saat gelmiştir.
const time_t CLOCK_SET_AFTER = 1600000000;

bool clockSet = false;
unsigned long lastPrint = 0;
bool wifiUp = false;
bool hintDone = false;

// Saniyede bir saati yazar. Beklemez: son yazdığı andan beri geçen süreye bakar.
void showTime() {
  if (millis() - lastPrint < PRINT_MS) {
    return;
  }
  lastPrint = millis();
  time_t now = time(nullptr);
  if (now < CLOCK_SET_AFTER) {
    return;
  }
  struct tm *t = localtime(&now);
  char text[12];
  if (!clockSet) {
    clockSet = true;
    strftime(text, sizeof(text), "%d.%m.%Y", t);
    Serial.println("Saat alindi");
    Serial.print("Tarih: ");
    Serial.println(text);
  }
  strftime(text, sizeof(text), "%H:%M:%S", t);
  Serial.print("Saat: ");
  Serial.println(text);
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
  Serial.println("NTP internet saati");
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

// loop hiç beklemez: uzun bir delay sayfayı dondurur ve Wi-Fi'yi koparabilir.
void loop() {
  checkWifi();
  showTime();
}
