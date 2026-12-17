### Lesson 16: Voice-Controlled Door and Window System

#### 16.1 Project Introduction

Voice-controlled doors and windows are a modern home-control system based on intelligent speech recognition technology. Voice commands can be used to open and close doors and windows, providing users with a more convenient and intelligent living experience.

Voice-controlled doors and windows represent an important direction in the development of smart homes. By combining traditional door and window controls with advanced speech recognition technology, the system not only makes life more convenient for users, but also lays the foundation for a truly intelligent home ecosystem. With ongoing advances in artificial intelligence, voice-controlled doors and windows will continue to improve in safety, intelligence, and user experience, becoming standard equipment in future smart buildings.

#### 16.2 Components

|![](media/esp32.png)|![](media/servo.png)|![](media/SU-03T-1.png)|
|-|-|-|
|ESP32 Plus mainboard *1|180-degree servo *2|Intelligent voice module *1|
|![](media/4p.png) |![](media/usb.png)|  |
|4P cable *1|USB cable *1|   |

#### 16.3 Module Wiring Diagram

Control pins for the intelligent voice module, window servo, and door servo:

|Window servo (orange-yellow wire pin)|io5|
|-|-|
|Door servo (orange-yellow wire pin)|io13|
|Intelligent voice module (TXD pin)|io16|
|Intelligent voice module (RXD pin)|io27|

⚠️ **Important: The smart home has already been assembled. You do not need to remove and reassemble or reconnect the intelligent voice module and servos. The wiring diagram is provided again here to help you write the code!**

![](media/pjt21.png)

#### 16.4 Experimental Code 

Use the intelligent voice module to control the opening and closing of the smart home's door and window.

```c++
/*
 * Project: voice_control_door_window
 * Description: The intelligent voice module controls 2 servos to simulate a voice-controlled door and window system
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/

// Import the required library files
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
  // Initialize the software serial port (connected to the voice module)
  mySerial.begin(9600);
  
  // Initialize the servos
  windowServo.attach(servoPin1);
  doorServo.attach(servoPin2);
  
  // Initial position: closed
  windowServo.write(windowCloseAngle);
  doorServo.write(doorCloseAngle);
  
  Serial.println("Voice-controlled door and window system started");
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
    Serial.println("The window is already open");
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
    Serial.println("The window is already closed");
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
    Serial.println("The door is already open");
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
    Serial.println("The door is already closed");
  }
}
```

#### 16.5 Experimental Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the code. Once the upload is complete, you can use the intelligent voice module to control the door and window.

Speak into the microphone on the intelligent voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it. The speaker will respond, “How can I help you?” You can then use the Serial Monitor to view the command parameters corresponding to the voice commands received by the module.

After waking the intelligent voice module, say “Open window” or “Open the window” into the microphone. The serial output will show the command parameter “57”, and the speaker will respond, “I have opened the window for you.”

Say “Close window” or “Close the window” into the microphone. The serial output will show the command parameter “58”, and the speaker will respond, “I have closed the window for you.”

Say “Open door” or “Open the door” into the microphone. The serial output will show the command parameter “59”, and the speaker will respond, “I have opened the door for you.”

Say “Close door” or “Close the door” into the microphone. The serial output will show the command parameter “60”, and the speaker will respond, “I have closed the door for you.”

![Img](../../media/image-16.gif)
