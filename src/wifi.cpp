#include <WiFi.h>
#include "config.h"

// WiFi credentials
const char* ssid = "rifqizul";  
const char* password = "rifqizul_";  

// Initialize WiFi connection
void initWiFi() {
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
  Serial.println(WiFi.localIP()); // Print local IP
}