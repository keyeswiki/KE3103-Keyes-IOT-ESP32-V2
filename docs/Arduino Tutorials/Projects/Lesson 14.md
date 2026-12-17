### Lesson 14: Voice-Controlled Lighting System

#### 14.1 Project Introduction

This tutorial first explains in detail how the smart voice module works, its pin functions, how to connect the circuit, and how to control it using a microcontroller such as the ESP32. You will then use the smart voice module to control an LED, implementing voice control of the LED's on/off state and brightness.

#### 14.2 Module Information

![](media/SU-03T.png)

**Smart Voice Module:** Voice recognition uses the MUS516P6 offline voice recognition chip. This chip uses a 32-bit RSIC architecture core and includes a DSP instruction set designed for signal processing and voice recognition, an FPU for floating-point operations, and an FFT accelerator. The smart voice module communicates with the host via serial communication and supports up to 150 voice commands. Voice commands and firmware can be customized on the user platform; command phrases can be changed freely, and development is simple and requires no coding. The module includes a firmware download chip, so firmware can be downloaded using only a data cable. It supports voice volume adjustment and wake-word training, with sensitive recognition and high accuracy.


**Technical Specifications:**

- Operating voltage: 3.3V~5.5V
- Load: LDO output 3.3V; external load must not exceed 150MA
- Power supply and standby current: 500MA/60MA
- Hardware: 10 IO pins / 1 UART (serial port) / 5 ADCs / 2 PWMs / 1 I2S / 1 SPI / 1 I2C
- Audio output: 1 MONO amplifier output interface
- Voice commands: 70 (supports up to 150)
- FLASH: 2M
- Speaker power: 8 ohms, 1W
- Supported languages: Default firmware supports Chinese (English firmware can also be generated)
- Operating temperature: 0~80℃
- Dimensions: 47.73mm*23.93mm
- Weight: 8.96g

#### 14.3 Importing Firmware

