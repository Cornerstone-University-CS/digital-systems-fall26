/*
Prof. Nehmiya Shikur
EGR-226: Digital Sys and Computer ORG

Program: 32

Task: ESP-NOW sender (Board A). Sends 1 when the button is pressed and 0 when it is released.
*/

#include <WiFi.h>            
#include <esp_now.h>        


esp_now_peer_info_t reciever_mac = {0xB0, 0xCB, 0xD8, 0xCD, 0x66, 0x40};

int button = 22;              

void setup() {
  Serial.begin(115200);              
  pinMode(button, INPUT_PULLUP);     

  WiFi.mode(WIFI_STA);               // Turn on the WiFi radio, since ESP-NOW uses it
  esp_now_init();                    // Start ESP-NOW

  esp_now_add_peer(&reciever_mac);                   // Add the second board as a peer
}

bool is_on = false;
void loop() {
  byte state;                     // The message we will send: 1 or 0 (one byte)

  if (digitalRead(button) == LOW) 
  {
    if(is_on == false)
    {
      state = 1;
      is_on = true;
      delay(500);
    }
    else
    {
      state = 0;
      is_on = false;
      delay(500);
    } 

    Serial.println(state); 
    esp_now_send(reciever_mac.peer_addr, &state, 1);   // Send the message to board B. receiverMAC : where to send it (board B), &state : what to send (& gives the address of state, so ESP-NOW can read it), 1 : how many bytes to send          
  } 

                                 
}