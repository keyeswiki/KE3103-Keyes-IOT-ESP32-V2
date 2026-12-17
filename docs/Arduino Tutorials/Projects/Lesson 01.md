### Lesson 1: LED Blinking

#### 1.1 Project Introduction

We have already assembled the smart home. In the following projects, we will explore the world of Arduino step by step, starting with simple projects and moving on to more complex ones. First, we will complete the classic “Arduino LED” project, also known as the Blink project. For Arduino enthusiasts, Blink is the most basic project and an essential exercise for beginners.

LED is short for light-emitting diode. LEDs are made from compounds containing elements such as gallium (Ga), arsenic (As), phosphorus (P), and nitrogen (N). When electrons recombine with holes, they can emit visible light, making it possible to use these materials to manufacture light-emitting diodes. LEDs are used as indicator lights in circuits and instruments, or combined to display text or numbers. Gallium arsenide diodes emit red light, gallium phosphide diodes emit green light, silicon carbide diodes emit yellow light, and gallium nitride diodes emit blue light. Based on their chemical properties, they are also classified as organic light-emitting diodes (OLEDs) or inorganic light-emitting diodes (LEDs).

For convenience, we have made the LED into an LED module. In this project, we use a basic test program to control the LED, turning it on for one second and off for one second to make it blink. You can change the on and off times in the code to create different blinking effects. The LED on the module turns on when signal pin S is HIGH and turns off when S is LOW.

#### 1.2 Module Specifications

![](media/led-schematic-diagram.png)

|Operating Voltage:|DC 3.3-5V|
|-|-|
|Operating Current:| 20mA|
|Maximum Power:|0.1W|
|Control Interface:|Digital port (digital input)|
|Operating Temperature:|-10°C ~ +50°C|
|LED Display Color:|Yellow|

#### 1.3 Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|Yellow LED module *1|3P cable *1|USB cable *1|

#### 1.4 Module Wiring Diagram 

Control pin for the yellow LED:

* Yellow LED (S pin) io12

⚠️ **Important: The smart home has already been assembled. You do not need to remove and reassemble or reconnect the LED module. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt1.png)

#### 1.5 Example Code

```c
/*  
 * Project: led
 * Description: LED blinking
 * IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#define led_y 12  // Define pin 12 as the yellow LED pin

void setup()  
{    // Code in the setup function runs only once  
  pinMode(led_y, OUTPUT);  // Set the pin as an output 
}

void loop()  
{     // Code inside the loop function runs repeatedly
  digitalWrite(led_y, HIGH);  // Set pin led_y to HIGH (turn on the LED)
  delay(200);     // Delay in milliseconds 
  digitalWrite(led_y, LOW);   // Set pin led_y to LOW (turn off the LED)
  delay(200);  
}
```

How do I upload the program?

Open the example program provided in the directory, select the board and serial port, then compile the program. If there are no errors, upload it.

A message appears in the lower-left corner of the software when the upload succeeds.


#### 1.6 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, and select the correct board type (ESP32 Dev Module) and appropriate serial port (COMxx). Then click the button ![](media/cou0.png) to upload the example code to the ESP32 controller board. After the example code uploads successfully, the yellow LED will blink continuously.

![Img](../../media/image-01.gif)

#### 1.7 Code Explanation

|pinMode(led_y, OUTPUT);|Set the pin as an output|
|-|-|
|digitalWrite(led_y, HIGH);|Set the pin output to HIGH|
|delay(200);|Delay for 200 milliseconds|
|digitalWrite(led_y, LOW);|Set the pin output to LOW|
