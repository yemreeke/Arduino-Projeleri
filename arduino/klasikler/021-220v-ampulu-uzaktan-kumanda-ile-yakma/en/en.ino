#include <IRremote.h> 
IRrecv irrecv(7); //Data pin of the IR receiver
decode_results results;
int Role=8;
#define PowerTUS 0x1CE3F00F
#define MuteTUS  0x1CE332CD
void setup() {
  irrecv.enableIRIn(); //Enable it
  pinMode(Role,OUTPUT);
}
void loop() {
  if (irrecv.decode(&results)){ 
    //If a key press was detected
    if(results.value==PowerTUS) //Relay on
      digitalWrite(Role,HIGH);
    else if(results.value==MuteTUS)//Relay off
      digitalWrite(Role,LOW); 
    irrecv.resume();// Wait for the next value.
  } 
}
