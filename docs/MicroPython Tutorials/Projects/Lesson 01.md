### Lesson 1 LED Blinking

#### 1.1 Project Introduction

We have already assembled the smart home kit. In the projects that follow, we will explore the world of Arduino step by step, moving from simple to complex. First, we will build the classic “Arduino LED” project, also known as Blink. For Arduino enthusiasts, Blink is the most basic project and an essential exercise for beginners.

LED is short for light-emitting diode. LEDs are made from compounds containing elements such as gallium (Ga), arsenic (As), phosphorus (P), and nitrogen (N). When electrons recombine with holes, they can emit visible light, which makes them useful for making light-emitting diodes. LEDs are used as indicator lights in circuits and instruments, or arranged to display text or numbers. Gallium arsenide diodes emit red light, gallium phosphide diodes emit green light, silicon carbide diodes emit yellow light, and gallium nitride diodes emit blue light. Based on their chemical properties, they are also classified as organic light-emitting diodes (OLEDs) or inorganic light-emitting diodes (LEDs).

For convenience, we have made the LED into an LED module. In this project, we use a basic test program to control the LED, turning it on for one second and off for one second to make it blink. You can change the on and off durations in the code to create different blinking effects. The LED module turns on when its signal pin S is HIGH and turns off when S is LOW.

#### 1.2 Module Specifications

![](media/led-schematic-diagram.png)

|Operating voltage:|DC 3.3-5V|
|-|-|
|Operating current:| 20mA|
|Maximum power:|0.1W|
|Control interface:|Digital pin (digital input)|
|Operating temperature:|-10°C ~ +50°C|
|LED display color:|Yellow|

#### 1.3 Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|Yellow LED module *1|3P cable *1|USB cable *1|

#### 1.4 Module Wiring Diagram 

Control pin for the yellow LED:

* Yellow LED (S pin) io12

⚠️ **Important: The smart home kit has already been assembled. You do not need to remove and reinstall or reconnect the LED module. The wiring diagram is included again here for your convenience when writing the code!**

![](media/pjt1.png)


#### 1.5 Sample Code 

Open the “Thonny” software, then click “This PC” → “D:” → “MicroPython Materials” → “MicroPython_Code”. Double-click “Project_01_led.py” with the left mouse button.


```Python
# Author : www.keyes-robot.com

from machine import Pin
import time

led = Pin(12, Pin.OUT)# Create an LED object, connect the external LED to pin 12, and set pin 12 to output mode
while True:
    led.value(1)# Turn on the LED
    time.sleep(1)# Wait 1 second
    led.value(0)# Turn off the LED
    time.sleep(1)# Wait 1 second
```

#### 1.6 Experiment Results

Connect the wires according to the wiring diagram. Connect the ESP32 board to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to start running the sample code.

![](media/AB1.png)

After the sample code starts running, you will see the yellow LED blinking continuously.



![Img](../../media/image-01.gif)

Click ![](media/1311.png) “Stop/Start backend process” to exit the program.