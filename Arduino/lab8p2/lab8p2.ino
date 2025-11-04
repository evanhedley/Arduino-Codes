#include "audio_library_stuff.h"
int buttonPins[4] = { 33, 34, 40, 41 };
bool buttonState[4];
bool lastButtonState[4];
int ledPins[4] = { 5, 6, 9, 10 };
int waveformFrequencies[4] = { 262, 330, 392, 494 };
int waveforms[3] = { WAVEFORM_SINE, WAVEFORM_SAWTOOTH, WAVEFORM_SQUARE };
int releasePot = A13;
int maxBrightness = 255;
int currentPeak = 0;
int waveformDisplayed = 0;
int releasePotVal = 0;
int releaseLength = analogRead(A13);
int mappedReleaseLength = map(releaseLength, 0, 1023, 50, 2000);
int octSwitch = 24;
int octSwitchValue = 1;
int waveformButton = 37;
int lastWaveform = 0;
int currentWaveform = 0;
bool buttonOn[3][4] = {
  { LOW, LOW, LOW, LOW },
  { LOW, LOW, LOW, LOW },
  { LOW, LOW, LOW, LOW }
};

void setup() {
  Serial.begin(9600);
  AudioMemory(12);
  sgtl5000_1.enable();
  sgtl5000_1.volume(0.5);
  waveform1.begin(WAVEFORM_SINE);
  waveform1.amplitude(0.2);  //amplitude (volume) can be 0 to 1 and this is usually a good volume for headphones
  waveform1.frequency(262);
  // play middle C frequency
  for (int i = 0; i < 4; i++) {
    pinMode(buttonPins[i], INPUT);
  }
}

void loop() {
  checkButtons_KEYBOARD_MODE();
  checkEnvelope();
  release();
  checkOctave();
  checkWaveform();
  checkWaveformButton();
}

void checkButtons_KEYBOARD_MODE() {
  for (int i = 0; i < 4; i++) {
    lastButtonState[i] = buttonState[i];
    buttonState[i] = digitalRead(buttonPins[i]);

    if (lastButtonState[i] == LOW and buttonState[i] == HIGH) {
      Serial.println(i);
      waveform1.frequency(waveformFrequencies[i] * octSwitchValue);
      envelope1.noteOn();
      delay(5);
    } else if (lastButtonState[i] == HIGH and buttonState[i] == LOW) {
      envelope1.noteOff();
      delay(5);
    }
  }
}
void checkEnvelope() {
  envelope1.attack(200);                   // 200 ms for the sound to fade in
  envelope1.decay(0);                      // no decay for now
  envelope1.sustain(1.0);                  // sustain at full volume
  envelope1.release(mappedReleaseLength);  // 1 second fade out on noteOff()
}

void release() {
  releaseLength = analogRead(A13);
  mappedReleaseLength = map(releaseLength, 0, 1023, 50, 2000);
  Serial.println(mappedReleaseLength);
}

void checkOctave() {
  if (digitalRead(octSwitch) == HIGH) {
    octSwitchValue = 2;
  } else {
    octSwitchValue = 1;
  }
}

void checkWaveformButton() {
  lastWaveform = currentWaveform;
  currentWaveform = digitalRead(waveformButton);

  if (lastWaveform == LOW and currentWaveform == HIGH) {
    waveform1.begin(waveforms[waveformDisplayed]);
    checkWaveform();
    Serial.println(waveformDisplayed);
    delay(5);
  } else if (lastWaveform == HIGH and currentWaveform == LOW) {
    delay(5);
  }
}

void checkWaveform() {
  waveformDisplayed = waveformDisplayed + 1;
  if (waveformDisplayed > 2) {
    waveformDisplayed = 0;
  }
}

void checkPeak() {
  if (peak1.available()) {
    currentPeak = peak1.read() * maxBrightness;
    Serial.println(currentPeak);
  }
}

void checkPeakLeds() {
  for (int i = 0; i < 4; i++) {
    analogWrite(ledPins[i], currentPeak);
  }
}
