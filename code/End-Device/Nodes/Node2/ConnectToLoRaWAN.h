#include <lmic.h>
#include <hal/hal.h>
#include <SPI.h>
#include "Sensors.h"
#include <EEPROM.h>

// #include <arduino_lmic.h>
// #include <arduino_lmic_hal_boards.h>
// #include <arduino_lmic_lorawan_compliance.h>

#define MAX_MESSAGE_LEN 22

#ifdef COMPILE_REGRESSION_TEST
# define FILLMEIN 0
#else
# warning "You must replace the values marked FILLMEIN with real values from the TTN control panel!"
# define FILLMEIN (#dont edit this, edit the lines that use FILLMEIN)
#endif

// Define app EUI, device EUI, app Key for connection
// APPEUI and DEVEUI is little-endian format.
// For example, if APPEUI is "0102030405060708", APPEUI[8] = {0x08, 0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01}
// DEVEUI is also same as APPEUI.
// APPKEY is big-endian format.
// For example, if APPKEY is "010203040506070809111213141516",
// APPKEY[16] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16}
static const u1_t PROGMEM APPEUI[8]=  { 0x01, 0x00, 0x01, 0x00, 0x00, 0x0C, 0x25, 0x00 };
void os_getArtEui (u1_t* buf) { memcpy_P(buf, APPEUI, 8);}

static const u1_t PROGMEM DEVEUI[8]= {0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x0C, 0x25};
void os_getDevEui (u1_t* buf) { memcpy_P(buf, DEVEUI, 8);}

static const u1_t PROGMEM APPKEY[16] = { 0x31, 0xE6, 0x8A, 0xF0, 0x9B, 0x9E, 0xA5, 0x4A, 0xF1, 0x2B, 0xD1, 0x69, 0xEC, 0xFA, 0x29, 0x81 };// 
void os_getDevKey (u1_t* buf) {  memcpy_P(buf, APPKEY, 16);}  

// Define job for sending data to Senet
static osjob_t sendjob;

// Schedule TX every this many seconds (might become longer due to duty cycle limitations).
const unsigned TX_INTERVAL = 10;

// Count the call of do_send()
int count_do_send = 0;

// Count the no JoinAccept
int count_noJoinAccept = 0;

// Define payload 
byte LoRaWAN_payload[3];

// Downlink Payload
int downlink_payload = -1;

// Pin mapping
//
// Adafruit BSPs are not consistent -- m0 express defs ARDUINO_SAMD_FEATHER_M0,
// m0 defs ADAFRUIT_FEATHER_M0
//
const lmic_pinmap lmic_pins = {
    .nss = 18,
    .rxtx = LMIC_UNUSED_PIN,
    .rst = 14,
    .dio = {26, 34, 35},
};



// Print numbers as hex foramt
void printHex2(unsigned v) {
    v &= 0xff;
    if (v < 16)
        Serial.print('0');
    Serial.print(v, HEX);
}

void printAllRegisters(void) {
    uint8_t regbuf[0x80];
    regbuf[0] = 0;
    hal_spi_read(1, regbuf + 1, sizeof(regbuf) - 1);

    for (unsigned i = 0; i < sizeof(regbuf); ++i) {
        if (i % 16 == 0) {
            Serial.println();
            printHex2(i);
        }
        Serial.print(((i % 8) == 0) ? F(" - ") : F(" "));
        printHex2(regbuf[i]);
    }

    // reset the radio, just in case the register dump caused issues.
    hal_pin_rst(0);
    delay(2);
    hal_pin_rst(2);
    delay(6);

    // restore the radio to idle.
    const uint8_t opmode = 0x88;    // LoRa and sleep.
    hal_spi_write(0x81, &opmode, 1);
}

// Send data to Senet using LoRaWAN
void do_send(osjob_t* j){
    // Check if there is not a current TX/RX job running
    if (LMIC.opmode & OP_TXRXPEND) {
        Serial.println(F("OP_TXRXPEND, not sending"));
    } 
    else {
        Serial.println("Send to Senet ");
        LoRaWAN_payload[0] = TEMP_TEMPERATURE;
        LoRaWAN_payload[1] = TEMP_HUMIDITY;
        Serial.print("Temperature: ");
        Serial.println(TEMP_TEMPERATURE);
        Serial.print("Humidity: ");
        Serial.println(TEMP_HUMIDITY);


        // Prepare upstream data transmission at the next possible time.
        
        LMIC_setTxData2(1, LoRaWAN_payload, sizeof(LoRaWAN_payload)-1, 0);
        Serial.println(F("Packet queued"));
        count_do_send++;
    }
    // Next TX is scheduled after TX_COMPLETE event.
}

