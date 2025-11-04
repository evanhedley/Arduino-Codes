void checkButtons_SEQ_MODE() {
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

void checkLeds_SEQ_MODE() {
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
void checkChannelButton_SEQ_MODE() {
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

void checkChannelLeds_SEQ_MODE() {
  for (int i = 0; i < 3; i++) {
    if (channelDisplayed == i) {
      digitalWrite(channelLedPins[i], HIGH);
    } else {
      digitalWrite(channelLedPins[i], LOW);
    }
  }
}