/*
Prof. Nehmiya Shikur
EGR-226: Digital Sys and Computer ORG

Program: 39A (Final Project) - Door Unit (Board A)

Task: The user types the password on the keypad and presses the button. If the AI model detects
 the user's face and the password is correct, the green LED turns on for 5 seconds and "Welcome Home"
 is displayed on the Serial Monitor. If the face is not detected or the password is wrong, the red LED
 and the buzzer turn on for 2 seconds and the number of wrong attempts is printed on the Serial Monitor.
  After 3 wrong attempts in a row, the door is locked: the red LED stays on and no one can get in, even with the
 correct password and face, until the Monitoring Unit (Board B) sends a reset.

How it works: face.html sends the face predictions to the ESP32 over WiFi (Station mode), for example
 http://172.20.10.10/predictions?class1=0.97&class2=0.03, and handlePredict() saves them in class1 and
 class2. After every wrong attempt, the Door Unit sends a status report to the Monitoring Unit using
 board to board communication (ESP-NOW). The report is a struct (DoorStatus) that holds the number of
 wrong attempts and whether the alert is on. When the Monitoring Unit sends back a reset, message_receiver()
 copies it into the same struct (wrong attempts = 0, alert = false), which unlocks the door and turns the
 red LED off.

Note: The ESP32, the laptop running face.html and the Monitoring Unit must all be on the same WiFi network,
 so that both boards are on the same WiFi channel. other_board_mac_addr must hold the Monitoring Unit's
 MAC address.
*/

#include <Keypad.h>                              // This library takes care of pulling all the different rows and columns and, takes care of switch debouncing
#include <vector>                                // This to store the password the user inputs and the correct password initialized in our program


#include <WiFi.h>                               // Loads the ESP32 WiFi library.
#include <WebServer.h>                          // Loads the web server library, which lets the ESP32 receive and answer web requests from a browser
#include <esp_now.h>


struct DoorStatus
{
  int wrong_attempts;
  bool alert;
};

DoorStatus door = {0, false};

esp_now_peer_info_t other_board_mac_addr = {{0xCC, 0xDB, 0xA7, 0x64, 0x29, 0xF0}};


WebServer server(80);                           // Creates a web server with port 80
const char* wifi_ssid = "Nehmiya";              // The WiFi username we are connecting to
const char* wifi_password = "Nehmiya1";         // The WiFi password


const byte Rows = 4;
const byte Columns = 3;

int led_green = 23;
int led_red = 21;

int button = 22;
int buzzer = 15;   

float class1;
float class2;
float prediction_threshold = 0.8;                 // The Ai model should be atleast 80 percent sure

std::vector<char> password = {'1','2','3'};
std::vector<char> password_input;

char keys [Rows][Columns] = {                     // This defines the keys in the keypad
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};
byte rowPins[Rows] = {18, 5, 17, 16};             //The Row pins that are connected to our ESP32
byte colPins[Columns] = {4, 0, 2};                // The Column pins that are connected ...

Keypad customkeypad = Keypad( makeKeymap(keys), rowPins, colPins, Rows, Columns);  // Object of the Keypad class we imported above


void message_receiver(const esp_now_recv_info_t * esp_now_info, const uint8_t *data, int data_len)
{
  memcpy(&door, data, sizeof(door));

  Serial.println("The Monitoring Unit has taken an action! Please try again with the correct password");
}

// The handler function that is responsible for receiving the prediction values form the face.html file
void handlePredict() {                                      // Runs every time face.html sends a prediction to /predict
  class1 = server.arg("class1").toFloat();                      // Read "class1" from the address and turn it into a number
  class2 = server.arg("class2").toFloat();                      // Read "class2" from the address and turn it into a number
  server.sendHeader("Access-Control-Allow-Origin", "*");        // Allow the web page to read the reply
  server.send(200, "text/plain", "OK");                         // Reply "OK" (200 means success)
}
//

void setup() {

  Serial.begin(9600); 

  WiFi.mode(WIFI_STA);                      // (Baord to Board communication) This turns on the radio
  WiFi.begin(wifi_ssid, wifi_password);     // Joins the network
  while(WiFi.status() != WL_CONNECTED)                
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  esp_now_init();                             // start ESP-NOW 
  esp_now_add_peer(&other_board_mac_addr);

  esp_now_register_recv_cb(message_receiver);


  server.on("/predictions", handlePredict);                 // run handlePredict when a message arrives at /predict
  server.begin();                                       // Start the web server
  
  pinMode(button, INPUT_PULLUP);
  pinMode(led_green, OUTPUT);
  pinMode(led_red, OUTPUT);
  pinMode(buzzer, OUTPUT);
  analogWrite(buzzer, 255);                             // Turns OFF the Buzzer because it beeps during start 
                                           
} 

void loop() {

  server.handleClient();                          // Check for new messages; runs handlePredict if one arrived

  char customkey = customkeypad.getKey();

  if(customkey)                                   // Checks if the user is typing on the keypad
  {
    password_input.push_back(customkey);
    Serial.println(customkey);
  }

  if(digitalRead(button) == LOW)                  // Checks if the submit button is pressed
  {

    if(password == password_input && class1 > prediction_threshold && door.wrong_attempts < 3)
    {
      Serial.println(" ------- Welcome Home --------");
      door.wrong_attempts = 0; 
      door.alert = false;
      digitalWrite(led_green, HIGH);
      delay(5000);
      digitalWrite(led_green, LOW);
      password_input.clear();

      esp_now_send(other_board_mac_addr.peer_addr, (byte*)&door, sizeof(door));
    }
    else
    {
      Serial.println(" !! Incorrect password !! ");
      digitalWrite(led_red, HIGH);
      analogWrite(buzzer, 50);    // Turns ON the Buzzer
      delay(2000);
      digitalWrite(led_red, LOW);
      analogWrite(buzzer, 255);   // Turns OFF the Buzzer
      password_input.clear();

      door.wrong_attempts+=1;
      Serial.print("Wrong Attempt : ");
      Serial.println(door.wrong_attempts);

      if(door.wrong_attempts >= 3)
      {
        door.alert = true;
        Serial.println("Information sent to the Monitoring Unit");
      }
      esp_now_send(other_board_mac_addr.peer_addr, (byte*)&door, sizeof(door));
      delay(500);

    }
  }

  if(door.wrong_attempts >= 3)
  {
    digitalWrite(led_red, HIGH);
  }
  else
  {
    digitalWrite(led_red, LOW);
  }
  
}