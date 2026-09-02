/*
  Two daisy-chained 74HC595 shift registers, 3 control pins.
  Chip order on the physical chain (Arduino -> Chip1 -> Chip2 -> Chip3):
    Chip1 Q7' -> Chip2 DS
  SRCLK and RCLK are shared by all three chips.

  Wiring per 74HC595 (14-pin DIP):
    DS    = pin 14 (first chip only comes from Arduino; others from previous chip's Q7')
    SRCLK = pin 11 (shared, wire in parallel across all chips)
    RCLK  = pin 12 (shared, wire in parallel across all chips)
    Q7'   = pin 9  (serial out, feeds next chip's DS)
    OE    = pin 13 (tie LOW for always-on, or drive from a pin for global blanking)
    MR    = pin 10 (tie HIGH so it never resets)
    VCC   = pin 16, GND = pin 8
*/
#include <Arduino.h>
#include "shift_register.h"

const int DS_PIN    = 2;  // serial data
const int SRCLK_PIN = 3;  // shift clock
const int RCLK_PIN  = 4;  // latch/storage clock

void setup_shift_register(byte *chipData, int NUM_CHIPS) {
  pinMode(DS_PIN, OUTPUT);
  pinMode(SRCLK_PIN, OUTPUT);
  pinMode(RCLK_PIN, OUTPUT);
  Serial.begin(9600);
  updateShiftRegisters(chipData, NUM_CHIPS);
}

// Set a single output (0-23) on or off within the local chipData buffer.
void setOutput(byte *chipData, int outputIndex, bool state) {
  int chip = outputIndex / 8;        // which chip (0, 1, 2)
  int bit  = outputIndex % 8;        // which pin on that chip (0-7)
  if (state) {
    chipData[chip] |= (1 << bit);
  } else {
    chipData[chip] &= ~(1 << bit);
  }
}

// Clear or set every output at once.
void setAllOutputs(byte *chipData, int NUM_CHIPS, bool state) {
  byte value = state ? 0xFF : 0x00;
  for (int i = 0; i < NUM_CHIPS; i++) {
    chipData[i] = value;
  }
}

// Push chipData[] out to the physical chain and latch it.
// IMPORTANT: send the LAST chip's byte first, since it's furthest down the chain.
void updateShiftRegisters(byte *chipData, int NUM_CHIPS) {
  digitalWrite(RCLK_PIN, LOW);
  for (int i = NUM_CHIPS - 1; i >= 0; i--) {
    shiftOut(DS_PIN, SRCLK_PIN, MSBFIRST, chipData[i]);
  }
  digitalWrite(RCLK_PIN, HIGH);
}
