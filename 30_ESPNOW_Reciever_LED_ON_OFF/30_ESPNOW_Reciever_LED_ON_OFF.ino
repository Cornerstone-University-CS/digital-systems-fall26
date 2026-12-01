/*
Prof. Nehmiya Shikur
EGR-226: Digital Sys and Computer ORG

Program: 30

Task: ESP-NOW receiver (Board B). Receives 1 or 0 from Board A and turns the LED on or off.
*/

#include <WiFi.h>                     
#include <esp_now.h>                  

int led = 16;                


// info: who sent the message (we don't use it here)
// data: the message itself, as bytes
// len: how many bytes arrived (we don't use it here)
void message_reciever(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  digitalWrite(led, data[0]);    // data[0] is the first byte: 1 = LED on (HIGH), 0 = LED off (LOW)
  Serial.println(data[0]);       // Show what was received on the Serial Monitor
}

void setup() {
  Serial.begin(115200);          
  pinMode(led, OUTPUT);          

  WiFi.mode(WIFI_STA);           
  esp_now_init();                

  esp_now_register_recv_cb(message_reciever);   // "When a message arrives, run onReceive" (cb = callback)
                                         // Same idea as server.on() in WiFi: link an event to a function
}

void loop() {}  