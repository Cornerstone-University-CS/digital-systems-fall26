/*
Prof. Nehmiya Shikur
EGR-226: Digital Sys and Computer ORG

Program: 39B (Final Project) - Monitoring Unit (Board B)

Task: The Monitoring Unit receives a status report from the Door Unit (Board A) after every wrong
 attempt and prints the number of wrong attempts on the Serial Monitor. After 3 wrong attempts in a row,
 the alert is on: the red LED keeps blinking and a message is printed on the Serial Monitor. The alert can
 be turned off in two ways: by pressing the button connected to pin 22, or from a phone over Bluetooth (BLE) by writing "off".
 Turning it off sends a reset back to the Door Unit, which unlocks the door.

How it works: The Door Unit sends a struct (DoorStatus) that holds the number of wrong attempts and whether
 the alert is on, using board to board communication (ESP-NOW). message_reciever() copies the received bytes
 into door_status and also updates the BLE characteristic, so the phone can read the alert status.
 loop() checks the button and the value the phone wrote. When the alert is turned off, it sets the
 struct back to 0 wrong attempts and no alert, and sends it back to the Door Unit with esp_now_send().

To run it : Put the Door Unit's MAC address in other_board_mac_addr. On your phone, open nRF Connect,
 connect to "Monitoring Unit", read the characteristic to see the alert status, and write off (as UTF8 text)
 to turn the alert off.

Note: The Monitoring Unit must join the same WiFi network as the Door Unit, so that both boards are on
 the same WiFi channel.
*/


#include <WiFi.h>
#include <esp_now.h>
#include <BLEDevice.h>

BLEDevice ble;

struct DoorStatus
{
  int wrong_attempts;
  bool alert;
};

DoorStatus door_status;

esp_now_peer_info_t other_board_mac_addr = {{0xF4, 0x2D, 0xC9, 0x89, 0xAF, 0x44}};

// BLE variables
char* Service_UUID = "611dcd72-4e8a-42d7-a71c-ebaebec1c512";
char* Char_UUID = "611dcd73-4e8a-42d7-a71c-ebaebec1c512";
BLECharacteristic* charac; 

int ledpin = 21;
int button = 22;

void message_reciever(const esp_now_recv_info_t * esp_now_info, const uint8_t *data, int data_len)
{
  memcpy(&door_status, data, sizeof(door_status));

  Serial.print("Wrong attempts : ");
  Serial.println(door_status.wrong_attempts);

  if(door_status.alert == true)
  {
    Serial.println("Door Alert enabled, Please take an action!");
    charac->setValue("Door Alert enabled, please type 'off' to disable it"); 
  }
  else
  {
    charac->setValue("There is no alert"); 
  }
}

void message_status(const esp_now_send_info_t *tx_info, esp_now_send_status_t status)
{
  if(status == ESP_NOW_SEND_SUCCESS)
  {
    Serial.println("Reset Delivered to the Door Unit");
  }
  else
  {
    Serial.println("Reset Failed");
  }
}

void setup()
{
  Serial.begin(115200);
  pinMode(ledpin, OUTPUT);
  pinMode(button, INPUT_PULLUP);

  WiFi.mode(WIFI_STA);
  WiFi.begin("Nehmiya", "Nehmiya1");
  while(WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  esp_now_init();
  esp_now_add_peer(&other_board_mac_addr);

  esp_now_register_send_cb(message_status);
  esp_now_register_recv_cb(message_reciever);

  // BLE
  ble.init("Monitoring Unit");

  BLEServer* server = ble.createServer();
  BLEService* service = server->createService(Service_UUID);
  charac = service->createCharacteristic(Char_UUID, BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);  // phone can read and write it

  charac->setValue("Alert Status");
  service->start();
  ble.startAdvertising();
}

void loop()
{
  String state = charac->getValue();

  if(door_status.alert == true)
  {
    digitalWrite(ledpin, HIGH);     // The digitalWrite() function takes 2 parameters: the pin number and the value you want to write to that pin (HIGH or LOW).
    delay(200);                    // The delay() function makes the program execution stop for n milliseconds.
    digitalWrite(ledpin, LOW); 
    delay(200); 
  }
  if(digitalRead(button) == LOW || state == "off")
  {
    door_status.wrong_attempts = 0;
    door_status.alert = false;

    charac->setValue("Alert turned Off");

    esp_now_send(other_board_mac_addr.peer_addr, (byte*)&door_status, sizeof(door_status));
    delay(500);
  }
}