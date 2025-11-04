int ledPinArray[4] = { 32, 31, 30, 29 };
int buttonPin = 33;
int buttonPin2 = 34;
int potValue = 0;
int switchPin = 35;
int buttonPin3 = 36;

void blinkLed(int ledPin) {
  digitalWrite(ledPin, HIGH);
  delay(potValue);
  digitalWrite(ledPin, LOW);
  delay(potValue);
}

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 4; i++) {
    pinMode(ledPinArray[i], OUTPUT);
  }
  pinMode(buttonPin, INPUT);
  pinMode(buttonPin2, INPUT);
  pinMode(switchPin, INPUT);
  pinMode(buttonPin3, INPUT);
}

void loop() {

  potValue = analogRead(A13);
  Serial.println(potValue);
  delay(100);

  if (digitalRead(buttonPin) == HIGH) {
    turnOnAllLeds();
    delay(potValue);
    turnOffAllLeds();
    delay(potValue);
  }

  if (digitalRead(buttonPin2) == HIGH) {
    if (digitalRead(switchPin) == LOW) {
      turnOnSequence();
    } else {
      turnOnReverseSequence();
    }
  }
}

void turnOnAllLeds() {
  for (int i = 0; i < 4; i++) {
    digitalWrite(ledPinArray[i], HIGH);
  }
}
void turnOffAllLeds() {
  for (int i = 0; i < 4; i++) {
    digitalWrite(ledPinArray[i], LOW);
  }
}
void turnOnSequence() {
  for (int i = 0; i < 4; i++) {
    digitalWrite(ledPinArray[i], HIGH);
    delay(potValue);
    digitalWrite(ledPinArray[i], LOW);
    delay(potValue);
  }
}
void turnOnReverseSequence() {
  for (int i = 3; i >= 0; i--) {
    digitalWrite(ledPinArray[i], HIGH);
    delay(potValue);
    digitalWrite(ledPinArray[i], LOW);
    delay(potValue);
  }
}
