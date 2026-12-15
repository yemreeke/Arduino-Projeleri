#include <Servo.h>
int servoPin = 2;
Servo Servo1;
void setup() {
  Servo1.attach(servoPin);
}
void loop() {
  Servo1.write(0);     //Set to 0 degrees
  delay(2000);  //Wait
  Servo1.write(90);   //Set to 90 degrees
  delay(2000);  //Wait
  Servo1.write(180); //Set to 180 degrees
  delay(2000);  //Wait
}
