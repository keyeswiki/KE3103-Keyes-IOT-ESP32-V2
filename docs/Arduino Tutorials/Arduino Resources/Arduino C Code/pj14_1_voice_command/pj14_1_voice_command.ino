/*
 * Project : voice-command
 * Description : Read corresponding commands through the voice control module
 * Compile IDE：ARDUINO IDE
 * Author : http//www.keyes-robot.com
*/

//Import related library files
#include <SoftwareSerial.h>

// Define pin constants
const int RX_PIN = 27; // GPIO27 is the RX pin
const int TX_PIN = 16; // GPIO16 is the TX pin

SoftwareSerial mySerial(RX_PIN, TX_PIN); // Define software serial pins (RX, TX)

void setup() {
  Serial.begin(9600); // Hardware serial (communicates with the computer)
  mySerial.begin(9600); // Software serial (communicates with peripherals)
  Serial.println("System initialized");
}

void loop() {
  if (mySerial.available()) { // Receive peripheral data (command parameters) from the voice control module
    int yuyin = mySerial.read(); // Assign the received peripheral data (command parameters) to a variable      
    mySerial.println(yuyin); // Print the received peripheral data (command parameters) to the software serial port
    Serial.println(yuyin); // Print the received peripheral data (command parameters) to the hardware serial port
  }
}