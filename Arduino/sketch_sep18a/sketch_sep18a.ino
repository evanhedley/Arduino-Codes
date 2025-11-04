int ledPinArray[4] = { 29, 30, 31, 32 };
int buttonArray[4] = { 33, 34, 36, 37 };
int cButtonPin = 33;
int eButtonPin = 34;
int gButtonPin = 36;
int bButtonPin = 37;
int arpeggioSwitchPin = 35;
int potVal = 0;
int octSwitchPin = 38;
int octVal = 0;
int randomSwitchPin = 25;
int mappedPotVal = 0;
int pot2Val = 0;
int intervals[4] = { 0, 4, 7, 11 };


void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 4; i++) {
    pinMode(ledPinArray[i], OUTPUT);
  }
  for (int i = 0; i < 4; i++) {
    pinMode(buttonArray[i], INPUT);
  }
  pinMode(arpeggioSwitchPin, INPUT);
  pinMode(octSwitchPin, INPUT);
  pinMode(randomSwitchPin, INPUT);
}

void loop() {
  pot2Val = analogRead(A12);
  mappedPotVal = map(potVal, 0, 1023, 0, 127);
  Serial.println(mappedPotVal);
  usbMIDI.sendControlChange(1, mappedPotVal, 1);

  checkSwitch();
  octSwitch();
  randomSpeed();
}

void randomSpeed() {
  if (digitalRead(randomSwitchPin) == HIGH) {
    potVal = random(0, 1023);
  } else {
    potVal = analogRead(A13);
  }
}
void octSwitch() {
  if (digitalRead(octSwitchPin) == HIGH) {
    octVal = 0;
  } else {
    octVal = 12;
  }
}

void checkSwitch() {
  if (digitalRead(arpeggioSwitchPin) == HIGH) {
    arpeggiatorMode();
  } else {
    keyboardMode();
  }
}

void keyboardMode() {
  checkKeyboardButton(cButtonPin, ledPinArray[4], 60);
  checkKeyboardButton(eButtonPin, ledPinArray[4], 64);
  checkKeyboardButton(gButtonPin, ledPinArray[4], 67);
  checkKeyboardButton(bButtonPin, ledPinArray[4], 71);
}

void checkKeyboardButton(int buttonPin, int ledPin, int note) {
  if (digitalRead(buttonPin) == HIGH) {
    digitalWrite(ledPin, HIGH);
    usbMIDI.sendNoteOn(note + octVal, 127, 1);
    delay(500);
    digitalWrite(ledPin, LOW);
    usbMIDI.sendNoteOff(note + octVal, 0, 1);
    delay(500);
  }
}

void arpeggiatorMode() {
  if (digitalRead(cButtonPin) == HIGH) {
    arpeggio(60, ledPinArray[4]);
  }
  if (digitalRead(eButtonPin) == HIGH) {
    arpeggio(64, ledPinArray[4]);
  }
  if (digitalRead(gButtonPin) == HIGH) {
    arpeggio(67, ledPinArray[4]);
  }
  if (digitalRead(bButtonPin) == HIGH) {
    arpeggio(71, ledPinArray[4]);
  }
}

void arpeggio(int note, int ledPin) {
  for (int i = 0; i < 4; i++) {
    digitalWrite(ledPin, HIGH);
    usbMIDI.sendNoteOn(note + intervals[i] + octVal, 127, 1);
    delay(potVal);
    digitalWrite(ledPin, LOW);
    usbMIDI.sendNoteOff(note + intervals[i] + octVal, 0, 1);
    delay(potVal);
  }

  // digitalWrite(ledPin2, HIGH);
  // usbMIDI.sendNoteOn(note + 4 + octVal, 127, 1);
  // delay(potVal);
  // digitalWrite(ledPin2, LOW);
  // usbMIDI.sendNoteOff(note + 4 + octVal, 0, 1);
  // delay(potVal);

  // digitalWrite(ledPin3, HIGH);
  // usbMIDI.sendNoteOn(note + 7 + octVal, 127, 1);
  // delay(potVal);
  // digitalWrite(ledPin3, LOW);
  // usbMIDI.sendNoteOff(note + 7 + octVal, 0, 1);
  // delay(potVal);

  // digitalWrite(ledPin4, HIGH);
  // usbMIDI.sendNoteOn(note + 11 + octVal, 127, 1);
  // delay(potVal);
  // digitalWrite(ledPin4, LOW);
  // usbMIDI.sendNoteOff(note + 11 + octVal, 0, 1);
  // delay(potVal);
}