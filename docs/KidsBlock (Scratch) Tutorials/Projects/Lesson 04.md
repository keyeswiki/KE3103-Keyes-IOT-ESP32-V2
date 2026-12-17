### Lesson 4: Motion-Activated Light

#### 4.1 Project Introduction

Like a button, a passive infrared (PIR) motion sensor is a digital sensor with two possible states: 0 or 1. It can only detect people when they are moving.

PIR motion sensors have many everyday applications, such as automatic lights on stairs and automatic faucets at sinks.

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


#### 4.3 Component Information 

**PIR motion sensor:** This is a pyroelectric infrared motion sensor based on the pyroelectric effect. It detects infrared signals emitted by moving people or animals. A Fresnel lens extends the sensor's detection range and coverage. It uses an RE200B-P sensor element. When a person or animal moves nearby, the sensor detects infrared radiation, converts it into a digital signal, and outputs a high level. It can be used in a variety of applications to detect human movement. Traditional pyroelectric infrared sensors are large, have complex circuitry, and offer low reliability.

We now offer a new pyroelectric infrared motion sensor that integrates a digital pyroelectric infrared sensor and connection pins. It features high sensitivity, strong reliability, ultra-low power consumption, a compact and lightweight design, ultra-low-voltage operation, and a simple peripheral circuit.

#### 4.4 Components

|![](media/esp32.png)|![](media/pir.png)|![](media/yellow-led2.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus mainboard *1|PIR motion sensor *1|Yellow LED module *1|3P cable *2|USB cable *1|

#### 4.5 Module Wiring Diagram

Control pins for the PIR motion sensor and yellow LED:

|PIR motion sensor (S pin)|io14|
|-|-|
|Yellow LED (S pin)|io12|

⚠️ **Important: The smart home setup is already assembled. Do not disassemble and reassemble or reconnect the PIR motion sensor and LED module. The wiring diagram is provided here for reference when writing your code!**

![](media/pjt4.png)

#### 4.6 Experiment Code 1: Reading the PIR Motion Sensor Value

Print the PIR motion sensor's state value to the serial monitor.

![](media/pjtx5.png)

#### 4.7 Experiment Results 1

Connect the wires as shown in the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the upload completes, power on the board and click ![](media/AB0.png) in the Serial Monitor window. Set the baud rate to 9600. The data printed in the Serial Monitor shows that the reading is 0 when you stand still in front of the sensor, and changes to 1 when you move slightly.

![](media/A2.png)

#### 4.8  Experiment Code 2: Motion-Activated Light

The LED lights up when someone moves in front of the PIR motion sensor.

![](media/pjtx6.png)

#### 4.9 Experiment Results 2

Connect the wires as shown in the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the upload completes, move your hand in front of the sensor and the LED will light up. The LED turns off after the person remains still for a few seconds.

![Img](../../media/image-04.gif)