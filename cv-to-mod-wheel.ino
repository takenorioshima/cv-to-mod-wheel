#include <MIDI.h>
#include <SoftwareSerial.h>

const int CV_PIN_TIP = A0;
const int CV_PIN_RING = 4;
const int MANUAL_MOD_POT_PIN = A1;
const int CV_GAIN_POT_PIN = A2;

const int RX_PIN = 2;
const int TX_PIN = 3;
const int MIDI_CH = 1;

SoftwareSerial softSerial(RX_PIN, TX_PIN);
MIDI_CREATE_INSTANCE(SoftwareSerial, softSerial, midiA);

unsigned long lastCvReadAt = 0;
unsigned long readDuration = 10;

const float CV_GAIN_MIN = 1.0;
const float CV_GAIN_MAX = 5.0; 

void setup() {
  midiA.begin(MIDI_CH);
  pinMode(CV_PIN_RING, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  unsigned long now = millis();

  if (lastCvReadAt < now - readDuration) {

    int cvRaw = analogRead(CV_PIN_TIP);           
    int cvGainPot = analogRead(CV_GAIN_POT_PIN);  
    int manualModPot = analogRead(MANUAL_MOD_POT_PIN); 

    float gain = CV_GAIN_MIN + (CV_GAIN_MAX - CV_GAIN_MIN) * (cvGainPot / 1023.0);
    float cvScaled = cvRaw * gain;

    float combined = cvScaled + (float) manualModPot;
    if (combined > 1023) combined = 1023;

    int midiValue = map((int)combined, 0, 1023, 0, 127);

    midiA.sendControlChange(1, midiValue, MIDI_CH);
    Serial.println(midiValue);

    lastCvReadAt = now;
  }

  if (digitalRead(CV_PIN_RING) == HIGH) {
    // disconnected
  } else {
    // connected
  }
}