#include <LiquidCrystal.h>
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
#define DiziUzunluk 13
char dizi[DiziUzunluk]={'@','b','l','u','e','g','r','a','y','s','.','p','y'};
void setup() {
  lcd.begin(16, 2); //Our LCD is 16x2
  lcd.setCursor(0,0); //Row 0, column 0
  lcd.print(" Please wait ");
  delay(3000); //Wait 3 s
  lcd.clear(); //Clear the screen
}
void loop() {
  //First parameter of setCursor is the column =>4
  //Second parameter is the row  => 0
  lcd.setCursor(4,0);// 4 centers the text
  //So we leave 4 blanks
  lcd.print("Hello");//Print Hello
  delay(1000);// wait 1 s
  
  lcd.setCursor(0,1); //Write on the second row
  for(int i=0;i<DiziUzunluk;i++){
    lcd.write(dizi[i]);//Print the array one by one
    delay(300); //with a short wait after each.
  }
  delay(2000);// Wait 2 s when printing is done
  lcd.clear(); //Clear the screen
  delay(2000); //Wait 2 s
}
