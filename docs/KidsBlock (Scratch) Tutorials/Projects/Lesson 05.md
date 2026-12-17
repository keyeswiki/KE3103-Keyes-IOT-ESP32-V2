### Lesson 5: Playing Music

#### 5.1 Project Introduction

This experiment uses a passive buzzer to play music. A passive buzzer uses PWM (pulse-width modulation) pulses to adjust the pitch,

PWM is commonly used to adjust LED brightness, the frequency of a passive buzzer, or motor speed. This also makes it easy to control the speed of motor-driven wheels. The benefits of PWM are even more apparent when building Arduino robots.

In music, the notes must be in tune and the rhythm must be right. The duration of each note is its beat. We can set the beat by adjusting the delay. For example: 1 beat = 1 second, or 1000 milliseconds; 1/2 beat = 0.5 seconds, or 500 milliseconds; 1/4 beat = 0.25 seconds, or 250 milliseconds; 1/8 beat = 0.125 seconds, or 125 milliseconds.... Try combining different pitches and beats to see how the results differ.

#### 5.2 Module Information

![](media/buzzer-schematic-diagram.png)

Operating voltage: 3.3-5V (DC)

Current: 50MA

Operating temperature: -10°C to +50°C

Dimensions: 31.6mmx23.7mm

Interface: 3PIN interface

Input signal: Digital signal (square wave)

#### 5.3 Component Information  

Passive buzzer: It has no built-in oscillator. To control it, input square waves of different frequencies to the component's positive terminal and connect the negative terminal to ground. This makes the speaker driver produce sounds at different frequencies.

#### 5.4 Components

|![](media/esp32.png)|![](media/buzzer.png)|![](media/button.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus mainboard *1|Passive buzzer module *1|Button *1|3P cable *2|USB cable *1|

#### 5.5 Module Wiring Diagram

Button 1 and the passive buzzer control pins at position ⑦ (left side) of the wooden house:

|Button 1 at position ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Passive buzzer (S pin)|io25|

⚠️ **Important: The smart home is already assembled. You do not need to remove and reassemble or reconnect the button module and passive buzzer. The wiring diagram is provided here to help you write the code!**

![](media/pjt5.png)

#### 5.6 Experiment Code 1: Playing "Happy Birthday" 

![](media/pjtx7.png)

#### 5.7 Experiment Results 1

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board model (ESP32 Dev Module) and the appropriate serial port (COMxx), then click ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the code uploads successfully, power on the board to hear the passive buzzer play "Happy Birthday" once.

#### 5.8 Code Flowchart

![](media/project05.png)

#### 5.9 Experiment Code: Music Box 

Build a music box that lets you switch songs using Button 1 at position ⑦ (left side) of the wooden house.

![](media/pjtx8.png)

#### 5.10 Experiment Results 2

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board model (ESP32 Dev Module) and the appropriate serial port (COMxx), then click ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the code uploads successfully, power on the board and press Button 1 at position ⑦ (left side) of the wooden house once to play Ode_to_Joy. When it finishes, press Button 1 again to play christmas. When that finishes, press Button 1 again to play tetris.

![Img](../../media/image-05.gif)