⚠️ **Important:** The default voice firmware is already installed on the smart voice module when it leaves the factory, so you do not need to install it again. If the voice firmware has been lost or you want to install your own voice firmware, follow the instructions at [Voice Firmware Creation Guide](https://www.keyesrobot.cn/projects/KE4084/zh-cn/latest/).

⚠️ **Important:** The voice firmware we provide includes default voice command phrases and spoken responses. For details, see [Default Voice Firmware](https://www.keyesrobot.cn/projects/KE4084/zh-cn/latest/), where you can view some default voice command phrases, spoken responses, and other content. Please review it carefully.

#### 14.4 Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/SU-03T-1.png)|
|-|-|-|
|ESP32 Plus mainboard *1|Yellow LED module *1|Smart voice module *1|
|![](media/3p.png)|![](media/4p.png) |![](media/usb.png)|
|3P cable *1|4P cable *1|USB cable *1|

#### 14.5 Wiring Diagram

Control pins for the smart voice module and yellow LED module:

|Yellow LED (S pin)|io12|
|-|-|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|

⚠️ **Important: The smart home system is already assembled. You do not need to remove and reassemble or reconnect the smart voice module and yellow LED module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt16.png)

#### 14.6 Voice Command Experiment Code 1

⚠️ **Important:** Add the library file before uploading the code. It is named `EspSoftwareSerial.zip` and is located in the `Arduino_Library_Files` folder.

Wake up the smart voice module, read voice command phrases, and play spoken responses


```c++
/*
 * Project : voice-command
 * Description : Read the corresponding commands using the voice control module
 * Compile IDE: ARDUINO IDE
 * Author : http//www.keyes-robot.com
*/

// Import the required library files
#include <SoftwareSerial.h>

// Define pin constants
const int RX_PIN = 27; // GPIO27 pin is RX
const int TX_PIN = 16; // GPIO16 pin is TX

SoftwareSerial mySerial(RX_PIN, TX_PIN); // Define software serial pins (RX, TX)

void setup() {
  Serial.begin(9600); // Hardware serial (communication with the computer)
  mySerial.begin(9600); // Software serial (communication with peripherals)
  Serial.println("System initialized");
}

void loop() {
  if (mySerial.available()) { // Receive peripheral data (command parameter) from the voice control module
    int yuyin = mySerial.read(); // Assign the received peripheral data (command parameter)      
    mySerial.println(yuyin); // Print the received peripheral data (command parameter) to the software serial port
    Serial.println(yuyin); // Print the received peripheral data (command parameter) to the hardware serial port
  }
}
```

#### 14.7 Experiment Results 1

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the code. After the code uploads successfully, set the serial baud rate to 9600.

![](media/WASZ2.jpg)

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it. The speaker will play the response “How can I help you?” You can then view the command parameters corresponding to the voice commands received by the smart voice module in the serial monitor.

After waking the smart voice module, say one of the command phrases “Turn on the desk lamp,” “Please turn on the light,” “Turn on the light,” “Switch on the light,” or “I'm home” into the microphone. The serial monitor will print the command parameter “1,” and the speaker will play the corresponding response “The lights are now on for you.”;

Say one of the command phrases “Turn off the desk lamp,” “Please turn off the light,” “Turn off the light,” “I'm going to bed,” “Switch off the light,” or “I'm going out” into the microphone. The serial monitor will print the command parameter “2,” and the speaker will play the corresponding response “The lights are now off for you.”

Say “Make it brighter” or “Brighter” into the microphone. The serial monitor will print the command parameter “3,” and the speaker will play the corresponding response “The lights have been brightened.”;

Say “Make it dimmer” or “Dimmer” into the microphone on the smart voice module. The serial monitor will print the command parameter “4,” and the speaker will play the corresponding response “The lights have been dimmed.”;

The remaining commands are not listed here one by one. See the voice command phrases and spoken response instructions below for their corresponding command parameters and message numbers:

For the default voice command phrases, spoken responses, and other details, see: [Default Voice Firmware](https://www.keyesrobot.cn/projects/KE4084/zh-cn/latest/)

![](media/voice-value.png)

#### 14.8 Voice-Controlled Lighting System Experiment Code 2

```c++
/*
 * Project: voice-control-led
 * Description: Use the smart voice module to control an LED and simulate a smart lighting system
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/

// Import the required library files
#include <SoftwareSerial.h>

// Define pin constants
const int RX_PIN = 27; // GPIO27 pin is RX
const int TX_PIN = 16; // GPIO16 pin is TX
const int LED_PIN = 12; // Define the LED GPIO pin

SoftwareSerial mySerial(RX_PIN, TX_PIN); // Define software serial pins (RX, TX)

// LED brightness levels
const int LED_OFF = 0;
const int LED_DIM = 50;
const int LED_MEDIUM = 150;
const int LED_BRIGHT = 255;

void setup() {
  Serial.begin(9600); // Hardware serial (communication with the computer)
  mySerial.begin(9600); // Software serial (communication with peripherals)
  pinMode(LED_PIN, OUTPUT); // Set the LED pin as an output
}

void loop() { 
  if (mySerial.available()) { // Receive peripheral data from the voice control module
    int yuyin = mySerial.read(); // Assign the received peripheral data   
    switch(yuyin) { // Evaluate the value
      case 1: analogWrite(LED_PIN, LED_MEDIUM); break; // If the received data is 1, turn on the light at brightness level 150
      case 2: analogWrite(LED_PIN, LED_OFF); break; // If the received data is 2, turn off the light
      case 3: analogWrite(LED_PIN, LED_BRIGHT); break; // If the received data is 3, set the light to maximum brightness
      case 4: analogWrite(LED_PIN, LED_DIM); break; // If the received data is 4, set the light to dim brightness
      default: break;
    }
    mySerial.println(yuyin);
    Serial.println(yuyin);
  }
}
```

#### 14.9 Experiment Results 2

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the code. After the code uploads successfully, control the LED using the smart voice module.

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it. The speaker will play the response “How can I help you?”;

After waking the smart voice module, say one of the command phrases “Turn on the desk lamp,” “Please turn on the light,” “Turn on the light,” “Switch on the light,” or “I'm home” into the microphone. The speaker will play the corresponding response “The lights are now on for you,” and the LED will turn on;

Say “Make it brighter” or “Brighter” into the microphone. The speaker will play the corresponding response “The lights have been brightened,” and the LED will get brighter;

Say “Make it dimmer” or “Dimmer” into the microphone. The speaker will play the corresponding response “The lights have been dimmed,” and the LED will get dimmer;

Say one of the command phrases “Turn off the desk lamp,” “Please turn off the light,” “Turn off the light,” “I'm going to bed,” “Switch off the light,” or “I'm going out” into the microphone. The speaker will play the corresponding response “The lights are now off for you,” and the LED will turn off.

![Img](../../media/image-14.gif)

#### 14.10 Code Explanation

(1). By calling the software serial library `SoftwareSerial.h`, you can easily use software serial to drive the smart voice module. SoftwareSerial is a software-emulated serial communication library provided by the Arduino platform. It uses programming to emulate serial communication pins on digital pins, allowing communication with multiple devices when there are not enough hardware serial ports, but it can listen to only one port at a time.

```c++                  
#include <SoftwareSerial.h>
```

- Core functions and limitations

    - Basic use: The SoftwareSerial library lets you use any digital pins on an Arduino board as software serial RX (receive) and TX (transmit) pins, solving the problem of having too few hardware serial ports.
    
    - Key limitations:
        Only one SoftwareSerial instance can listen at a time; use the listen() function to switch between instances.
        It does not support simultaneous data transmission and reception, and compatible pins differ across boards (such as UNO, Mega, and ESP32).
        A baud rate no higher than 57600bps is recommended for stability.

- How to use

    - Initialization: Include the header file #include <SoftwareSerial.h> and specify the RX/TX pins using the constructor (for example, SoftwareSerial mySerial(27, 16).
    
    - Common functions:
        - begin() sets the baud rate; read()/write() read and write data; print()/println() format output.
        - isListening() checks the listening status, and overflow() detects buffer overflow.

- Solutions for communication with multiple devices

    - Switch listening ports by calling listen() dynamically to time-share multiple software serial ports (be aware of the risk of data loss). For example:

```c++
portOne.listen(); // Listen on the first port
delay(10); // Receive data briefly
portTwo.listen(); // Switch to the second port
```

For more details, see the official link: [SoftwareSerial Library | Arduino Documentation](https://docs.arduino.cc/learn/built-in-libraries/software-serial/?queryID=f43d3e5f9455c28430e512244d0319f0)

(2). Define the software serial pins for the smart voice module.

```c++
const int RX_PIN = 27; // GPIO27 pin is RX
const int TX_PIN = 16; // GPIO16 pin is TX

SoftwareSerial mySerial(RX_PIN, TX_PIN); // Define software serial pins (RX, TX)
```

(3). Define the hardware serial port (for communication with the computer) and the software serial port (for communication with peripherals, such as the smart voice module).

```c++
Serial.begin(9600); // Hardware serial (communication with the computer)
mySerial.begin(9600); // Software serial (communication with peripherals)
```

(4). Receive peripheral data from the smart voice module, assign the received data to a variable, and then print the corresponding command data through the software and hardware serial ports.

```c++
void loop() {
  if (mySerial.available()) { // Receive peripheral data from the smart voice module
    int command = mySerial.read(); // Assign the received peripheral data
    mySerial.println(command);
    Serial.println(command);
  }
}
```

