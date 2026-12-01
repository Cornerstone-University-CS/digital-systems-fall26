/*
Prof. Nehmiya Shikur
EGR-226: Digital Sys and Computer ORG

Program: 34

Task: Two Way communication with a delivery confirmation, where the ESP32 can now send and receive data.
      Each board has a button and an LED. Pressing the button on one board turns the LED on the other
      board ON and OFF. After every send, the sender prints whether the message was delivered.
To run it : upload this same code to both boards. On each board, put the OTHER board's MAC address in
            other_board_mac_addr. Then unplug one board and press the button on the other to see
            "Delivery Failed!".
*/

#include <WiFi.h>
#include <esp_now.h>

//esp_now_peer_info_t other_board_mac_addr = {{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}};
esp_now_peer_info_t other_board_mac_addr = {{0xB0, 0xCB, 0xD8, 0xCE, 0x46, 0x18}};

int led_green = 23;
int button = 22;

bool is_on = false;

void message_reciever(const esp_now_recv_info_t * esp_now_info, const uint8_t *data, int data_len)
{
  digitalWrite(led_green, *data);
}

void message_status(const esp_now_send_info_t *tx_info, esp_now_send_status_t status)  // Runs automatically after every send, to report whether the message arrived.
{
  if(status == ESP_NOW_SEND_SUCCESS)
  {
    Serial.println("Message Delivered");
  }
  else
  {
    Serial.println("Delivery Failed!");
  }
}

void setup()
{
  Serial.begin(115200);
  pinMode(led_green, OUTPUT);
  pinMode(button, INPUT_PULLUP);

  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_add_peer(&other_board_mac_addr);

  esp_now_register_send_cb(message_status);       // After every send, run message_status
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
