#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"
#include "http.h"

// Function declarations from other modules
void initWiFi();
void initNTP();
void readSensors();
void updateOLED();
String getTimestamp();

// Global OLED display object
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Global sensor data variables
float temperature = 0, humidity = 0;
int gasLevel = 0;
String timestamp = "";

// Timer variable for sensor reading interval
unsigned long lastRead = 0;

void setup() {
  Serial.begin(115200);

  // Initialize I2C for OLED display
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize OLED display
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("OLED initialization failed!");
    for(;;);  // Stop execution if OLED fails
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("Smart Env Monitor");
  display.display();

  // Initialize WiFi and NTP
  initWiFi();
  initNTP();
}

void loop() {
  unsigned long now = millis();

  // Read sensor data at defined interval
  if (now - lastRead >= INTERVAL) {
    lastRead = now;

    readSensors();                // Read sensor values
    timestamp = getTimestamp();   // Get current timestamp
    updateOLED();                 // Update OLED display

    // Create sensor data struct and send to cloud
    SensorData data {temperature, humidity, gasLevel, timestamp};
    sendHttpPost(data);

    // Print sensor data to serial monitor
    Serial.println("--- Sensor Data ---");
    Serial.print("Temp: "); Serial.println(temperature);
    Serial.print("Hum: "); Serial.println(humidity);
    Serial.print("Gas: "); Serial.println(gasLevel);
    Serial.print("Time: "); Serial.println(timestamp);
  }

  // Retry sending any pending data in the background
  retryPendingData();
}