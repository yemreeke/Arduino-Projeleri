#include <LiquidCrystal.h>
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
int trigPin=7;
int echoPin=6;
int mesafe;
void setup() {
  lcd.begin(16, 2); //Our LCD is 16x2
  pinMode(trigPin,OUTPUT);
  pinMode(echoPin,INPUT);
}
void loop() {
  mesafe = MesafeOlc(100); //100 cm maximum
  lcd.clear(); //Clear the screen
  lcd.setCursor(0,0);// Row 0, column 0
  lcd.print("Dist:");//Print the distance
  lcd.print(mesafe); 
  lcd.print("cm"); 
  delay(200);  //Wait a little so the
} //display stays readable

int MesafeOlc(int maksimum){
  digitalWrite(trigPin,HIGH); //Power on
  delayMicroseconds(10); //Wait 10
  digitalWrite(trigPin,LOW); //Power off
  unsigned long sure = pulseIn(echoPin, HIGH);
  int mesafeOlc = sure*0.034/2;
  if(mesafeOlc>maksimum)
    mesafeOlc= maksimum;
  return mesafeOlc;
}
