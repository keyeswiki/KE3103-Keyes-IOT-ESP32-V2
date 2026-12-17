### Lesson 20: Voice-Controlled Smart Home System

#### 20.1 Project Introduction

After learning about a series of voice-control projects, can we use the smart voice module to control more sensor modules in a smart home? Of course we can. In this project, the ESP32 mainboard controls more sensor modules, while the smart voice module provides real-time voice updates on the smart home's temperature, humidity, rainfall, and more. It can also control an LED light for illumination, control the SK6812, open and close the door and window, control the motor module, play music, and more.

#### 20.2 Experimental Components

|![](media/esp32.png)|![](media/xht11.png)|![](media/yellow-led2.png)|![](media/SK6812RGB.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|XHT11 sensor *1|Yellow LED module *1|SK6812 RGB LED module *1|
|![](media/buzzer.png)|![](media/motor.png)|![](media/servo.png)|![](media/stem.png)|
|Passive buzzer*1|130 motor module *1|180-degree servo *2|Raindrop sensor *1|
|![](media/SU-03T-1.png)|![](media/4p.png)|![](media/fan2.png)|![](media/lcd2.png)|
|Smart voice module *1|4P cable *3|Fan blade *1|I2C LCD1602 module *1|
|![](media/3p.png)| ![](media/usb.png)| | |
|3P cable *5|USB cable*1 | | |

#### 20.3 Module Wiring Diagram

⚠️ **Important: The smart farm has already been assembled, so you do not need to remove and reassemble all the sensors and modules or redo the wiring. Since there are many sensors and modules, the wiring in the diagram would be too complex to clearly see the pin connections. Therefore, the table shows how the pins of each sensor and module connect to the corresponding pins on the ESP32 mainboard. This also makes it easier for you to write the code!**

|Sensor Module|Sensor Module Pins|Corresponding Connections on ESP32 Plus Mainboard|
|-|-|-|
|Passive buzzer|G/V/S|G/V/io25|
|Yellow LED module|G/V/S|G/V/io12|
|130 motor module|GND/VCC/IN+/IN-|G/V/io19/io18|
|Servo 1 for controlling the door|Brown wire/Red wire/Orange wire|G/V/io13|
|Servo 2 for controlling the window|Brown wire/Red wire/Orange wire|G/V/io5|
|XHT11 module|G/V/S|G/V/io17|
|SK6812 RGB LED module|G/V/S|G/V/io26|
|LCD1602 display module|GND/VCC/SDA/SCL|GND/V/SDA/SCL|
|Raindrop sensor module|G/V/S|G/V/io34|
|Smart voice module|G/V/TXD/RXD|G/V/io16/io27|

#### 20.4 Experimental Code


![](media/pjty27.png)

#### 20.5 Experimental Results

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the code. After the upload succeeds, the LCD1602 display shows “Voice Controll Smart Home”.

![](media/OPKJ11.jpg)

Speak into the microphone on the smart voice module and say the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it. The speaker will then play the response “How can I help you?”;

After waking the smart voice module, speak into the microphone and say a command such as “Turn on the desk lamp,” “Please turn on the light,” “Turn on the light,” “Switch on the light,” or “I’m home.” The speaker will play the corresponding response “I’ve turned on the lighting for you,” and the LED will turn on;

Say a command such as “Make it a little brighter” or “A little brighter” into the microphone. The speaker will play the corresponding response “The light has been brightened,” and the LED will get brighter;

Say a command such as “Make it a little dimmer” or “A little dimmer” into the microphone. The speaker will play the corresponding response “The light has been dimmed,” and the LED will get dimmer;

Say a command such as “Turn off the desk lamp,” “Please turn off the light,” “Turn off the light,” “I’m going to bed,” “Switch off the light,” or “I’m going out” into the microphone. The speaker will play the corresponding response “I’ve turned off the lighting for you,” and the LED will turn off;

Say a command such as “Turn on the fan,” “Please turn on the fan,” or “Turn on the fan” into the microphone. The speaker will play the corresponding response “I’ve turned on the fan for you,” and the fan will spin;

Say a command such as “Increase the fan speed” or “A little faster” into the microphone. The speaker will play the corresponding response “The fan speed has been increased,” and the fan will spin faster;

Say a command such as “Decrease the fan speed” or “A little slower” into the microphone. The speaker will play the corresponding response “The fan speed has been reduced,” and the fan will spin more slowly;

Say a command such as “Turn off the fan,” “Please turn off the fan,” “Switch off the fan,” or “Turn the fan off” into the microphone. The speaker will play the corresponding response “I’ve turned off the fan for you,” and the fan will stop;

Say a command such as “Play music” into the microphone. The speaker will play the corresponding response “I’ve started playing music for you,” and the buzzer will play music;

Say a command such as “Stop the music” into the microphone. The speaker will play the corresponding response “I’ve stopped the music for you,” and the buzzer will stop sounding;

Say a command such as “Turn on the red light” into the microphone. The speaker will play the corresponding response “I’ve turned on the red light for you,” and the SK6812 will light up red;

Say a command such as “Turn off the red light” into the microphone. The speaker will play the corresponding response “I’ve turned off the red light for you,” and the SK6812 will turn off;

Say a command such as “Turn on the blue light” into the microphone. The speaker will play the corresponding response “I’ve turned on the blue light for you,” and the SK6812 will light up blue;

Say a command such as “Turn off the blue light” into the microphone. The speaker will play the corresponding response “I’ve turned off the blue light for you,” and the SK6812 will turn off;

Say a command such as “Turn on the green light” into the microphone. The speaker will play the corresponding response “I’ve turned on the green light for you,” and the SK6812 will light up green;

Say a command such as “Turn off the green light” into the microphone. The speaker will play the corresponding response “I’ve turned off the green light for you,” and the SK6812 will turn off;

Say a command such as “Turn on the color lights” into the microphone. The speaker will play the corresponding response “I’ve turned on the color lights for you,” and the SK6812 will light up in color;

Say a command such as “Turn off the color lights” into the microphone. The speaker will play the corresponding response “I’ve turned off the color lights for you,” and the SK6812 will turn off;

Say a command such as “Open the window” into the microphone. The serial port will print the command parameter “57,” and the speaker will play the corresponding response “I’ve opened the window for you”; 

Say a command such as “Close the window” into the microphone. The serial port will print the command parameter “58,” and the speaker will play the corresponding response “I’ve closed the window for you”; 

Say a command such as “Open the door” into the microphone. The serial port will print the command parameter “59,” and the speaker will play the corresponding response “I’ve opened the door for you”; 

Say a command such as “Close the door” into the microphone. The serial port will print the command parameter “60,” and the speaker will play the corresponding response “I’ve closed the door for you”; 

Say a command such as “What is the current rainfall?” or “How much rain is there now?” into the microphone. The system will then announce “Reading the current rainfall for you” + “The current rainfall is” + “the rainfall percentage calculated from the raindrop sensor's analog value”; 

Say a command such as “What is the current temperature?” or “What is the temperature now?” into the microphone. The system will then announce “Reading the temperature for you” + “The current temperature is” + “the temperature value detected by the XHT11 temperature and humidity sensor” + “degrees”; 

Say a command such as “What is the current humidity?” or “What is the humidity now?” into the microphone. The system will then announce “Reading the humidity for you” + “The current humidity is” + “the humidity value detected by the XHT11 temperature and humidity sensor”.

![Img](../../media/image-20.gif)