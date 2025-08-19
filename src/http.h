#pragma once
#include <Arduino.h>
#include "config.h"

// Structure to hold sensor data for HTTP transmission
struct SensorData {
    float temperature;
    float humidity;
    int gasLevel;
    String timestamp;
};

// Sends sensor data to the cloud via HTTP POST
void sendHttpPost(SensorData data);

// Retries sending any sensor data that previously failed to send
void retryPendingData();
