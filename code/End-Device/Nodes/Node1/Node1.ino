#include "ConnectToLoRaWAN.h"
#include "ConnectToLoRaMeshNode.h"
#include <EEPROM.h>


// The commented out "printAllRegisters()" for debugging.


// Define the network mode
#define LORA_WAN 1
#define LORA_MESH 2

// Variables for the network mode.
int current_network_mode = LORA_WAN;

 
void setup() {
  //printAllRegisters();

  // Set to use DHT(temperature and humidity sensor).
  //dht.begin();

  // Read current network mode from EEPROM.
  EEPROM.begin(512);
  current_network_mode = EEPROM.read(0);

  Serial.begin(115200);
  Serial.println(F("Starting Program"));

  delay(1000);
  //printAllRegisters();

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
      // Receive downlink 0x00 from Senet. (That means all nodes have to switch to LoRa mesh network.)
      if(downlink_payload == 0){
        // Write next network mode to EEPROM.
        // We have to use EEPROM because data in volatile memory is lost after deep sleep.
        EEPROM.write(0, LORA_MESH);
        EEPROM.commit();
        Serial.print("Changed EEPROM value: ");
        Serial.println(EEPROM.read(0));
        Serial.println("Switching WAN -> MESH");
        
        delay(6000);
        Serial.print("It will sleep and change LoRa Mesh");
        esp_sleep_enable_timer_wakeup(5 * 1000000); // 5 seconds
        esp_deep_sleep_start(); // for resetting
        // After deep sleep, the process is started from the beginning(setup() function).
      }

      // Receive downlink 0x01 from Senet. (That means all nodes have to be slept.)
      if(downlink_payload == 1){
        current_network_mode = LORA_MESH;
        Serial.println("SLEEP");
        downlink_payload = -1; // Initialize downlink_payload.

        delay(4000);
        esp_sleep_enable_timer_wakeup(60 * 1000000); // 60 seconds
        esp_deep_sleep_start(); // for battery efficiency
        // After deep sleep, the process is started from the beginning(setup() function).
      }

      // If LoRaWAN joining or uplinking is failed, switch to LoRa mesh network.
      if ((count_do_send + count_noJoinAccept) > 20){//Switch
        current_network_mode = LORA_MESH;
        Serial.println("INO file count_noJoinAccept : " + String(count_noJoinAccept));
        count_noJoinAccept = 0; // Initialize count_noJoinAccept

        // Write next network mode to EEPROM.
        EEPROM.write(0, LORA_MESH);
        EEPROM.commit();
        Serial.print("Changed EEPROM value: ");
        Serial.println(EEPROM.read(0));

        delay(6000);
        Serial.print("It will sleep");
        esp_sleep_enable_timer_wakeup(5 * 1000000);
        esp_deep_sleep_start();
        // After deep sleep, the process is started from the beginning(setup() function).
      }

      // Send packet using LoRaWAN.
      else{
      os_runloop_once();
      // Serial.println("after os_runloop_once Register Reset");
      // printAllRegisters();
      }
      
      break;

    case LORA_MESH:
      // If the node succeeds to send packet more than 30 times,
      // it thinks that it's enough to send packet using LoRa mesh network
      // and go to the deep sleep mode.  
      if(count_mesh_send > 30){
        // Write next network mode to EEPROM.
        EEPROM.write(0, LORA_WAN);
        EEPROM.commit();
        Serial.print("Changed EEPROM value: ");
        Serial.println(EEPROM.read(0));

        delay(4000);
        Serial.print("It will sleep");
        esp_sleep_enable_timer_wakeup(60 * 1000000); //60 seconds
        esp_deep_sleep_start();
        // After deep sleep, the process is started from the beginning(setup() function).
      }

      // The node in LoRa mesh network mode always listens to the packet that other nodes sent.
      LoRaMeshRecv();
        
      break;
    
  }
}