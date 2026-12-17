### Lesson 5: Playing Music

#### 5.1 Project Introduction

In this experiment, a passive buzzer is used to play music. A passive buzzer uses PWM (pulse-width modulation) pulses to adjust the pitch,

PWM is commonly used to adjust the brightness of LEDs, the frequency of a passive buzzer, or the rotational speed of a motor. This also makes it easy to control the speed of a motor-driven vehicle. The benefits of PWM are even more apparent when using Arduino robots.

Music must be played both “in tune” and “in rhythm.” The duration of each note is its beat. We can set the beat by choosing a delay. For example: 1 beat = 1 second, or 1000 milliseconds; 1/2 beat = 0.5 seconds, or 500 milliseconds; 1/4 beat = 0.25 seconds, or 250 milliseconds; 1/8 beat = 0.125 seconds, or 125 milliseconds…. Try combining different pitches and beats to see how the results vary.

#### 5.2 Module Information

![](media/buzzer-schematic-diagram.png)

Operating voltage: 3.3-5V (DC)

Current: 50MA

Operating temperature: -10°C to +50°C

Dimensions: 31.6mmx23.7mm

Interface: 3PIN interface

Input signal: digital signal (square wave)

#### 5.3 Component Basics  

Passive buzzer: It has no built-in oscillator circuit. To control it, input square waves of different frequencies to the component's positive terminal and connect the negative terminal to ground. This makes the speaker amplifier component produce sounds at different frequencies.

#### 5.4 Experiment Components

|![](media/esp32.png)|![](media/buzzer.png)|![](media/button.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus mainboard *1|passive buzzer module *1|button *1|3P cable *2|USB cable *1|

#### 5.5 Module Wiring Diagram

Button 1 and the passive buzzer control pins at location ⑦ (left side) of the wooden house:

|Button 1 at location ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Passive buzzer (S pin)|io25|

⚠️ **Important: The smart home has already been assembled. You do not need to remove and reinstall or rewire the button module and passive buzzer. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt5.png)

#### 5.6 Experiment Code 1: Playing “Happy Birthday” 

![](media/pjty7.png)

#### 5.7 Experiment Results 1

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload2.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully, you will hear the passive buzzer play “Happy Birthday” once.

#### 5.8 Code Flowchart

![](media/project05.png)

#### 5.9 Experiment Code: Music Box 

Make a music box that switches songs using Button 1 at location ⑦ (left side) of the wooden house.

![](media/pjty8.png)

#### 5.10 Experiment Results 2

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload2.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully, press Button 1 at location ⑦ (left side) of the wooden house once to play Ode_to_Joy. When it finishes, press Button 1 again to play christmas. When that finishes, press Button 1 again to play tetris.

![Img](../../media/image-05.gif)