#include <MIDI.h>
#include <SoftwareSerial.h>

const int CV_PIN_TIP = A0;
const int CV_PIN_RING = 4;
const int MANUAL_MOD_POT_PIN = A1;
const int CV_GAIN_POT_PIN = A2;
const int LED_PIN = 9;
const int RX_PIN = 2;
const int TX_PIN = 3;
const int MIDI_CH = 1;

SoftwareSerial softSerial(RX_PIN, TX_PIN);
MIDI_CREATE_INSTANCE(SoftwareSerial, softSerial, midiA);

unsigned long lastCvReadAt = 0;
unsigned long readDuration = 10;
bool isCvConnected = false;
float rawCombinedValue = 0;

const float CV_GAIN_MIN = 0;
const float CV_GAIN_MAX = 5.0;

void setup() {
  midiA.begin(MIDI_CH);
  pinMode(CV_PIN_RING, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  Serial.begin(9600);
}

void updateLed() {
  int pwm = map(rawCombinedValue, 0, 1023, 0, 255);
  analogWrite(LED_PIN, pwm);
}

void loop() {
  unsigned long now = millis();
  int midiValue = 0;

  isCvConnected = (digitalRead(CV_PIN_RING) == LOW);

  if (lastCvReadAt < now - readDuration) {

    int cvRaw = analogRead(CV_PIN_TIP);
    int cvGainValue = analogRead(CV_GAIN_POT_PIN);
    float gain = CV_GAIN_MIN + (CV_GAIN_MAX - CV_GAIN_MIN) * (cvGainValue / 1023.0);
    float cvScaled = cvRaw * gain;

    int manualModValue = analogRead(MANUAL_MOD_POT_PIN);

    if (isCvConnected) {
      rawCombinedValue = cvScaled + (float)manualModValue;
      if (rawCombinedValue > 1023) rawCombinedValue = 1023;
    } else {
      rawCombinedValue = manualModValue;
    }

    midiValue = map((int)rawCombinedValue, 0, 1023, 0, 127);
    Serial.println(midiValue);
    midiA.sendControlChange(1, midiValue, MIDI_CH);

    lastCvReadAt = now;
  }

  updateLed();
}