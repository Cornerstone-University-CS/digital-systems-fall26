/*
Prof. Nehmiya Shikur
EGR-226: Digital Sys and Computer ORG

Program: 19  (Project 1)

Task: The user has to type in the password and press the button. But unlike the previous examples (program 10), to connect the ESP32 to a web browser
 we are now using the WiFi (Station Mode connection) capabilities of the ESP32, which enables us to use the Serial Monitor. So now,
 if the AI model detects the user's face and the entered password is correct (we are also able to see the keys the user types),
 the green LED turns on for 5 seconds and a "Welcome Home" text will be displayed on the Serial Monitor. If the user's face is not detected
 or the entered password is incorrect, the red LED and the buzzer turn on for 5 seconds, together with an "Incorrect password" output on the Serial Monitor.

How it works: The face detection model in face.html (running in Chrome on the laptop) looks at the camera and calculates how sure it is 
that it sees a face (class 1) or no face (class 2). Then face.html sends these values to the ESP32 over WiFi as a 
web request, for example http://192.168.1.50/predictions?class1=0.97&class2=0.03. On the ESP32, server.handleClient() in loop() sees the request, 
sees the label /predict, and runs handlePredict() handler function, which saves the values in class1 and class2 and replies "OK" to face.html. 
The loop() also keeps reading the keypad. When the button is pressed, it checks the password and the latest saved class1 value to decide whether to open the door.

Note: The ESP32 and the laptop must be on the same WiFi network for the program to work.
*/

#include <Keypad.h>                              // This library takes care of pulling all the different rows and columns and, takes care of switch debouncing
#include <vector>                                // This to store the password the user inputs and the correct password initialized in our program


#include <WiFi.h>                               // Loads the ESP32 WiFi library.
#include <WebServer.h>                          // Loads the web server library, which lets the ESP32 receive and answer web requests from a browser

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


void handlePredict() {                                      // Runs every time face.html sends a prediction to /predict
  class1 = server.arg("class1").toFloat();                      // Read "class1" from the address and turn it into a number
  class2 = server.arg("class2").toFloat();                      // Read "class2" from the address and turn it into a number
  server.sendHeader("Access-Control-Allow-Origin", "*");        // Allow the web page to read the reply
  server.send(200, "text/plain", "OK");                         // Reply "OK" (200 means success)
}
//

void setup() {

  Serial.begin(9600); 

  WiFi.begin(wifi_ssid, wifi_password);
  while(WiFi.status() != WL_CONNECTED)                
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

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

    if(password == password_input && class1 > prediction_threshold)
    {
      Serial.println(" ------- Welcome Home --------");
      digitalWrite(led_green, HIGH);
      delay(5000);
      digitalWrite(led_green, LOW);
      password_input.clear();
    }
    else
    {
      Serial.println(" !! Incorrect password !! ");
      digitalWrite(led_red, HIGH);
      analogWrite(buzzer, 50);    // Turns ON the Buzzer
      delay(5000);
      digitalWrite(led_red, LOW);
      analogWrite(buzzer, 255);   // Turns OFF the Buzzer
      password_input.clear();

    }
  }
  

}

