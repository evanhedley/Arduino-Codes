bool buttonState = LOW;
bool lastButtonState = LOW;
bool buttonState2 = LOW;
bool lastButtonState2 = LOW;
bool buttonState3 = LOW;
bool lastButtonState3 = LOW;
int buttonPin = 33;
int buttonPin2 = 34;
int buttonPin3 = 36;
int switchPin = 35;
int octVal = 0;

void setup() {
  pinMode(buttonPin, INPUT);
  pinMode(switchPin, INPUT);
}

void loop() {
  if (digitalRead(switchPin) == HIGH) {
    octVal = 12;
  }
   if (digitalRead(switchPin) == LOW) {
    octVal = 0;
  }
  if (lastButtonState = buttonState)
    ;
  buttonState = digitalRead(buttonPin);
  if (lastButtonState == LOW and buttonState == HIGH) {
    usbMIDI.sendNoteOn(60 + octVal, 127, 1);
  } else if (lastButtonState == HIGH and buttonState == LOW) {
    usbMIDI.sendNoteOff(60 + octVal, 0, 1);
  }
  lastButtonState2 = buttonState2;
  buttonState2 = digitalRead(buttonPin2);
  if (lastButtonState2 == LOW and buttonState2 == HIGH) {
    usbMIDI.sendNoteOn(67 + octVal, 127, 1);
  } else if (lastButtonState2 == HIGH and buttonState2 == LOW) {
    usbMIDI.sendNoteOff(67 + octVal, 0, 1);
  }
  lastButtonState3 = buttonState3;
  buttonState3 = digitalRead(buttonPin3);
  if (lastButtonState3 == LOW and buttonState3 == HIGH) {
    usbMIDI.sendNoteOn(69 + octVal, 127, 1);
  } else if (lastButtonState3 == HIGH and buttonState3 == LOW) {
    usbMIDI.sendNoteOff(69 + octVal, 0, 1);
  }
}