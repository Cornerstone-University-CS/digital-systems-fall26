/*
Prof. Nehmiya Shikur
EGR-226: Digital Sys and Computer ORG

Program: 31

Task: Send a number from Board A to Board B with ESP-NOW. Board A sends
  the number 2 every 10 seconds. Board B receives it and prints it on
  its Serial Monitor.
To run it : Put Board B's MAC address in reciever_mac, then upload this
  sketch to Board A. Upload the receiver sketch to Board B and open its
  Serial Monitor at 115200.
*/

#include <WiFi.h>
#include <esp_now.h>

esp_now_peer_info_t reciever_mac ={ {0xB0, 0xCB, 0xD8, 0xCD, 0x66, 0x40} };   // Contact card for Board B, with its MAC address already written on it

void setup()
{
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  esp_now_init();                                          // Start ESP-NOW (the WiFi radio must be on first)

  esp_now_add_peer(&reciever_mac);                         // Save Board B's contact card, so we are allowed to send to it

}

void loop()
{
  byte number = 2;
  esp_now_send(reciever_mac.peer_addr, &number, 1);        // Send 1 byte (the number) to the MAC on the card
  delay(10000);
}