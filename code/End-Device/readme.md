# End Device

## 1. File Structure

```bash
End-Device
│
├── Bridge
│   ├── Bridge.ino
│   ├── ConnectToLoRaMeshNode.h
│   └── ConnectToLoRaWAN.h
│
├── Nodes
│   ├── Node1
│   │   ├── ConnectToLoRaMeshNode.h
│   │   ├── ConnectToLoRaWAN.h
│   │   ├── Node1.ino
│   │   ├── OLEDDisplay.h
│   │   └── Sensors.h
│   ├── Node2
│   │   ├── ConnectToLoRaMeshNode.h
│   │   ├── ConnectToLoRaWAN.h
│   │   ├── Node2.ino
│   │   ├── OLEDDisplay.h
│   │   └── Sensors.h
│   ├── Node3
│   │   ├── ConnectToLoRaMeshNode.h
│   │   ├── ConnectToLoRaWAN.h
│   │   ├── Node3.ino
│   │   ├── OLEDDisplay.h
│   │   └── Sensors.h
│   ├── Node4
│   │   ├── ConnectToLoRaMeshNode.h
│   │   ├── ConnectToLoRaWAN.h
│   │   ├── Node4.ino
│   │   ├── OLEDDisplay.h
│   │   └── Sensors.h
│   └── Node5
│       ├── ConnectToLoRaMeshNode.h
│       ├── ConnectToLoRaWAN.h
│       ├── Node5.ino
│       ├── OLEDDisplay.h
│       └── Sensors.h
│
├── set_EEPROM_value
│   └── set_EEPROM_value.ino
│ 
├── libraries.zip
└── readme.md
```

 <br/>

## 2. Development Environment

- AMD Ryzen 5 5560U with Radeon Graphics 2.30 GHz

- Windows 10 Pro
- Arduino IDE 2.0.1

<br/>

## 3. Hardware

- Heltec ESP32 WiFi LoRa (V2)

  ![esp32](../../image/heltec.jpg)

  

- 915MHz LoRa omnidirectional antenna 2dBi

  ![antenna](../../image/antenna.jpg)

<br/>

## 4. Software

- __Board Manager__: esp32 by Espressif Systems 2.0.8

	1. File > Preferences > Additional board manager URLs

	2. Add below URLs to Additional board manager URLs

      ```bash
      https://dl.espressif.com/dl/package_esp32_index.json
      
      https://github.com/Heltec-Aaron-Lee/WiFi_Kit_series/releases/download/0.0.7/package_heltec_esp32_index.json
      
      https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
      ```

	3. Install esp32 by Espressif Systems 2.0.8 using boards manager installation in Arduino IDE.

<br/>

-  __Libraries__
    1. Download `libraries.zip` located in `Implement Our Thinking/code/End-Device`.
    2. Move `libraries.zip` to `C:\Users\[User Name]\Documents\Arduino`.
    3. Unpack `libraries.zip`. The file path of that directory should be displayed as `C:\Users\[User Name]\Documents\Arduino\libraries`.

<br/>

## 5. Making Five Nodes

To test the system, you need five nodes. This is the process to make five nodes. 

1. Download `Implement Our Thinking/code/End-Device/Nodes` folder.

2. Put APPEUI, DEVEUI and APPKEY of each node to `ConnectToLoRaWAN.h` in each `Node#` folder.

   ex) Put APPEUI, DEVEUI and APPKEY of node1 to `Node1` folder.

4. Upload the each  `Node#.ino` to each Heltec ESP32 WiFi LoRa (V2).
5. Each Heltec ESP32 WiFi LoRa (V2) becomes each node.

<br/>

## 6. Making a Bridge

1. Download `Implement Our Thinking/code/End-Device/Bridge` folder.
2. Put APPEUI, DEVEUI and APPKEY of the bridge to `ConnectToLoRaWAN.h` in each copy of `Bridge` folder.
3. Upload  `Bridge.ino` to Heltec ESP32 WiFi LoRa (V2).

4. The Heltec ESP32 WiFi LoRa (V2) becomes the bridge.

<br/>

## 7. APPEUI, DEVEUI and APPKEY from Senet

You can get APPEUI, DEVEUI and APPKEY from Senet as below pictures.

If you request to me, I will send my Senet account to you.

![senet](../../image/senet.jpg)

<br/>

## 8. Upload Setting in Arduino IDE

- Select the board.
  - Tools > Board > esp32 > Heltec WiFi LoRa 32(V2)
- Set the upload speed.
  - Tools > Upload Speed > 115200

<br/>

## 9. Initializing EEPROM

If you want to restart the entire process for testing again, you should initialize EEPROM to 1(LoRaWAN mode). Download `Implement Our Thinking/code/End-Device/set_EEPROM_value` directory and upload the code to each node. If EEPROM is not initialized after uploading code, just change the device to another Heltec ESP32 WiFi LoRa (V2).

<br/>

## 10. Dependency Issue

The registers of SX1276 are really dedicated. We are not sure that the code for node and bridge is working well in other development environments. There are several suggestions for trouble shooting.

- Change the device to another Heltec ESP32 WiFi LoRa (V2).
- Initialize EEPROM and do the whole process from beginning again.
- Run the code in same development environment as described in "2. Development Environment".

