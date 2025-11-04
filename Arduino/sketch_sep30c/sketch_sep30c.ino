int ledPin = 37;
int brightnessPotPin = A13;
int brightnessPotValue = 0;
int ledBrightness = 0;
bool buttonState = LOW;
bool lastButtonState = LOW;
int buttonPin = 27;
bool buttonOn = false;
int buttonPin2 = 37

void setup() {
  pinMode(buttonPin, INPUT);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  brightnessPotValue = analogRead(brightnessPotPin);
  ledBrightness = map(brightnessPotValue, 0, 1023, 0, 255);
  analogWrite(ledPin, ledBrightness);
  checkButton();
  checkLed();
}

void checkButton() {
  lastButtonState = buttonState;
  buttonState = digitalRead(buttonPin);

  if (lastButtonState == LOW and buttonState == HIGH) {
    buttonOn = !buttonOn;
    delay(5);
  } else if (lastButtonState == HIGH and buttonState == LOW) {
    delay(5);
  }
}

void checkLed() {
  if (buttonOn == true) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
}