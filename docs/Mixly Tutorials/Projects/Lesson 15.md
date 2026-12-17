### Lesson 15: A Voice-Controlled World of Lights and Sound

#### 15.1 Project Introduction

In previous tutorials, you learned about the operating principles and applications of the SK6812 module, smart voice module, and passive buzzer.

In this project, the smart voice module controls the SK6812 RGB LED module and passive buzzer, enabling voice control of colorful lighting and buzzer sounds, as well as music playback.


#### 15.2 Experimental Components

|![](media/esp32.png)|![](media/SU-03T-1.png)|![](media/SK6812RGB.png)|![](media/4p.png)|
|-|-|-|-|
|ESP32 Plus Mainboard *1|Smart Voice Module *1|SK6812 RGB LED *1|4P Cable *1 |
|![](media/buzzer.png)|![](media/3p.png)|![](media/usb.png)| |
|Passive Buzzer Module *1|3P Cable *2|USB Cable *1| |

#### 15.3 Module Wiring Diagram

Control pins for the smart voice module, passive buzzer, and SK6812 RGB LED module:

|SK6812 RGB LED (S pin)|io26|
|-|-|
|Passive buzzer (S pin)|io25|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|

⚠️ **Important: The smart home setup has already been assembled. You do not need to disassemble and reassemble or rewire the smart voice module, passive buzzer, and SK6812 RGB LED module. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt17.png)

#### 15.4 Experimental Code


![](media/pjty22.png)

#### 15.5 Experiment Results

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and appropriate serial port (COMxx), then click the button![](media/upload2.png) to upload the code. After the upload succeeds, use the smart voice module to control the passive buzzer and SK6812 RGB LED.

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake the module. The speaker will then play the response “How can I help you?”;

After waking the smart voice module, say a command such as “Play music” into the microphone. The speaker will play the corresponding response “I’ll play music for you,” and the buzzer will play music;

Say a command such as “Turn off the music” into the microphone. The speaker will play the corresponding response “I’ve stopped the music for you,” and the buzzer will stop playing music;

Say a command such as “Turn on the red light” into the microphone. The speaker will play the corresponding response “I’ve turned on the red light for you,” and the SK6812 LED will light up red;

Say a command such as “Turn off the red light” into the microphone. The speaker will play the corresponding response “I’ve turned off the red light for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the green light” into the microphone. The speaker will play the corresponding response “I’ve turned on the green light for you,” and the SK6812 LED will light up green;

Say a command such as “Turn off the green light” into the microphone. The speaker will play the corresponding response “I’ve turned off the green light for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the blue light” into the microphone. The speaker will play the corresponding response “I’ve turned on the blue light for you,” and the SK6812 LED will light up blue;

Say a command such as “Turn off the blue light” into the microphone. The speaker will play the corresponding response “I’ve turned off the blue light for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the colorful lights” into the microphone. The speaker will play the corresponding response “I’ve turned on the colorful lights for you,” and the SK6812 LED will light up in multiple colors;

Say a command such as “Turn off the colorful lights” into the microphone. The speaker will play the corresponding response “I’ve turned off the colorful lights for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the buzzer” or “Buzzer, start beeping” into the microphone. The speaker will play the corresponding response “I’ve turned on the buzzer,” and the buzzer will start beeping;

Say a command such as “Turn off the buzzer” or “Buzzer, stop beeping” into the microphone. The speaker will play the corresponding response “I’ve turned off the buzzer,” and the buzzer will stop beeping.

![](media/image-15.gif)
