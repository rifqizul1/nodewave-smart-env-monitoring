#include <NTPClient.h>
#include <WiFiUdp.h>
#include "config.h"

// Create UDP instance for NTP communication
WiFiUDP ntpUDP;

// Create NTP client object with time offset (GMT+7) and update interval
NTPClient timeClient(ntpUDP, "pool.ntp.org", 7*3600, 60000); 

// Initialize NTP client
void initNTP() {
  timeClient.begin();
  timeClient.update();
}

// Get current timestamp as formatted string (HH:MM:SS)
String getTimestamp() {
  timeClient.update();
  return timeClient.getFormattedTime();
}