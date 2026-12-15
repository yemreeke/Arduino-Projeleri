int reedRolePin = 2;
int deger;
int led1 = 5; //Red
int led2 = 7; //Green
void setup() {
  pinMode(led1,OUTPUT);
  pinMode(led2,OUTPUT);
  pinMode(reedRolePin,INPUT);
}
void loop() {
  deger = digitalRead(reedRolePin);
  if(!deger){ // (value==0)
    digitalWrite(led1,0);
    digitalWrite(led2,1);
  }
  else{ //If the door opens
    digitalWrite(led1,1);
    digitalWrite(led2,0);
  }
  delay(100);
}
