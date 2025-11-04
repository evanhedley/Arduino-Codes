#include "audio_library_stuff.h"
int buttonPins[4] = { 33, 34, 40, 41 };
bool buttonState[4];
bool lastButtonState[4];
int waveformFrequencies[4] = { 262, 330, 392, 494 };

bool buttonOn[3][4] = {
  { LOW, LOW, LOW, LOW },
  { LOW, LOW, LOW, LOW },
  { LOW, LOW, LOW, LOW }
};

void setup() {
  AudioMemory(12);
  sgtl5000_1.enable();
  sgtl5000_1.volume(0.5);
  waveform1.begin(WAVEFORM_SINE);
  waveform1.amplitude(0.2);  //amplitude (volume) can be 0 to 1 and this is usually a good volume for headphones
  waveform1.frequency(262);
  // play middle C frequency
  for (int i = 0; i <= 4; i++) {
    pinMode(buttonPins[i], INPUT);
  }
}

void loop() {
  checkButtons_KEYBOARD_MODE();
}

void checkButtons_KEYBOARD_MODE() {
  for (int i = 0; i < 4; i++) {
    lastButtonState[i] = buttonState[i];
    buttonState[i] = digitalRead(buttonPins[i]);

    if (lastButtonState[i] == LOW and buttonState[i] == HIGH) {
      Serial.println(i);
      waveform1.frequency(waveformFrequencies[i]);
      delay(5);
    // } else if (lastButtonState[i] == HIGH and buttonState[i] == LOW) {
    //   waveform1.frequency(0);
    //   delay(5);
    }
  }
}