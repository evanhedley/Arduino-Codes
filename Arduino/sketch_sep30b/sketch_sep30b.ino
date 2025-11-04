
int buttonPins[4] = { 33, 34, 40, 41 };
int ledPins[4] = { 7, 8, 9, 10 };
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
}

void loop() {
  checkButtons();
  checkLeds();
  sequence();
  checkChannelButton();
  checkChannelLeds();
}

void checkButtons() {
  for (int i = 0; i < 4; i++) {
    lastButtonState[i] = buttonState[i];
    buttonState[i] = digitalRead(buttonPins[i]);

    if (lastButtonState[i] == LOW and buttonState[i] == HIGH) {
      Serial.println(i);
      buttonOn[channelDisplayed][i] = !buttonOn[channelDisplayed][i];
      delay(5);
    } else if (lastButtonState[i] == HIGH and buttonState[i] == LOW) {
      delay(5);
    }
  }
}

void checkLeds() {
  for (int i = 0; i < 4; i++) {
    if (i == currentStep) {
      analogWrite(ledPins[i], 150);
    } else if (buttonOn[channelDisplayed][i] == true) {
      analogWrite(ledPins[i], 15);
    } else {
      analogWrite(ledPins[i], 0);
    }
  }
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

void checkChannelButton() {
  lastChannelButtonState = channelButtonState;
  channelButtonState = digitalRead(channelButtonPin);

  if (lastChannelButtonState == LOW and channelButtonState == HIGH) {
    nextChannel();
    Serial.println(channelDisplayed);
    delay(5);
  } else if (lastChannelButtonState == HIGH and channelButtonState == LOW) {
    delay(5);
  }
}

void checkChannelLeds() {
  for (int i = 0; i < 3; i++) {
    if (channelDisplayed == i) {
      digitalWrite(channelLedPins[i], HIGH);
    } else {
      digitalWrite(channelLedPins[i], LOW);
    }
  }
}
