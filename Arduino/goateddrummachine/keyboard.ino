int midiKeyboardNotes[4] = { 60, 64, 67, 71 };

void checkButtons_KEYBOARD_MODE() {
  for (int i = 0; i < 4; i++) {
    lastButtonState[i] = buttonState[i];
    buttonState[i] = digitalRead(buttonPins[i]);

    if (lastButtonState[i] == LOW and buttonState[i] == HIGH) {
      Serial.println(i);
      usbMIDI.sendNoteOn(midiKeyboardNotes[i], 127, instrumentDisplayed);
      delay(5);
    } else if (lastButtonState[i] == HIGH and buttonState[i] == LOW) {
      usbMIDI.sendNoteOff(midiKeyboardNotes[i], 0, instrumentDisplayed);
      delay(5);
    }
  }
}

void checkLeds_KEYBOARD_MODE() {
  for (int i = 0; i < 4; i++) {
    if (digitalRead(buttonPins[i]) == HIGH) {
      analogWrite(ledPins[i], 150);
    } else {
      analogWrite(ledPins[i], 0);
    }
  }
}

void checkChannelButton_KEYBOARD_MODE() {
  lastChannelButtonState = channelButtonState;
  channelButtonState = digitalRead(channelButtonPin);

  if (lastChannelButtonState == LOW and channelButtonState == HIGH) {
    nextInstrument();
    Serial.println(channelDisplayed);
    delay(5);
  } else if (lastChannelButtonState == HIGH and channelButtonState == LOW) {
    delay(5);
  }
}

void checkChannelLeds_KEYBOARD_MODE() {
  for (int i = 0; i < 3; i++) {
    if (buttonOn[i][currentStep] == HIGH) {
      digitalWrite(channelLedPins[i], HIGH);
    } else {
      digitalWrite(channelLedPins[i], LOW);
    }
  }
}

void nextInstrument() {
  instrumentDisplayed = instrumentDisplayed + 1;
  if (instrumentDisplayed > 4) {
    instrumentDisplayed = 2;
  }
}