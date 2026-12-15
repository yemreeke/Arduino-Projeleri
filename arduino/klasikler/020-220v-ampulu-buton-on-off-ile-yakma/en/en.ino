int Buton=7;
int Role=8;
int RoleDurum=0; //Relay starts switched off
void setup() {
  pinMode(Role,OUTPUT); 
  pinMode(Buton,INPUT); 
}
void loop() {  
  if(digitalRead(Buton)==1){ //When the button is pressed
    RoleDurum = !RoleDurum; //Invert the relay state
    digitalWrite(Role,RoleDurum); //If it is on, turn it off
    delay(300); //Wait       //If it is off, turn it on
  }   
}
