#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>

// GUItool: begin automatically generated code
AudioSynthWaveform       waveform1;      //xy=64,280
AudioEffectEnvelope      envelope1;      //xy=232,273
AudioAnalyzePeak         peak1;          //xy=428,134
AudioOutputI2S           i2s1;           //xy=430,261
AudioConnection          patchCord1(waveform1, envelope1);
AudioConnection          patchCord2(envelope1, 0, i2s1, 0);
AudioConnection          patchCord3(envelope1, 0, i2s1, 1);
AudioConnection          patchCord4(envelope1, peak1);
AudioControlSGTL5000     sgtl5000_1;     //xy=250,358
// GUItool: end automatically generated code
