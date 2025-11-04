
int buttonPins[4] = { 33, 34, 40, 41 };
int ledPins[4] = { 5, 6, 9, 10 };
bool buttonState[4];
bool lastButtonState[4];
int channelButtonState = 0;
int lastChannelButtonState = 0;
bool buttonOn[3][4] = {
  { LOW, LOW, LOW, LOW },
  { LOW, LOW, LOW, LOW },
  { LOW, LOW, LOW, LOW }
};
int channelLedPins[3] = { 39, 38, 36 };
int midiNotes[3] = { 36, 38, 42 };
unsigned long lastStepTime = 0;
int currentStep = 0;
int totalSteps = 4;
int channelButtonPin = 37;
int channelDisplayed = 0;
int tempoPot = A13;
int tempoPotVal = 0;
int modeSwitchPin = 24;
int instrumentDisplayed = 2;

void setup() {
  Serial.begin(9600);
  Serial.println(channelDisplayed);
  for (int i = 0; i <= 4; i++) {
    pinMode(ledPins[i], OUTPUT);
    pinMode(buttonPins[i], INPUT);
    pinMode(channelButtonPin, INPUT);
  }
  for (int i = 0; i <= 3; i++) {
    pinMode(channelLedPins[i], OUTPUT);
  }
  pinMode(modeSwitchPin, INPUT);
}

void loop() {
  sequence();
  if (digitalRead(modeSwitchPin) == HIGH) {
    sequencerMode();
  } else {
    keyboardMode();
  }
}

void sequencerMode() {
  checkButtons_SEQ_MODE();
  checkLeds_SEQ_MODE();
  checkChannelButton_SEQ_MODE();
  checkChannelLeds_SEQ_MODE();
}

void keyboardMode() {
  checkButtons_KEYBOARD_MODE();
  checkLeds_KEYBOARD_MODE();
  checkChannelButton_KEYBOARD_MODE();
  checkChannelLeds_KEYBOARD_MODE();
}

void sequence() {
  int stepLength = analogRead(A13);
  int mappedStepLength = map(stepLength, 0, 1023, 1, 500);
  if (millis() > lastStepTime + stepLength) {
    lastStepTime = millis();
    nextStep();
    for (int i = 0; i < 3; i++) {
      if (buttonOn[i][currentStep] == HIGH) {
        usbMIDI.sendNoteOn(midiNotes[i], 127, 1);
      }
    }
  }
}

void nextStep() {
  currentStep = currentStep + 1;
  if (currentStep >= totalSteps) {
    currentStep = 0;
  }
}
void nextChannel() {
  channelDisplayed = channelDisplayed + 1;
  if (channelDisplayed > 2) {
    channelDisplayed = 0;
  }
}
