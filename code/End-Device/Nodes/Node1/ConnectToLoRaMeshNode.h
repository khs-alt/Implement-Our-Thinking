#include <RHRouter.h>
#include <RHMesh.h>
#include <RH_RF95.h>
#include <SPI.h>

// Mesh has much greater memory requirements, and you may need to limit the
// max message length to prevent weird crashes
#define RH_MESH_MAX_MESSAGE_LEN 50
#define MAX_MESSAGE_LEN 21
#define MAX_NODE_NUM 5

// In this small artifical network of 4 nodes,
#define DESTINATION_ADDRESS 2
#define THIS_NODE_ADDRESS 1      // address of this node

// lilygo T3 v2.1.6
// lora SX1276/8
#define LLG_SCK 5
#define LLG_MISO 19
#define LLG_MOSI 27
#define LLG_CS  18
#define LLG_RST 23
#define LLG_DI0 26
#define LLG_DI1 33
#define LLG_DI2 32

#define LLG_LED_GRN 25

// oled
#define LLG_OLED_SDA 21
#define LLG_OLED_SCL 22

// tfcard
#define LLG_SD_CS   13
#define LLG_SD_MISO 2
#define LLG_SD_MOSI 15
#define LLG_SD_SCK  14

int count_mesh_send = 0;

// delay between successive transmissions
#define TXINTERVAL 10000
unsigned long nextTxTime;

// Singleton instance of the radio driver
RH_RF95 rf95(LLG_CS, LLG_DI0); // slave select pin and interrupt pin, [heltec|ttgo] ESP32 Lora OLED with sx1276/8
// Class to manage message delivery and receipt, using the driver declared above
RHMesh manager(rf95, THIS_NODE_ADDRESS);

// Set up to use LoRa mesh network (node)
void LoRaMeshSetting() {
  //dht.begin();
  Serial.begin(115200);
  Serial.print(F("initializing node "));
  Serial.print(THIS_NODE_ADDRESS);
  rf95.all_register_init();
  Serial.println("Start Print Registers");
  rf95.printRegisters();
  Serial.println("");

  if (!manager.init())
    {Serial.println(" init failed");} 
  else
    {Serial.println(" done");}  // Defaults after init are 434.0MHz, 0.05MHz AFC pull-in, modulation FSK_Rb2_4Fd36 

  rf95.setTxPower(20, false); // with false output is on PA_BOOST, power from 2 to 20 dBm, use this setting for high power demos/real usage
  //rf95.setTxPower(1, true); // true output is on RFO, power from 0 to 15 dBm, use this setting for low power demos ( does not work on lilygo lora32 )
  rf95.setFrequency(915.0);
  rf95.setCADTimeout(500);
  // long range configuration requires for on-air time
  manager.addRouteTo(DESTINATION_ADDRESS, DESTINATION_ADDRESS);//This is for static routing.
  boolean longRange = false;
  if (longRange) 
    {
    // custom configuration
    RH_RF95::ModemConfig modem_config = {
      0x78, // Reg 0x1D: BW=125kHz, Coding=4/8, Header=explicit
      0xC4, // Reg 0x1E: Spread=4096chips/symbol, CRC=enable
      0x08  // Reg 0x26: LowDataRate=On, Agc=Off.  0x0C is LowDataRate=ON, ACG=ON
      };
    rf95.setModemRegisters(&modem_config);
    }
  else
    {
    // Predefined configurations( bandwidth, coding rate, spread factor ):
    // Bw125Cr45Sf128     Bw = 125 kHz, Cr = 4/5, Sf = 128chips/symbol, CRC on. Default medium range
    // Bw500Cr45Sf128     Bw = 500 kHz, Cr = 4/5, Sf = 128chips/symbol, CRC on. Fast+short range
    // Bw31_25Cr48Sf512   Bw = 31.25 kHz, Cr = 4/8, Sf = 512chips/symbol, CRC on. Slow+long range
    // Bw125Cr48Sf4096    Bw = 125 kHz, Cr = 4/8, Sf = 4096chips/symbol, low data rate, CRC on. Slow+long range
    // Bw125Cr45Sf2048    Bw = 125 kHz, Cr = 4/5, Sf = 2048chips/symbol, CRC on. Slow+long range
    if (!rf95.setModemConfig(RH_RF95::Bw125Cr45Sf128))
      {Serial.println(F("set config failed"));}
    }
  Serial.println("RF95 ready");
  nextTxTime = millis();
  Serial.println("Start Print Registers");
  rf95.make_mesh_init(); // Initialize registers.
  rf95.printRegisters();
  Serial.println("delay 3 seconds");
  delay(3000);
  
}


// Receiving data with LoRa mesh network
uint8_t data[MAX_MESSAGE_LEN];
uint8_t buf[RH_MESH_MAX_MESSAGE_LEN];
uint8_t res;

// Sending data with LoRa mesh network
void LoRaMeshRecv() {
  // send message every TXINTERVAL millisecs
  if (millis() > nextTxTime)
  {

    
    nextTxTime += TXINTERVAL;
    manager.addRouteTo(DESTINATION_ADDRESS, DESTINATION_ADDRESS);//This is for static routing.
    memcpy(data, buf, MAX_MESSAGE_LEN); //this is start node so we can't to copy recevied data
    data[MAX_MESSAGE_LEN - 1] = '\0';
    readSensorData();

    data[0] = data[0] + 1;
    data[4] = (uint8_t)(rf95.lastRssi() * -1);
    data[5] = THIS_NODE_ADDRESS;
    data[6] = TEMP_TEMPERATURE;//(uint8_t)byte(Temperature);//Temperature
    data[7] = TEMP_HUMIDITY;//(uint8_t)byte(Temperature);//Temperature

    //below code will be work final version.
    // Serial.println((uint8_t)byte(Temperature));
    // Serial.println((uint8_t)byte(Humidity));

    for(int j = 0; j < MAX_MESSAGE_LEN; j++){
      Serial.print(data[j]);
      Serial.print(" ");
    }
    Serial.println();


    nextTxTime += TXINTERVAL;
    // Serial.println("Start Print Registers");
    //rf95.printRegisters();
    // Serial.println("");
    Serial.print("Sending to destination n.");
    Serial.print(DESTINATION_ADDRESS);
    Serial.print(" res=");
    res = manager.sendtoWait(data, sizeof(data), DESTINATION_ADDRESS);
    Serial.println(res);
    if (res == RH_ROUTER_ERROR_NONE){}
    else
    {
      Serial.println("sendtoWait failed. Are the bridge/intermediate mesh nodes running?");
    }

    count_mesh_send++;
  }

  uint8_t len = sizeof(buf);
  uint8_t from;
  if (manager.recvfromAck(buf, &len, &from))
    {
    Serial.print("message from node n.");
    Serial.print(from);
    Serial.print(": ");
    Serial.print((char*)buf);
    Serial.print(" rssi: ");
    Serial.println(rf95.lastRssi());
    } 
}