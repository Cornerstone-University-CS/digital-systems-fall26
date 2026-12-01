/*
Prof. Nehmiya Shikur
EGR-226: Digital Sys and Computer ORG

Program: 35

Task: Make a struct that holds information about your board, and print
  each value on the Serial Monitor.
*/

struct BoardInfo        // This struct groups several info's of the ESP32 Board into one package
{
  int board_id;
  char owner[20];
  int green_led;
  int red_led;
  int button;
};

BoardInfo info = {1, "Nehmiya",23, 21, 22};

void setup()
{
  Serial.begin(115200);

  Serial.print("id : ");
  Serial.println(info.board_id);

  Serial.print("Owner : ");
  Serial.println(info.owner);

  Serial.print("green led : ");
  Serial.println(info.green_led);

  Serial.print("red led : ");
  Serial.println(info.red_led);

  Serial.print("Button : ");
  Serial.println(info.button);
}

void loop(){}
