int notePot1 = analogRead(A13);
int notePot2 = analogRead(A17);
int notePot3 = analogRead(A11);
int notePot4 = analogRead(A10);
int tempoPot = analogRead(A12);
int mappedNotePot = 0;
int potVal = 0;
int mappedPotVal = 0;
int ledPin1 = 29;
int ledPin2 = 30;
int ledPin3 = 31;
int ledPin4 = 32;
int onSwitch = 35;
int octSwitch = 36;
int arpSwitch = 37;
int chordSwitch = 38;
int octVal = 0;
int potArray[5] = { A13, A17, A11, A10, A12 };
int ledArray[4] = { 29, 30, 31, 32 };
int switchArray[4] = { 35, 36, 37, 38 };

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(ledArray[i], OUTPUT);
  }
  for (int i = 0; i < 5; i++) {
    pinMode(potArray[i], INPUT);
  }
  for (int i = 0; i < 4; i++) {
    pinMode(switchArray[i], INPUT);
  }
}

void sequence() {
  if (digitalRead(onSwitch) == HIGH) {

    for (int i = 0; i < 4; i++) {

      notePot1 = analogRead(potArray[i]);
      mappedNotePot = map(notePot1, 0, 1023, 60, 72);
      if (digitalRead(arpSwitch) == HIGH) {
        playNote(mappedNotePot + octVal, ledArray[i]);
        playNote(mappedNotePot + octVal + 4, ledArray[i]);
        playNote(mappedNotePot + octVal + 7, ledArray[i]);
        playNote(mappedNotePot + octVal + 11, ledArray[i]);
      } else if (digitalRead(chordSwitch) == HIGH) {
        usbMIDI.sendNoteOn(mappedNotePot + octVal, 127, 1);
        usbMIDI.sendNoteOn(mappedNotePot + 4 + octVal, 127, 1);
        usbMIDI.sendNoteOn(mappedNotePot + 7 + octVal, 127, 1);
        delay(analogRead(A12));
        usbMIDI.sendNoteOff(mappedNotePot + octVal, 0, 1);
        usbMIDI.sendNoteOff(mappedNotePot + 4 + octVal, 0, 1);
        usbMIDI.sendNoteOff(mappedNotePot + 7 + octVal, 0, 1);

      } else {
        playNote(mappedNotePot, ledArray[i]);
      }
    }
  }
}


void playNote(int note, int ledPin) {
  digitalWrite(ledPin, HIGH);
  usbMIDI.sendNoteOn(note + octVal, 127, 1);
  delay(analogRead(A12));
  digitalWrite(ledPin, LOW);
  usbMIDI.sendNoteOff(note + octVal, 0, 1);
  delay(analogRead(A12));
}

void octave() {
  if (digitalRead(octSwitch) == HIGH) {
    octVal = 12;

  } else {
    octVal = 0;
  }
}

void loop() {
  sequence();
  octave();
}
