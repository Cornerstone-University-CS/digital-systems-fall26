/*
Prof. Nehmiya Shikur
EGR-226: Digital Sys and Computer ORG

Program: 29

Task: Print the ESP32's MAC address. The first board (Board A) needs this address to know where to send its messages.
*/

#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);                 // turn on the WiFi radio (needed to read the MAC)
  delay(500);                          // give the radio a moment to start
  Serial.println(WiFi.macAddress());   // print this board's MAC address
}

void loop() {}