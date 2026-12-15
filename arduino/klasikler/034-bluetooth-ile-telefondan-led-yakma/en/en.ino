int led1=7;
int led2=6;
byte veri;
void setup() {
    Serial.begin(9600);
    pinMode(led1,OUTPUT);
    pinMode(led2,OUTPUT);
}
void loop() {
    if(Serial.available()){ //If serial data is available
        veri = Serial.read();         //Read the data
        if(veri=='W')                 //Check
            digitalWrite(led1,HIGH);  //the
        else if(veri=='w')            //incoming
            digitalWrite(led1,LOW);   //data and
        else if(veri=='U')            //turn on
            digitalWrite(led2,HIGH);  //the matching
        else if(veri=='u')            //LED
            digitalWrite(led2,LOW);   //Turn off
    }
}
