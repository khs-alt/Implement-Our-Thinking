#include "ConnectToLoRaWAN.h"
#include "ConnectToLoRaMeshNode.h"
#include <EEPROM.h>


// The commented out "printAllRegisters()" is for debugging.


// Define the network mode.
#define LORA_WAN 1
#define LORA_MESH 2

// Variables for the network mode
int current_network_mode = LORA_WAN;

 
void setup() {
  // Set DHT(temperature and humidity sensor).
  //dht.begin();

  // Read current network mode from EEPROM.
  EEPROM.begin(512);
  current_network_mode = EEPROM.read(0);

  Serial.begin(115200);
  Serial.println(F("Starting Program"));

  delay(1000);

  // Set the network according to current network mode.
  switch(current_network_mode) {
    case LORA_WAN:
      LoRaWANSetting();
      delay(1000);
      //printAllRegisters();
      delay(4000);
      break;

    case LORA_MESH:       
      LoRaMeshSetting();
      //printAllRegisters();
      break;
  }
}

void loop() {
  // Send data using the current network.
  switch(current_network_mode) {
    case LORA_WAN:
      // Send packet using LoRaWAN.
      os_runloop_once();

      // If there are unconnected nodes,
      // switch the network to LoRa mesh network.
      if (unconnected_nodes > 0) {
        current_network_mode = LORA_MESH;
        Serial.println("Switching WAN -> Mesh");

        // Write next network mode to EEPROM.
        // We have to use EEPROM because data in volatile memory is lost after deep sleep.
        EEPROM.write(0, LORA_MESH);
        EEPROM.commit();
        Serial.print("Changed EEPROM value: ");
        Serial.println(EEPROM.read(0));

        delay(6000);
        Serial.print("It will sleep");
        esp_sleep_enable_timer_wakeup(5 * 1000000); // 5 seconds
        esp_deep_sleep_start(); // for resetting
        // After deep sleep, the process is started from the beginning(setup() function).
      }
      
      // Deep sleep if there are not unconnected nodes
      // that the bridge has to uplink.
      else if(unconnected_nodes == 0) {
        esp_sleep_enable_timer_wakeup(10 * 1000000); // 10 seconds
        esp_deep_sleep_start(); // for battery efficiency
        // After deep sleep, the process is started from the beginning(setup() function).
      }
      break;

    case LORA_MESH:
      // The node in LoRa mesh network mode always listens to the packet that other nodes sent.
      LoRaMeshRecv();

      // Switch network to LoRaWAN
      // if the bridge gets data from all nodes.
      if (connected_nodes == MAX_NODE_NUM) {
        // Write next network mode to EEPROM.
        EEPROM.write(0, LORA_WAN);
        EEPROM.commit();
        Serial.print("Changed EEPROM value: ");
        Serial.println(EEPROM.read(0));
        Serial.println("Switching Mesh -> WAN");

        // Write the received data to EEPROM.
        for (int i = 1; i < MAX_MESSAGE_LEN+1; i++) {
          EEPROM.write(i, LoRaMesh_payload[i-1]);
        }
        EEPROM.commit();

        esp_sleep_enable_timer_wakeup(10 * 1000000); // 10 seconds
        esp_deep_sleep_start(); // for resetting
      }
      break;
  }
}