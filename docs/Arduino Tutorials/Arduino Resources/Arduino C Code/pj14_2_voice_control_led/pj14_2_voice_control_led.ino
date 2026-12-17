/*
 * Project: voice-control-led
 * Description: The smart voice module controls an LED to simulate a smart lighting system
 * Compile IDE：ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/

// Import the required libraries
#include <SoftwareSerial.h>

// Define pin constants
const int RX_PIN = 27; // GPIO27 is the RX pin
const int TX_PIN = 16; // GPIO16 is the TX pin
const int LED_PIN = 12; // Define the LED GPIO pin

SoftwareSerial mySerial(RX_PIN, TX_PIN); // Define the software serial pins (RX, TX)

// LED brightness levels
const int LED_OFF = 0;
const int LED_DIM = 50;
const int LED_MEDIUM = 150;
const int LED_BRIGHT = 255;

void setup() {
  Serial.begin(9600); // Hardware serial (for communication with the computer)
  mySerial.begin(9600); // Software serial (for communication with peripherals)
  pinMode(LED_PIN, OUTPUT); // Set the LED pin to output mode
}

void loop() { 
  if (mySerial.available()) { // Receive data from the voice control module peripheral
    int yuyin = mySerial.read(); // Assign the received peripheral data   
    switch(yuyin) { // Perform the check
      case 1: analogWrite(LED_PIN, LED_MEDIUM); break; // Received data is 1: turn on the light at brightness 150
      case 2: analogWrite(LED_PIN, LED_OFF); break; // Received data is 2: turn off the light
      case 3: analogWrite(LED_PIN, LED_BRIGHT); break; // Received data is 3: set the light to maximum brightness
      case 4: analogWrite(LED_PIN, LED_DIM); break; // Received data is 4: set the light to dim brightness
      default: break;
    }
    mySerial.println(yuyin);
    Serial.println(yuyin);
  }
}