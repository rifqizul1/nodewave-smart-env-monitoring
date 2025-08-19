#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "http.h"
#include <vector>

// Endpoint URL for HTTP POST to GCP
const char* http_endpoint = "https://gcp-sensor-function-242157571998.asia-southeast2.run.app";

// In-memory buffer to store data that failed to send
std::vector<SensorData> pendingData;

// Send sensor data to cloud via HTTP POST
void sendHttpPost(SensorData data) {
  // Check if WiFi is connected
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(http_endpoint);
    http.addHeader("Content-Type", "application/json");

    // Prepare JSON payload
    StaticJsonDocument<256> doc;
    doc["temperature"] = data.temperature;
    doc["humidity"] = data.humidity;
    doc["gasLevel"] = data.gasLevel;
    doc["timestamp"] = data.timestamp;

    String payload;
    serializeJson(doc, payload);

    // Send HTTP POST request
    int httpCode = http.POST(payload);
    if (httpCode > 0) {
      Serial.printf("HTTP POST success, code: %d\n", httpCode);
    } else {
      Serial.printf("HTTP POST failed, error: %s\n", http.errorToString(httpCode).c_str());
      // Save to buffer if failed
      pendingData.push_back(data);
    }
    http.end();
  } else {
    // If WiFi is not connected, save data to buffer
    Serial.println("WiFi not connected! Saving data temporarily...");
    pendingData.push_back(data);
  }
}

// Retry sending data that previously failed
void retryPendingData() {
  // Only retry if WiFi is connected and there is pending data
  if (WiFi.status() != WL_CONNECTED || pendingData.empty()) return;

  Serial.printf("Trying to send %d pending data...\n", pendingData.size());

  // Iterate through pending data and try to resend
  for (auto it = pendingData.begin(); it != pendingData.end();) {
    HTTPClient http;
    http.begin(http_endpoint);
    http.addHeader("Content-Type", "application/json");

    // Prepare JSON payload
    StaticJsonDocument<256> doc;
    doc["temperature"] = it->temperature;
    doc["humidity"] = it->humidity;
    doc["gasLevel"] = it->gasLevel;
    doc["timestamp"] = it->timestamp;

    String payload;
    serializeJson(doc, payload);

    // Send HTTP POST request
    int httpCode = http.POST(payload);
    if (httpCode > 0) {
      Serial.printf("Retry success for timestamp %s\n", it->timestamp.c_str());
      it = pendingData.erase(it); // Remove successfully sent data from buffer
    } else {
      Serial.printf("Retry failed, error: %s\n", http.errorToString(httpCode).c_str());
      ++it; // Move to next data if failed
    }
    http.end();
  }
}
