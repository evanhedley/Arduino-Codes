int buttonPins[4] = { 33, 34, 40, 41 };
int ledPins[4] = { 7, 8, 9, 10 };
bool buttonState[4];
bool lastButtonState[4];
bool buttonOn[4] = {};
unsigned long lastStepTime = 0;
int stepLength = 1000;
int currentStep = 0;
int totalSteps = 4;

void setup() {
  Serial.begin(9600);
  for (int i = 0; i <= 3; i++) {
    pinMode(ledPins[i], OUTPUT);
    pinMode(buttonPins[i], INPUT);
  }
}

void loop() {
  checkButtons();
  checkLeds();
  sequence();
}

void checkButtons() {
  for (int i = 0; i < 4; i++) {
    lastButtonState[i] = buttonState[i];
    buttonState[i] = digitalRead(buttonPins[i]);

    if (lastButtonState[i] == LOW and buttonState[i] == HIGH) {
      Serial.println(i);
      buttonOn[i] = !buttonOn[i];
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
    } else if (buttonOn[i] == true) {
      analogWrite(ledPins[i], 15);
    } else {
      analogWrite(ledPins[i], 0);
    }
  }
}


void sequence() {
  if (millis() > lastStepTime + stepLength) {
    lastStepTime = millis();
    nextStep();
    if (buttonOn[currentStep] == HIGH) {
      usbMIDI.sendNoteOn(36, 127, 1);
    }
  }
}

void nextStep() {
  currentStep = currentStep + 1;
  if (currentStep >= totalSteps) {
    currentStep = 0;
  }
}