// Handle events
void onEvent (ev_t ev) {
    Serial.print(os_getTime());
    Serial.print(": ");
    switch(ev) {
        case EV_SCAN_TIMEOUT:
            Serial.println(F("EV_SCAN_TIMEOUT"));
            break;
        case EV_BEACON_FOUND:
            Serial.println(F("EV_BEACON_FOUND"));
            break;
        case EV_BEACON_MISSED:
            Serial.println(F("EV_BEACON_MISSED"));
            break;
        case EV_BEACON_TRACKED:
            Serial.println(F("EV_BEACON_TRACKED"));
            break;
        case EV_JOINING:
            Serial.println(F("EV_JOINING"));
            break;
        case EV_JOINED:
            Serial.println(F("EV_JOINED"));
            {
              u4_t netid = 0;
              devaddr_t devaddr = 0;
              u1_t nwkKey[16];
              u1_t artKey[16];
              LMIC_getSessionKeys(&netid, &devaddr, nwkKey, artKey);
              Serial.print("netid: ");
              Serial.println(netid, DEC);
              Serial.print("devaddr: ");
              Serial.println(devaddr, HEX);
              Serial.print("AppSKey: ");
              for (size_t i=0; i<sizeof(artKey); ++i) {
                if (i != 0)
                  Serial.print("-");
                printHex2(artKey[i]);
              }
              Serial.println("");
              Serial.print("NwkSKey: ");
              for (size_t i=0; i<sizeof(nwkKey); ++i) {
                      if (i != 0)
                              Serial.print("-");
                      printHex2(nwkKey[i]);
              }
              Serial.println();
            }
            // Disable link check validation (automatically enabled
            // during join, but because slow data rates change max TX
	    // size, we don't use it in this example.
            LMIC_setLinkCheckMode(0);
            break;
        /*
        || This event is defined but not used in the code. No
        || point in wasting codespace on it.
        ||
        || case EV_RFU1:
        ||     Serial.println(F("EV_RFU1"));
        ||     break;
        */
        case EV_JOIN_FAILED:
            Serial.println(F("EV_JOIN_FAILED"));
            break;
        case EV_REJOIN_FAILED:
            Serial.println(F("EV_REJOIN_FAILED"));
            break;
            break;
        case EV_TXCOMPLETE:
            Serial.println(F("EV_TXCOMPLETE (includes waiting for RX windows)"));
            if (LMIC.txrxFlags & TXRX_ACK)
              Serial.println(F("Received ack"));
            // Process downlink data
            if (LMIC.dataLen) {
              Serial.println(F("Received "));
              Serial.println(LMIC.dataLen);
              Serial.println(F(" bytes of payload"));

              Serial.print(F("data beg: "));
              Serial.println(LMIC.dataBeg);

              downlink_payload = LMIC.frame[LMIC.dataBeg];
              
              Serial.print("Downlink from Senet : ");
              Serial.println(downlink_payload);
            }
            // Schedule next transmission
            os_setTimedCallback(&sendjob, os_getTime()+sec2osticks(TX_INTERVAL), do_send);
            break;
        case EV_LOST_TSYNC:
            Serial.println(F("EV_LOST_TSYNC"));
            break;
        case EV_RESET:
            Serial.println(F("EV_RESET"));
            break;
        case EV_RXCOMPLETE:
            // data received in ping slot
            Serial.println(F("EV_RXCOMPLETE"));
            break;
        case EV_LINK_DEAD:
            Serial.println(F("EV_LINK_DEAD"));
            break;
        case EV_LINK_ALIVE:
            Serial.println(F("EV_LINK_ALIVE"));
            break;
        /*
        || This event is defined but not used in the code. No
        || point in wasting codespace on it.
        ||
        || case EV_SCAN_FOUND:
        ||    Serial.println(F("EV_SCAN_FOUND"));
        ||    break;
        */
        case EV_TXSTART:
            Serial.println(F("EV_TXSTART"));
            break;
        case EV_TXCANCELED:
            Serial.println(F("EV_TXCANCELED"));
            break;
        case EV_RXSTART:
            /* do not print anything -- it wrecks timing */
            break;
        case EV_JOIN_TXCOMPLETE:
            Serial.println(F("EV_JOIN_TXCOMPLETE: no JoinAccept"));
            Serial.println("after EV_JOIN_TXCOMPLETE: no JoinAccep Register");
            printAllRegisters();
            Serial.println("");
            count_noJoinAccept++;
            Serial.println("count_noJoinAccept: " +String(count_noJoinAccept));
            break;

        default:
            Serial.print(F("Unknown event: "));
            Serial.println((unsigned) ev);
            break;
    }
}

// Set up to use LoRaWAN
void LoRaWANSetting() {
  SPI.begin(5, 19, 27, 18);
  delay(5000);
  while (! Serial);

  #ifdef VCC_ENABLE
  // For Pinoccio Scout boards
  pinMode(VCC_ENABLE, OUTPUT);
  digitalWrite(VCC_ENABLE, HIGH);
  delay(1000);
  #endif

  // LMIC init

  os_init();

  LMIC_reset();
  LMIC_setLinkCheckMode(0);
  LMIC_setDrTxpow(DR_SF7,14);
  LMIC_selectSubBand(1);

  // Start job (sending automatically starts OTAA too)
  do_send(&sendjob);
}