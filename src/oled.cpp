// oled.cpp
#include <Adafruit_SSD1306.h>
#include "config.h"

// Use external display object declared in main.cpp
extern Adafruit_SSD1306 display; 

// Tambahkan extern untuk variabel sensor
extern float temperature;
extern float humidity;
extern int gasLevel;
extern String timestamp;

// Update OLED display with current sensor data
void updateOLED() {
  display.clearDisplay();      
  display.setTextSize(1);      

  display.setCursor(0,0);
  display.print("Temp: ");
  display.print(temperature, 1);
  display.print("C  Hum: ");
  display.print(humidity, 0);
  display.println("%");

  display.setCursor(0,16);
  display.print("Gas: ");
  display.print(gasLevel);

  display.setCursor(0,32);
  display.print("Time: ");
  display.print(timestamp);

  display.display();           
}
