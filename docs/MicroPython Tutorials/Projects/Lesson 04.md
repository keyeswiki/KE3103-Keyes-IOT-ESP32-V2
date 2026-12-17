### Lesson 4: Motion-Activated Light

#### 4.1 Project Introduction

Like buttons, passive infrared (PIR) motion sensors are digital sensors with two states: 0 or 1. They can only detect a person when they are moving.

PIR motion sensors have many applications in everyday life, such as automatic lights on stairways and automatic faucets at washbasins.

#### 4.2 Module Information

![](media/pir-schematic-diagram.png)

|Operating voltage:|DC 4.5-6.5V|
|-|-|
|Maximum operating current:|50MA|
|Quiescent current:|50uA|
|Control interface:|Digital output (high level: 3.3V, low level: 0V)|
|Control signal:|Digital signal 1/0|
|Operating temperature:|-10 ~ 50 ℃|
|Maximum detection distance:|4 meters|
|Detection angle:|＜100° cone angle|


#### 4.3 Component Information  

**PIR motion sensor:** This is a pyroelectric infrared motion sensor based on the pyroelectric effect. It detects infrared signals emitted by moving people or animals. A Fresnel lens extends the sensor's detection range. It primarily uses an RE200B-P sensor element. When a person or animal moves nearby, the sensor detects the infrared radiation, converts it into a digital signal, and outputs a high level. It can be used in a variety of applications to detect human movement. Traditional pyroelectric infrared sensors are large, have complex circuitry, and offer low reliability.

We now offer a new pyroelectric infrared motion sensor that integrates a digital pyroelectric infrared sensor with connection pins. It features high sensitivity, strong reliability, ultra-low power consumption, a small size, light weight, ultra-low-voltage operation, and a simple peripheral circuit.

#### 4.4 Components

|![](media/esp32.png)|![](media/pir.png)|![](media/yellow-led2.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus mainboard *1|PIR motion sensor *1|Yellow LED module *1|3P cable *2|USB cable *1|

#### 4.5 Module Wiring Diagram

Control pins for the PIR motion sensor and yellow LED:

|PIR motion sensor (S pin)|io14|
|-|-|
|Yellow LED (S pin)|io12|

⚠️ **Important: The smart home setup is already assembled. There is no need to disassemble and reassemble or rewire the PIR motion sensor and LED module. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt4.png)

#### 4.6 Experiment Code 1: Reading the PIR Motion Sensor Value

Print the PIR motion sensor's state value to the serial console.

Open the “Thonny” software, click “This PC” → “D:” → “MicroPython materials” → “MicroPython_code”, then double-click “Project_04.1_PIR” with the left mouse button.

```python
# Author : www.keyes-robot.com

from machine import Pin
import time

PIR = Pin(14, Pin.IN)
while True:
    value = PIR.value()
    print(value, end = " ")
    if value == 1:
        print("Some body is in this area!")
    else:
        print("No one!")
    time.sleep(0.1)
```

#### 4.7 Experiment Results 1

Connect the wires according to the wiring diagram. Connect the ESP32 mainboard to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to run the example code. In the Shell window, you will see the printed data: when you stand still in front of the sensor, the reading is 0; move slightly, and the reading changes to 1.

![](media/AB22.png)

Click ![](media/1311.png)“Stop/Start backend process” to exit the program.

#### 4.8 Experiment Code 2: Motion-Activated Light

The LED lights up as soon as someone moves in front of the PIR motion sensor.

Open the “Thonny” software, click “This PC” → “D:” → “MicroPython materials” → “MicroPython_code”, then double-click “Project_04.2_PIR_led” with the left mouse button.

```python
# Author : www.keyes-robot.com

from machine import Pin
import time

PIR = Pin(14, Pin.IN)
led = Pin(12, Pin.OUT)

while True:
    value = PIR.value()
    print(value)
    if value == 1:
        led.value(1)# turn on led
    else:
        led.value(0)
    time.sleep(0.1)
```

#### 4.9 Experiment Results 2

Connect the wires according to the wiring diagram. Connect the ESP32 mainboard to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to run the example code.

![](media/AB1.png)

After the example code starts running, move your hand in front of the sensor and the LED will light up. The LED turns off after the person remains still for a few seconds.

![Img](../../media/image-04.gif)

Click ![](media/1311.png)“Stop/Start backend process” to exit the program.