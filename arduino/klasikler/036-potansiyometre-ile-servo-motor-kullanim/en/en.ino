#include <Servo.h>
int servoPin = 2;
int deger;
Servo Servo1;
void setup() {
  Servo1.attach(servoPin);
}
void loop() {
  deger = analogRead(A0);//Read the value
  deger = map(deger,0,1023,0,180);
  //Map the 0-1023 value
  //to 0-180
  Servo1.write(deger);
  delay(100);
}
