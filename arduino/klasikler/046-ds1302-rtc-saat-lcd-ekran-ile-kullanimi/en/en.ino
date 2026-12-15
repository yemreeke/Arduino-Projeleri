#include <virtuabotixRTC.h>
#include <LiquidCrystal_I2C.h>
virtuabotixRTC Saat(6, 7, 8); //CLK -> 6, Data -> 7, RST -> 8
LiquidCrystal_I2C lcd(0x27, 16, 2);
String gunler[] = {"MONDAY","TUESDAY","WEDNESDAY", "THURSDAY", "FRIDAY", "SATURDAY", "SUNDAY"};
void setup() {
  lcd.init();
  lcd.backlight();
}
void loop() {
  Saat.updateTime(); //Get the current time from the RTC.
  lcd.clear(); // Read every value and print it to the serial monitor.
  lcd.setCursor(0, 0);
  lcd.print(Saat.hours);
  lcd.print(":");
  lcd.print(Saat.minutes);
  lcd.print(" ");
  lcd.print(Saat.dayofmonth);
  lcd.print("/");
  lcd.print(Saat.month);
  lcd.print("/");
  lcd.print(Saat.year);
  lcd.setCursor(0, 1);
  lcd.print(gunler[Saat.dayofweek - 1]);
  delay(1000); // Wait 1 second.
}
