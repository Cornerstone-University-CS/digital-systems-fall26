/*
Prof. Nehmiya Shikur
EGR-226: Digital Sys and Computer ORG

Program: 36B

Task: Receive the struct from the other board and print each value on the
  Serial Monitor.
To run it : Upload and open the Serial Monitor at 115200.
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

BoardInfo recieved;

void message_reciever(const esp_now_recv_info_t * esp_now_info, const uint8_t *data, int data_len)
{
  memcpy(*recieved, data, sizeof(info));

  Serial.print("Id : ");
  Serial.println(recieved.board_id);
  Serial.print("Owner : ");
  Serial.println(recieved.owner);
  Serial.print("green_led : ");
  Serial.println(recieved.green_led);
  Serial.print("red_led : ");
  Serial.println(recieved.red_led);
  Serial.print("button : ");
  Serial.println(recieved.button);
}

void setup()
{
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(message_reciever);
}

void loop(){}
