#ifndef CONFIG_H
#define CONFIG_H

// Pin & Configuration
#define DHT_PIN 23
#define DHT_TYPE DHT22
#define MQ135_PIN 35
#define SDA_PIN 21
#define SCL_PIN 19

// OLED Display
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// WiFi Credentials
extern const char* ssid;
extern const char* password;

// HTTP Endpoint for GCP (replace with your own)
extern const char* http_endpoint;

// Interval (milliseconds)
#define INTERVAL 10000  // 10 seconds

// Global data variables
extern float temperature;
extern float humidity;
extern int gasLevel;

#endif