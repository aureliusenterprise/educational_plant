#ifndef SHIFT_REGISTER_H
#define SHIFT_REGISTER_H

#include <Arduino.h>

void setup_shift_register(byte *chipData, int NUM_CHIPS);

// Set a single output on or off within the local chipData buffer.
void setOutput(byte *chipData, int outputIndex, bool state);

// Clear or set every output at once.
void setAllOutputs(byte *chipData, int NUM_CHIPS, bool state);

// Push chipData[] out to the physical chain and latch it.
// IMPORTANT: send the LAST chip's byte first, since it's furthest down the chain.
void updateShiftRegisters(byte *chipData, int NUM_CHIPS);

#endif