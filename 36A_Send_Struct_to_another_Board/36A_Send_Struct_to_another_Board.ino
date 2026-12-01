/*
Prof. Nehmiya Shikur
EGR-226: Digital Sys and Computer ORG

Program: 36A

Task: Send a struct with information about your board to the other board
  every n seconds.
*/

#include <WiFi.h>
#include <esp_now.h>

struct BoardInfo        // This struct groups several info's of the ESP32 Board into one package
{
  int board_id;
  char owner[20];
  int green_led;
  int red_led;
  int button;
};

BoardInfo info = {1, "Nehmiya",23, 21, 22};

esp_now_peer_info_t other_board_mac_addr = {{0xB0, 0xCB, 0xD8, 0xCD, 0x66, 0x40}};

void message_status(const esp_now_send_info_t *tx_info, esp_now_send_status_t status)
{
  if(status == ESP_NOW_SEND_SUCCESS)
  {
    Serial.println("Message Delivered");
  }
  else
  {
    Serial.println("Delivery Failed");
  }
}

void setup()
{
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_add_peer(&other_board_mac_addr);

  esp_now_register_send_cb(message_status);
}

void loop()
{
  esp_now_send(other_board_mac_addr.peer_addr, (byte*)&info, sizeof(info));
  delay(20000);
}





