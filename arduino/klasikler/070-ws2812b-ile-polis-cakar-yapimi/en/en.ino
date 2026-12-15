#include <FastLED.h> // Library
#define NUM_LEDS 10 // Number of LEDs
#define DATA_PIN 7 // pin the LED strip is connected to
CRGB leds[NUM_LEDS]; // our LED array
int Fast_Delay = 125; // wait time
void setup() {
  FastLED.addLeds<WS2812B, DATA_PIN, GRB>(leds, NUM_LEDS); //Add the LEDs to FastLED
  FastLED.setBrightness(255); // maximum brightness, range 0 - 255
}

void loop() {
  for (int i = 0; i < 3; i++) { // 3 times
    LedOn(0,5,255,0,0); // light LEDs 0-5 red
    delay(Fast_Delay); // wait
    LedOn(0,5,0,0,0); // turn LEDs 0-5 off
    delay(Fast_Delay); //wait
  }
  for (int i = 0; i < 3; i++) { // 3 times
    LedOn(5,10,0,0,255); // light LEDs 5-10 blue
    delay(Fast_Delay); // wait
    LedOn(5,10,0,0,0); // turn LEDs 5-10 off
    delay(Fast_Delay); // wait.
  }
}
// A function keeps the code short.
// this function takes 5 parameters.
// the first 2 are the start and end LED numbers
// the other 3 are the RGB values that set the color of the LEDs.
// Functions keep your code short, tidy and easy to read.
void LedOn(int first,int last, int R, int G, int B){
  for(int i=first;i<last;i++){
     leds[i].setRGB(R,G,B);
  }
  FastLED.show();
}
