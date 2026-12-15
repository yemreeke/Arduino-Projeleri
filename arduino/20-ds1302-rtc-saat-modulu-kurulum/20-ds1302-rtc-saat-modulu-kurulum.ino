// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   DS1302 RTC Saat Modülü Kurulum
// ─────────────────────────────────────────
// RTC'deki saat geçersizse (yeni modül, pil bitmiş) DS1302'ye derleme
// anındaki tarih ve saati bir kez yazar, sonra tarih ve saati saniyede bir
// Serial Monitor'e yazdırır. Modül pil sayesinde saati elektrik kesilse de
// korur; sonraki açılışlarda saat yeniden kurulmaz.
//
// Pinler:
//   D6 -> RTC CLK
//   D7 -> RTC DAT
//   D8 -> RTC RST
//   RTC VCC 5V'a, GND GND'ye

#include <virtuabotixRTC.h>   // DS1302 kütüphanesi

// Pinler: CLK, DAT, RST
virtuabotixRTC myRTC(6, 7, 8);

void setup() {
  Serial.begin(9600);   // Seri haberleşme 9600 baud

  // Önce RTC'yi oku. Yıl 2024'ten küçükse ya da ay 1-12 dışındaysa saat hiç ayarlanmamış demektir;
  // derleme anını yaz. Geçerliyse dokunma, böylece kodu yeniden yüklemek ya da Arduino'yu kapatıp
  // açmak saati bozmaz.
  myRTC.updateTime();
  if (myRTC.year < 2024 || myRTC.month < 1 || myRTC.month > 12) {
    setFromCompileTime();
  }
}

// Derleme anını (__DATE__ "Oct 28 2026", __TIME__ "13:42:15") RTC'ye yazar. Yükleme birkaç saniye
// sürdüğü için saat o kadar geride başlar.
void setFromCompileTime() {
  const char *date = __DATE__;
  const char *time = __TIME__;
  const char *months = "JanFebMarAprMayJunJulAugSepOctNovDec";
  char monthName[4] = {date[0], date[1], date[2], '\0'};

  int month = (strstr(months, monthName) - months) / 3 + 1;   // "Oct" -> 10
  int day = atoi(date + 4);
  int year = atoi(date + 7);
  int hour = atoi(time);
  int minute = atoi(time + 3);
  int second = atoi(time + 6);

  // Haftanın günü (Sakamoto yöntemi), 0 = Pazar
  int offsets[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
  int y = year - (month < 3);
  int weekday = (y + y / 4 - y / 100 + y / 400 + offsets[month - 1] + day) % 7;
  if (weekday == 0) {
    weekday = 7;   // Pazartesi = 1 ... Pazar = 7
  }

  // Sıra: saniye, dakika, saat, haftanın günü, ayın günü, ay, yıl
  myRTC.setDS1302Time(second, minute, hour, weekday, day, month, year);
}

void loop() {
  // RTC modülünden güncel zamanı oku
  myRTC.updateTime();

  // Zamanı Serial Monitor'e yaz (gün/ay/yıl saat:dk:sn)
  Serial.print("Current Date/Time: ");
  Serial.print(myRTC.dayofmonth);
  Serial.print("/");
  Serial.print(myRTC.month);
  Serial.print("/");
  Serial.print(myRTC.year);
  Serial.print("  ");
  Serial.print(myRTC.hours);
  Serial.print(":");
  Serial.print(myRTC.minutes);
  Serial.print(":");
  Serial.println(myRTC.seconds);

  delay(1000);   // 1 sn bekle
}
