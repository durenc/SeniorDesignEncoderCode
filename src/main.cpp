#include <Arduino.h>

// -----------------------------
// Encoder + RPM calculation
// -----------------------------
const uint8_t EncoderPinA = 2;   // interrupt-capable
const uint8_t EncoderPinB = 3;   // any digital pin

// Your encoder resolution
const float PULSES_PER_REV = 1176.0f;   // pulses per full rotation (as specified)

// Measurement settings
const uint32_t SAMPLE_PERIOD_MS = 250;  // update RPM 4x per second

volatile long pulseCount = 0;

void encoderA_ISR() {
  // Direction check using B on A rising edge
  if (digitalRead(EncoderPinB) == HIGH) {
    pulseCount++;
  } else {
    pulseCount--;
  }
}

void setup() {
  delay(1000);
  Serial.begin(9600);
  delay(1000);

  pinMode(EncoderPinA, INPUT);
  pinMode(EncoderPinB, INPUT);

  attachInterrupt(digitalPinToInterrupt(EncoderPinA), encoderA_ISR, RISING);

  Serial.println("RPM measurement started");
  Serial.print("Pulses/rev = ");
  Serial.println(PULSES_PER_REV, 0);
}

void loop() {
  static uint32_t lastMillis = 0;
  static long lastPulseCount = 0;

  const uint32_t now = millis();
  if (now - lastMillis < SAMPLE_PERIOD_MS) return;

  // Atomically snapshot pulseCount
  noInterrupts();
  long currentPulseCount = pulseCount;
  interrupts();

  long deltaPulses = currentPulseCount - lastPulseCount;
  uint32_t dtMs = now - lastMillis;

  // RPM = (deltaRev / deltaTimeMinutes)
  // deltaRev = deltaPulses / PULSES_PER_REV
  // deltaTimeMinutes = dtMs / 60000
  float rpm = ( (float)deltaPulses / PULSES_PER_REV ) * (60000.0f / (float)dtMs);

  Serial.print("RPM: ");
  Serial.print(rpm, 2);
  Serial.print(" | pulses: ");
  Serial.print(currentPulseCount);
  Serial.print(" | dPulses: ");
  Serial.println(deltaPulses);

  lastPulseCount = currentPulseCount;
  lastMillis = now;
}
