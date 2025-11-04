int potVal = 0;
int mappedPotVal = 0;
int constrainedPotVal = 0;
int currentPotVal = 0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  potVal = analogRead(A13);
  mappedPotVal = map(potVal, 0, 1023, 10, 20);
  constrainedPotVal = constrain(mappedPotVal, 10, 20);
  if (currentPotVal != constrainedPotVal) {
    Serial.println(constrainedPotVal);
    currentPotVal = constrainedPotVal;
  }
}
