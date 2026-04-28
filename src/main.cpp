#include <Arduino.h>
#include <Wire.h>
#include "SCMD.h"
#include "SCMD_config.h"

// -----------------------------
// Motor driver setup
// -----------------------------
SCMD myMotorDriver;

const uint8_t MOTOR_NUM = 0;        // Motor port 0
const uint8_t MOTOR_SPEED = 120;    // 0-255 speed command

// SCMD direction values
const uint8_t FORWARD = 0;
const uint8_t BACKWARD = 1;

// -----------------------------
// Encoder setup
// -----------------------------
const uint8_t EncoderPinA = 2;
const uint8_t EncoderPinB = 3;

const long PULSES_PER_REV = 1176;

volatile long pulseCount = 0;

void encoderA_ISR() {
  if (digitalRead(EncoderPinB) == HIGH) {
    pulseCount++;
  } else {
    pulseCount--;
  }
}

long getPulseCount() {
  noInterrupts();
  long count = pulseCount;
  interrupts();
  return count;
}

void resetPulseCount() {
  noInterrupts();
  pulseCount = 0;
  interrupts();
}

void driveOneRotation(uint8_t direction, uint8_t speedCommand) {
  resetPulseCount();

  myMotorDriver.setDrive(MOTOR_NUM, direction, speedCommand);

  while (abs(getPulseCount()) < PULSES_PER_REV) {
    Serial.print("Pulses: ");
    Serial.println(getPulseCount());
    delay(25);
  }

  myMotorDriver.setDrive(MOTOR_NUM, direction, 0);
  delay(500);
}

void setup() {
  delay(1000);
  Serial.begin(115200);
  delay(1000);

  pinMode(EncoderPinA, INPUT);
  pinMode(EncoderPinB, INPUT);

  attachInterrupt(digitalPinToInterrupt(EncoderPinA), encoderA_ISR, RISING);

  // -----------------------------
  // Configure SCMD motor driver
  // -----------------------------
  myMotorDriver.settings.commInterface = I2C_MODE;
  myMotorDriver.settings.I2CAddress = 0x5A;
  myMotorDriver.settings.chipSelectPin = 10;

  Serial.println("Starting SCMD motor driver...");

  while (myMotorDriver.begin() != 0xA9) {
    Serial.println("SCMD ID mismatch, trying again...");
    delay(500);
  }

  Serial.println("SCMD connected.");

  while (myMotorDriver.ready() == false);

  myMotorDriver.enable();

  Serial.println("Motor driver enabled.");
  Serial.println("Driving forward 1 rotation...");
  driveOneRotation(FORWARD, MOTOR_SPEED);

  Serial.println("Driving backward 1 rotation...");
  driveOneRotation(BACKWARD, MOTOR_SPEED);

  Serial.println("Done.");
}

void loop() {
  // Nothing here: runs once in setup()
}