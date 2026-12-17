### Lesson 1: LED Blinking

#### 1.1 Project Introduction

We have already assembled the smart home. In the projects that follow, we will explore the world of Arduino step by step, progressing from simple to complex. First, we will complete the classic “Arduino LED” project, also known as Blink. For those learning Arduino, Blink is one of the most basic projects and an essential exercise for beginners.

LED is short for light-emitting diode. LEDs are made from compounds containing elements such as gallium (Ga), arsenic (As), phosphorus (P), and nitrogen (N). When electrons recombine with holes, they can emit visible light, which is why these materials can be used to make light-emitting diodes. LEDs are used as indicator lights in circuits and instruments, or arranged to display text or numbers. Gallium arsenide diodes emit red light, gallium phosphide diodes emit green light, silicon carbide diodes emit yellow light, and gallium nitride diodes emit blue light. Based on their chemical properties, light-emitting diodes are classified as organic light-emitting diodes (OLEDs) or inorganic light-emitting diodes (LEDs).

For convenience, we have made the LED into an LED module. In this project, we use a basic test program to control the LED, turning it on for one second and off for one second to make it blink. You can change the LED on and off durations in the code to create different blinking effects. The LED on the module lights when signal pin S is high and turns off when S is low.

#### 1.2 Module Information

![](media/led-schematic-diagram.png)

|Operating voltage:|DC 3.3-5V|
|-|-|
|Operating current:| 20mA|
|Maximum power:|0.1W|
|Control interface:|Digital (digital input)|
|Operating temperature:|-10°C ~ +50°C|
|LED display color:|Yellow|

#### 1.3 Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|Yellow LED module *1|3P cable *1|USB cable *1|

#### 1.4 Module Wiring Diagram 

Control pin for the yellow LED:

* Yellow LED (S pin) io12

⚠️ **Important: The smart home has already been assembled, so there is no need to remove and reassemble or reconnect the LED module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt1.png)


#### 1.5 Example Code 

![](media/pjtx1.png)

#### 1.6 Experiment Results

Connect the wires according to the wiring diagram, connect the external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button![](media/upload.png) to upload the example code to the ESP32 board. Once the code has uploaded successfully, you will see the yellow LED blinking continuously.

![Img](../../media/image-01.gif)

