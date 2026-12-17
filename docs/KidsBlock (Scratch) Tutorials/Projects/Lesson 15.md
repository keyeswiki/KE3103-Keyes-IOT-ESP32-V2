### Lesson 15: A World of Voice-Activated Fun

#### 15.1 Project Introduction

In the previous tutorials, you learned about how the SK6812 module, smart voice module, and passive buzzer work and how to use them.

In this project, the smart voice module controls the SK6812 RGB LED module and passive buzzer, enabling voice control of colorful lights and buzzer sounds, as well as music playback.


#### 15.2 Components

|![](media/esp32.png)|![](media/SU-03T-1.png)|![](media/SK6812RGB.png)|![](media/4p.png)|
|-|-|-|-|
|ESP32 Plus board *1|Smart voice module *1|SK6812 RGB LED *1|4P cable *1 |
|![](media/buzzer.png)|![](media/3p.png)|![](media/usb.png)| |
|Passive buzzer module *1|3P cable *2|USB cable *1| |

#### 15.3 Module Wiring Diagram

Control pins for the smart voice module, passive buzzer, and SK6812 RGB LED module:

|SK6812 RGB LED (S pin)|io26|
|-|-|
|Passive buzzer (S pin)|io25|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|

⚠️ **Important: The smart home has already been assembled. You do not need to disassemble and reassemble or rewire the smart voice module, passive buzzer, or SK6812 RGB LED module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt17.png)

#### 15.4 Example Code 


![](media/pjtx22.png)

#### 15.5 Experiment Results

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the code uploads successfully, power on the board and use the smart voice module to control the passive buzzer and SK6812 RGB LED.

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to activate it. The speaker will then play the response “How can I help you?”;

After waking the smart voice module, say a command such as “Play music” into the microphone. The speaker will play the corresponding response “I’ll play music for you,” and the buzzer will play music;

Say a command such as “Stop music” into the microphone. The speaker will play the corresponding response “I’ve stopped the music for you,” and the buzzer will stop playing music;

Say a command such as “Turn on the red light” into the microphone. The speaker will play the corresponding response “I’ve turned on the red light for you,” and the SK6812 LED will light up red;

Say a command such as “Turn off the red light” into the microphone. The speaker will play the corresponding response “I’ve turned off the red light for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the green light” into the microphone. The speaker will play the corresponding response “I’ve turned on the green light for you,” and the SK6812 LED will light up green;

Say a command such as “Turn off the green light” into the microphone. The speaker will play the corresponding response “I’ve turned off the green light for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the blue light” into the microphone. The speaker will play the corresponding response “I’ve turned on the blue light for you,” and the SK6812 LED will light up blue;

Say a command such as “Turn off the blue light” into the microphone. The speaker will play the corresponding response “I’ve turned off the blue light for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the colorful lights” into the microphone. The speaker will play the corresponding response “I’ve turned on the colorful lights for you,” and the SK6812 LED will light up in multiple colors;

Say a command such as “Turn off the colorful lights” into the microphone. The speaker will play the corresponding response “I’ve turned off the colorful lights for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the buzzer” or “Start the buzzer” into the microphone. The speaker will play the corresponding response “The buzzer is on,” and the buzzer will start sounding;

Say a command such as “Turn off the buzzer” or “Stop the buzzer” into the microphone. The speaker will play the corresponding response “The buzzer is off,” and the buzzer will stop sounding.

![](media/image-15.gif)
