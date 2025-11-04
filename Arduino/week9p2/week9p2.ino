#include "BetterButton.h"

int button1Pin = 33;
int button2Pin = 34;
int button3Pin = 40;
int button4Pin = 41;
int midiKeyboardNotes[4] = { 60, 64, 67, 71 };

BetterButton button1(button1Pin, 0);
BetterButton button2(button2Pin, 1);
BetterButton button3(button3Pin, 2);
BetterButton button4(button4Pin, 3);


BetterButton* buttonArray[4] = { &button1, &button2, &button3, &button4 };

void setup() {
  Serial.begin(9600);

  for (int i = 0; i < 4; i++) {
    buttonArray[i]->pressHandler(onPress);
    buttonArray[i]->releaseHandler(onRelease);
  }
}

void loop() {
  for (int i = 0; i < 4; i++) {
    buttonArray[i]->process();
  }
}

void onPress(int val) {
  Serial.print(val);
  Serial.println(" on");
  usbMIDI.sendNoteOn(midiKeyboardNotes[val], 127, 1);
}

void onRelease(int val) {
  Serial.print(val);
  Serial.println(" off");
  usbMIDI.sendNoteOff(midiKeyboardNotes[val], 0, 1);
}
