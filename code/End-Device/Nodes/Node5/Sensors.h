#include "DHT.h"

// Define variables of DHT22
#define DHT_PIN 32
#define DHT_TYPE DHT22
#define TEMP_TEMPERATURE 25
#define TEMP_HUMIDITY 40
DHT dht(DHT_PIN, DHT_TYPE);

float Temperature = 0;
float Humidity = 0;

void readSensorData(){
  // Sensor data receive
  Temperature = dht.readTemperature();
  Humidity = dht.readHumidity();

  if (isnan(Temperature) || isnan(Humidity)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    delay(1000);
  }
}