#include <LiquidCrystal_I2C.h>
#include <Wire.h> 
LiquidCrystal_I2C lcd(0x27, 16, 2);
int trigPin = 10;
int echoPin = 9;
int butonKalibrasyon=7;
int butonOlcum=6;
int kalibrasyonYapildimi=0;
int olcumYapildimi=0;
int toplamMesafe;
int mesafe;
void setup() {
  lcd.init();
  lcd.backlight();
  pinMode(trigPin,OUTPUT);
  pinMode(echoPin,INPUT);
  pinMode(butonKalibrasyon,INPUT);
  pinMode(butonOlcum,INPUT);
}
void loop() { 
  while(kalibrasyonYapildimi==0){ //If not calibrated yet
    lcd.setCursor(0,0);             //Enter
    lcd.print(" TO CALIBRATE   ");
    lcd.setCursor(0,1);
    lcd.print("PRESS BUTTON-1  ");
    if(digitalRead(butonKalibrasyon)==HIGH){
      toplamMesafe=MesafeOlc();    
      kalibrasyonYapildimi=1;  //Calibration done
      lcd.setCursor(0,0);      //Leave the loop
      lcd.print("   CALIBRATION  ");
      lcd.setCursor(0,1);
      lcd.print("      DONE      ");
      delay(3000);
    }
  }
  while(olcumYapildimi==0){ //Enter if not measured yet
    lcd.setCursor(0,0);
    lcd.print("   TO MEASURE   ");
    lcd.setCursor(0,1);
    lcd.print("PRESS BUTTON-2  ");
    if(digitalRead(butonOlcum)==HIGH){
      mesafe = MesafeOlc();
      olcumYapildimi=1; //Measurement done
      lcd.setCursor(0,0);   //Leave the loop
      lcd.print("   MEASUREMENT  ");
      lcd.setCursor(0,1);
      lcd.print("      DONE      ");
      delay(3000);
    }
  }
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("HEIGHT: ");  //Print the height
  lcd.print(toplamMesafe-mesafe); //on the screen
  lcd.print("cm");
  olcumYapildimi=0; //Wait 5 s before
  delay(5000);  //the next measurement
}
int MesafeOlc(){
  digitalWrite(trigPin,HIGH); //Power on
  delayMicroseconds(10); //Wait 10
  digitalWrite(trigPin,LOW); //Power off
  unsigned long sure = pulseIn(echoPin, HIGH);
  return (int)sure*0.034/2;
}
