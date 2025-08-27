#include <EEPROM.h>

// Define the size of the emulated EEPROM
#define EEPROM_SIZE 512

void setup() {
  Serial.begin(115200);
  Serial.flush();
  // Initialize the EEPROM library
  EEPROM.begin(EEPROM_SIZE);

  // Write data to emulated EEPROM
  int value = 1;
  EEPROM.write(0, value);
  EEPROM.commit();

  // Read data from emulated EEPROM
  int readValue = EEPROM.read(0);
  Serial.print("Read value: ");
  Serial.println(readValue);
}

void loop() {
  // Your code here
}