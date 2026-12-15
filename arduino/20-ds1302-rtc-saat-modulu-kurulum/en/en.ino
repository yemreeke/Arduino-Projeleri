// ─────────────────────────────────────────
//   BlueGrays · bluegrays.com
//   DS1302 RTC Clock Module Setup
// ─────────────────────────────────────────
// If the RTC's time is invalid (new module, flat battery) it writes the
// compile date and time to the DS1302 once, then prints the date and time
// to the Serial Monitor every second. The module's battery keeps the time
// with the power off; later starts do not set it again.
//
// Pins:
//   D6 -> RTC CLK
//   D7 -> RTC DAT
//   D8 -> RTC RST
//   RTC VCC to 5V, GND to GND

#include <virtuabotixRTC.h>   // DS1302 library

// Pins: CLK, DAT, RST
virtuabotixRTC myRTC(6, 7, 8);

void setup() {
  Serial.begin(9600);   // Serial at 9600 baud

  // Read the RTC first. A year below 2024 or a month outside 1-12 means the time was never set;
  // write the compile time. If it is valid leave it, so uploading again or power cycling the
  // Arduino keeps the time.
  myRTC.updateTime();
  if (myRTC.year < 2024 || myRTC.month < 1 || myRTC.month > 12) {
    setFromCompileTime();
  }
}

// Writes the compile time (__DATE__ "Oct 28 2026", __TIME__ "13:42:15") to the RTC. Uploading takes
// a few seconds, so the clock starts that far behind.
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

  // Day of the week (Sakamoto's method), 0 = Sunday
  int offsets[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
  int y = year - (month < 3);
  int weekday = (y + y / 4 - y / 100 + y / 400 + offsets[month - 1] + day) % 7;
  if (weekday == 0) {
    weekday = 7;   // Monday = 1 ... Sunday = 7
  }

  // Order: s, min, h, weekday, day, month, year
  myRTC.setDS1302Time(second, minute, hour, weekday, day, month, year);
}

void loop() {
  // Read the current time from the RTC module
  myRTC.updateTime();

  // Print the time (day/month/year h:m:s)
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

  delay(1000);   // Wait 1 s
}
