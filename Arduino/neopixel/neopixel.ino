#include <Adafruit_NeoPixel.h>

// replace the 32 below with whatever pin your Neopixel is connected to,
// and 2 with however many total neopixels you have
Adafruit_NeoPixel neopixel = Adafruit_NeoPixel(2, 32, NEO_RGB);

int tempo = 500;
int onSwitch = 24;

void setup() {
  pinMode(onSwitch, INPUT);
  neopixel.begin();
  neopixel.clear();
  neopixel.show();
}

void loop() {
  // the Neopixel setPixel function works like...
  // setPixelColor(int address, int red, int green, int blue);
  // the address is 0 by default until we start adding more neopixels, just set it to 0 and don't worry about it
  // red, green, and blue can be numbers from 0 to 255, with zero being off, and 255 being all the way up
  if (digitalRead(onSwitch) == HIGH) {
    neopixel.setPixelColor(0, 0, 0, 0);
    neopixel.setPixelColor(1, 0, 0, 0);
  } else {
    neopixel.setPixelColor(0, 255, 0, 0);  // turn the first neopixel red
    neopixel.setPixelColor(1, 0, 255, 0);  // turn the second neopixel green
    neopixel.show();                       // actually send the color values to the neopixels
    delay(tempo);                          // pause

    neopixel.setPixelColor(0, 100, 100, 100);  // turn the first neopixel white - by setting same amount of red, green, and blue
    neopixel.setPixelColor(1, 127, 0, 127);    // turn the second neopixel pink - by mixing some red and some blue
    neopixel.show();                           // actually send the color values to the neopixels
    delay(tempo);                              // pause

    neopixel.setPixelColor(0, 0, 0, 0);  // turn the first neopixel off
    neopixel.setPixelColor(1, 0, 0, 0);  // turn the second neopixel off
    neopixel.show();                     // actually send the color values to the neopixels
    delay(tempo);
  }
}