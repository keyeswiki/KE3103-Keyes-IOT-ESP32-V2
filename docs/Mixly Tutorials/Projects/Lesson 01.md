### Lesson 1 LED Blinking

#### 1.1 Project Introduction

We have already assembled the smart home system. In the projects that follow, we will explore the world of Arduino step by step, starting with the basics and gradually moving on to more complex projects. First, we will complete the classic “Arduino LED” project, also known as the Blink project. For Arduino enthusiasts, Blink is the most basic project and an essential exercise for beginners.

LED is short for light-emitting diode. It is made from compounds containing elements such as gallium (Ga), arsenic (As), phosphorus (P), and nitrogen (N). When electrons recombine with holes, they emit visible light, which makes it possible to create light-emitting diodes. LEDs are used as indicator lights in circuits and instruments, or combined to display text or numbers. Gallium arsenide diodes emit red light, gallium phosphide diodes emit green light, silicon carbide diodes emit yellow light, and gallium nitride diodes emit blue light. Based on their chemical properties, they are also classified as organic light-emitting diodes (OLEDs) and inorganic light-emitting diodes (LEDs).

For convenience during the experiment, we have assembled the LED into an LED module. In this project, we will use a basic test program to control the LED: turn it on for one second, then off for one second, creating a blinking effect. You can change the on and off durations in the code to achieve different blinking effects. The LED on the module turns on when signal pin S is high and turns off when S is low.

#### 1.2 Module Information

![](media/led-schematic-diagram.png)

|Operating voltage:|DC 3.3-5V|
|-|-|
|Operating current:| 20mA|
|Maximum power:|0.1W|
|Control interface:|Digital pin (digital input)|
|Operating temperature:|-10°C ~ +50°C|
|LED color:|Yellow|

#### 1.3 Experiment Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|Yellow LED module *1|3P cable *1|USB cable *1|

#### 1.4 Module Wiring Diagram 

Control pin for the yellow LED:

* Yellow LED (S pin) io12

⚠️ **Important: The smart home system has already been assembled, so there is no need to remove and reconnect the LED module. The wiring diagram is provided again here to make it easier for you to write the code!**

![](media/pjt1.png)


#### 1.5 Experiment Code 

![](media/pjty1.png)

#### 1.6 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), and then click the button ![](media/upload2.png) to upload the example code to the ESP32 board. Once the example code has uploaded successfully, you will see the yellow LED blinking continuously.

![Img](../../media/image-01.gif)

