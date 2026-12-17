/*
 * Project: voice_control_door_window
 * Description: An intelligent voice module controls 2 servos to simulate a voice-controlled door and window system
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/

// Import the required libraries
#include <SoftwareSerial.h>
#include <ESP32Servo.h>

// Define pin constants
const int RX_PIN = 27;    // GPIO27 is the RX pin
const int TX_PIN = 16;    // GPIO16 is the TX pin
const int servoPin1 = 5;  // Define the pin for the window servo: GPIO5
const int servoPin2 = 13; // Define the pin for the door servo: GPIO13
Servo windowServo;  // Window servo
Servo doorServo;    // Door servo

SoftwareSerial mySerial(RX_PIN, TX_PIN); // Define software serial pins (RX, TX)

// Servo angle parameters
int windowOpenAngle = 100;   // Window opening angle
int windowCloseAngle = 0;   // Window closing angle
int doorOpenAngle = 175;     // Door opening angle
int doorCloseAngle = 0;     // Door closing angle

// State variables
bool windowState = false;   // Window state: false-closed, true-open
bool doorState = false;     // Door state: false-closed, true-open

void setup() {
  // Initialize the hardware serial port (for debugging)
  Serial.begin(9600);  
  // Initialize the software serial port (connect to the voice module)
  mySerial.begin(9600);
  
  // Initialize the servos
  windowServo.attach(servoPin1);
  doorServo.attach(servoPin2);
  
  // Initial position: closed
  windowServo.write(windowCloseAngle);
  doorServo.write(doorCloseAngle);
  
  Serial.println("Intelligent voice-controlled door and window system started");
  Serial.println("Waiting for voice commands...");
  Serial.println("Available commands: open window, close window, open door, close door");
}

void loop() {
  // Check whether the voice module has data
  if (mySerial.available() > 0) {
    int yuyin = mySerial.read();
    
    Serial.print("Received voice command: ");
    Serial.println(yuyin);
    
    // Process the voice command
    processVoiceCommand(yuyin);
  }
  
  delay(100); // Brief delay to reduce CPU usage
}

// Voice command processing function
void processVoiceCommand(int yuyin) {
  if (yuyin == 57) {
    openWindow();
  } 
  else if (yuyin == 58) {
    closeWindow();
  } 
  else if (yuyin == 59) {
    openDoor();
  } 
  else if (yuyin == 60) {
    closeDoor();
  }
  else {
    Serial.println("Unknown command. Please try again.");
  }
}

// Open the window
void openWindow() {
  if (!windowState) {
    windowServo.write(windowOpenAngle);
    delay(1000);
    windowState = true;
    Serial.println("Window opened");
  } else {
    Serial.println("Window is already open");
  }
}

// Close the window
void closeWindow() {
  if (windowState) {
    windowServo.write(windowCloseAngle);
    delay(1000);
    windowState = false;
    Serial.println("Window closed");
  } else {
    Serial.println("Window is already closed");
  }
}

// Open the door
void openDoor() {
  if (!doorState) {
    doorServo.write(doorOpenAngle);
    delay(1000);
    doorState = true;
    Serial.println("Door opened");
  } else {
    Serial.println("Door is already open");
  }
}

// Close the door
void closeDoor() {
  if (doorState) {
    doorServo.write(doorCloseAngle);
    delay(1000);
    doorState = false;
    Serial.println("Door closed");
  } else {
    Serial.println("Door is already closed");
  }
}
