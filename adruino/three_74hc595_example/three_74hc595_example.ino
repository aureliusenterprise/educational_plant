#include "shift_register.h"

const int NUM_CHIPS = 2;
//byte chipData[NUM_CHIPS] = {0, 0, 0}; // index 0 = Chip1 (closest to Arduino), 2 = Chip3 (last)
byte chipData[NUM_CHIPS] = {0, 0}; // index 0 = Chip1 (closest to Arduino), 2 = Chip3 (last)

void setup() {
  setup_shift_register(chipData, NUM_CHIPS);
}

void loop() {
  // Demo: walk a single lit LED across all 24 outputs, then repeat.
  // for (int i = 0; i < NUM_CHIPS * 8; i++) {
  //   Serial.println(i);
  //   
  //   setOutput(i, HIGH);
  //   updateShiftRegisters();
  //   delay(1000);
  // }
  Serial.println("0");
  setAllOutputs(chipData, NUM_CHIPS, 0);
  updateShiftRegisters(chipData, NUM_CHIPS); 
  delay(1000);

  Serial.println("2");
  chipData[1] = 0x02;
  chipData[0] = 0x00;
  updateShiftRegisters(chipData, NUM_CHIPS); 
  delay(1000);

  Serial.println("4");
  chipData[1] = 0x04;
  chipData[0] = 0x02;
  updateShiftRegisters(chipData, NUM_CHIPS); 
  delay(1000);

  Serial.println("8");
  chipData[1] = 0x08;
  chipData[0] = 0x04;
  updateShiftRegisters(chipData, NUM_CHIPS); 
  delay(1000);

  // digitalWrite(RCLK_PIN, LOW);
  // shiftOut(DS_PIN, SRCLK_PIN, MSBFIRST, chipData[1]);  // Chip2's byte — send FIRST
  // shiftOut(DS_PIN, SRCLK_PIN, MSBFIRST, chipData[0]);  // Chip1's byte — send LAST
  // digitalWrite(RCLK_PIN, HIGH);
}

