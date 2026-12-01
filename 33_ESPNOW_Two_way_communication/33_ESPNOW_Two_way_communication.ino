/*
Prof. Nehmiya Shikur
EGR-226: Digital Sys and Computer ORG

Program: 33

Task: Two Way communication, where the ESP32 can now send and recieve data.
*/

#include <WiFi.h>
#include <esp_now.h>

//esp_now_peer_info_t board_b_mac = {{0xF4, 0x2D, 0xC9, 0x89, 0xAF, 0x44}};
esp_now_peer_info_t other_board_mac_addr = {{0xB0, 0xCB, 0xD8, 0xCD, 0x66, 0x40}};

int led_green = 23;
int button = 22;

bool is_on = false;

void message_reciever(const esp_now_recv_info_t * esp_now_info, const uint8_t *data, int data_len)
{
  digitalWrite(led_green, *data);
}

void setup()
{
  Serial.begin(115200);
  pinMode(led_green, OUTPUT);
  pinMode(button, INPUT_PULLUP);

  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_add_peer(&other_board_mac_addr);

  esp_now_register_recv_cb(message_reciever);

}

void loop()
{
  byte state;
  if(digitalRead(button) == LOW)
  {
    if (is_on == false)
    {
      state = 1;
      is_on = true;
    }
    else
    {
      state = 0;
      is_on = false;
    }
    esp_now_send(other_board_mac_addr.peer_addr, &state, 1);
    Serial.println(state);
    delay(500);
  }

}
