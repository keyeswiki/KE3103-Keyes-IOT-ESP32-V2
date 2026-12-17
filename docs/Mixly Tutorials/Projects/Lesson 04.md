### Lesson 4: Motion-Activated Light

#### 4.1 Project Introduction

A passive infrared (PIR) motion sensor is a digital sensor, like a button, with two possible states: 0 or 1. It can only detect a person when they are moving.

PIR motion sensors are used in many everyday applications, such as automatic stairway lights and touchless faucets.

#### 4.2 Module Specifications

![](media/pir-schematic-diagram.png)

|Operating voltage:|DC 4.5-6.5V|
|-|-|
|Maximum operating current:|50MA|
|Quiescent current:|50uA|
|Control interface:|Digital output (high level: 3.3V, low level: 0V)|
|Control signal:|Digital signal 1/0|
|Operating temperature:|-10 ~ 50 ℃|
|Maximum detection range:|4 meters|
|Detection angle:|＜100° cone angle|


#### 4.3 Component Overview

**PIR motion sensor:** This is a pyroelectric infrared motion sensor based on the pyroelectric effect. It detects infrared signals emitted by moving people or animals. A Fresnel lens helps extend and widen the sensor's detection range. The sensor primarily uses an RE200B-P sensing element. When a person or animal moves nearby, the PIR motion sensor detects the infrared radiation, converts it into a digital signal, and outputs a high level. It can be used in a variety of applications to detect human movement. Traditional pyroelectric infrared sensors are large, have complex circuitry, and are less reliable.

We now offer this new pyroelectric infrared motion sensor, which integrates a digital pyroelectric infrared sensor and connector pins. It features high sensitivity, strong reliability, ultra-low power consumption, a compact and lightweight design, an ultra-low-voltage operating mode, and simple peripheral circuitry.

#### 4.4 Required Components

|![](media/esp32.png)|![](media/pir.png)|![](media/yellow-led2.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus mainboard *1|PIR motion sensor *1|Yellow LED module *1|3P cable *2|USB cable *1|

#### 4.5 Module Wiring Diagram

Control pins for the PIR motion sensor and yellow LED:

|PIR motion sensor (S pin)|io14|
|-|-|
|Yellow LED (S pin)|io12|

⚠️ **Important: The smart home setup is already assembled. You do not need to remove and reinstall or reconnect the PIR motion sensor and LED module. The wiring diagram is provided here to make it easier for you to write the code!**

![](media/pjt4.png)

#### 4.6 Experiment Code 1: Reading the PIR Motion Sensor Value

Print the PIR motion sensor's state value to the serial monitor.

![](media/pjty5.png)

#### 4.7 Experiment Results 1

Connect the wires according to the wiring diagram, connect the external power supply, select the correct board (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button![](media/upload2.png) to upload the example code to the ESP32 mainboard. After the code uploads successfully, open the serial monitor![](media/Serial1.png) and set the baud rate to 9600. The values printed in the serial monitor show that when you stand still in front of the sensor, the reading is 0. Move slightly, and the reading changes to 1.

![](media/ABC21.png)

#### 4.8 Experiment Code 2: Motion-Activated Light

The LED lights up as soon as someone moves in front of the PIR motion sensor.

![](media/pjty6.png)

#### 4.9 Experiment Results 2

Connect the wires according to the wiring diagram, connect the external power supply, select the correct board (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button![](media/upload2.png) to upload the example code to the ESP32 mainboard. After the code uploads successfully, move your hand in front of the sensor. The LED lights up, then turns off after you remain still for a few seconds.

![Img](../../media/image-04.gif)