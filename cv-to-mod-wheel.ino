#include <MIDI.h>
#include <SoftwareSerial.h>

const int CV_PIN_TIP = A0;
const int CV_PIN_RING = 4;

const int RX_PIN = 2;
const int TX_PIN = 3;
const int MIDI_CH = 1;

SoftwareSerial softSerial(RX_PIN, TX_PIN);
MIDI_CREATE_INSTANCE(SoftwareSerial, softSerial, midiA)

int cvValue = 0;
unsigned long lastCvReadAt = 0;
unsigned long readDuration = 10;

void setup() {
  midiA.begin(MIDI_CH);
  pinMode(CV_PIN_RING, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  unsigned long now = millis();

  // Read CV Value
  if (lastCvReadAt < now - readDuration) {
    cvValue = analogRead(CV_PIN_TIP);
    Serial.println(cvValue);
    int midiValue = map(cvValue, 0, 1023, 0, 127);
    midiA.sendControlChange(1, midiValue, MIDI_CH);
    lastCvReadAt = now;
  }

  // Check if CV cable is plugged in
  if (digitalRead(CV_PIN_RING) == HIGH) {
    Serial.println("disconnected");
  } else {
    Serial.println("connected");
  }
}
