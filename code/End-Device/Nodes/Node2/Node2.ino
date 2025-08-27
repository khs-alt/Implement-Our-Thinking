#include "ConnectToLoRaWAN.h"
#include "ConnectToLoRaMeshNode.h"
#include <EEPROM.h>

// Define the network mode
#define LORA_WAN 1
#define LORA_MESH 2
#define MAX_LORAWAN_TIME 5000 // 30 seconds final will be 5 minutes 300000

// Variables for the network mode
int current_network_mode = LORA_WAN;
int previous_network_mode = -1;
int current_LoRaWAN_time = 0;

// Check Data sent
int LORA_MESH_ACK = 0;

// Payload to send to the network

 
void setup() {
//printAllRegisters();
  // DHT setting
  //dht.begin();
  EEPROM.begin(512);
  current_network_mode = EEPROM.read(0);

  Serial.begin(115200);
  Serial.println(F("Starting Program"));

  delay(1000);
  //printAllRegisters();
    switch(current_network_mode) {
      case LORA_WAN:
        LoRaWANSetting();
        delay(1000);
        //printAllRegisters();
        //rf95.all_register_init();
        delay(4000);
        current_LoRaWAN_time = millis();
        Serial.print("current_LoRaWAN_time: ");
        Serial.println(current_LoRaWAN_time);
        
        break;
      case LORA_MESH:
        //rf95.all_register_init();        
        LoRaMeshSetting();
        //printAllRegisters();
        break;
    }
}

void loop() {
  // Set the network after switching the network
  //if (current_network_mode != previous_network_mode) {

  //}
  previous_network_mode = current_network_mode;
  // Send data using the current network
  switch(current_network_mode) {
    case LORA_WAN:

      if(downlink_payload == 0){
        EEPROM.write(0, LORA_MESH);
        EEPROM.commit();
        Serial.print("Changed EEPROM value: ");
        Serial.println(EEPROM.read(0));
        Serial.println("Switching WAN -> MESH");
        
        delay(6000);
        Serial.print("It will sleep and change LoRa Mesh");
        esp_sleep_enable_timer_wakeup(5 * 1000000);
        esp_deep_sleep_start();
      }
      // receive downlink 0x01 from SENET (That means all nodes have to be slept)
      if(downlink_payload == 1){
        current_network_mode = LORA_MESH;
        Serial.println("SLEEP");
        downlink_payload = -1;

        delay(4000);
        esp_sleep_enable_timer_wakeup(60 * 1000000);//60 seconds
        esp_deep_sleep_start();
      }
      if ((count_do_send + count_noJoinAccept) > 20){//Switch
        current_network_mode = LORA_MESH;
        Serial.println("INO file count_noJoinAccept : " + String(count_noJoinAccept));
        count_noJoinAccept = 0;
        EEPROM.write(0, LORA_MESH);
        EEPROM.commit();
        Serial.print("Changed EEPROM value: ");
        Serial.println(EEPROM.read(0));

        delay(6000);
        Serial.print("It will sleep");
        esp_sleep_enable_timer_wakeup(5 * 1000000);
        esp_deep_sleep_start();

        // Change the previous network mode
      }
      else{
      os_runloop_once();
      // Serial.println("after os_runloop_once Register Reset");
      // printAllRegisters();
      }
      
      break;

    case LORA_MESH:
      // receive downlink 0x00 from SENET (That means all nodes have to be switched WAN -> MESH)  
      if(count_mesh_send > 30){
        EEPROM.write(0, LORA_WAN);
        EEPROM.commit();
        Serial.print("Changed EEPROM value: ");
        Serial.println(EEPROM.read(0));

        delay(4000);
        Serial.print("It will sleep");
        esp_sleep_enable_timer_wakeup(60 * 1000000);//60 seconds
        esp_deep_sleep_start();
      }


          LoRaMeshRecv();
        
      break;
    
  }
}