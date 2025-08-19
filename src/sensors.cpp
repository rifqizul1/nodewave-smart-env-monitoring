#include <DHT.h>
#include "config.h"

// Create DHT sensor object
DHT dht(DHT_PIN, DHT_TYPE);

// Initialize sensors (call once in setup)
void initSensors() {
    dht.begin();  // Initialize DHT22 once
}

// Read sensor values and update global variables
void readSensors() {
    temperature = dht.readTemperature(); // Read temperature
    humidity = dht.readHumidity();       // Read humidity
    gasLevel = analogRead(MQ135_PIN);    // Read gas sensor

    // Check if DHT readings are valid
    if (isnan(temperature) || isnan(humidity)) {
        Serial.println("Failed to read DHT22 sensor");
        temperature = 0;
        humidity = 0;
    }
}
