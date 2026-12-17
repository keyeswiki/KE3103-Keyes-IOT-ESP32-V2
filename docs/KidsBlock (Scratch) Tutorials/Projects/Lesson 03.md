### Lesson 3: Desk Lamp

#### 3.1 Project Introduction

A typical desk lamp uses an LED and a button. Press the button to turn the light on or off.

When the button is pressed, the microcontroller reads a low level; when it is released, it reads a high level. In this experiment, we use the button and a yellow LED to create an extension: the yellow LED turns on when the button is pressed (that is, when a low level is read) and turns off when the button is released (that is, when a high level is read). This allows one module to control another.

#### 3.2 Module Information

![](media/button-schematic-diagram.png)

The schematic is shown below. The button has four pins: pins 1 and 3 are connected, and pins 2 and 4 are connected. When the button is not pressed, pins 1 and 3 are disconnected from pins 2 and 4. The 4.7K pull-up resistor R1 pulls signal pin S high. When the button is pressed, pins 1 and 3 connect to pins 2 and 4, connecting signal pin S to GND. The signal is then read as low. In other words, the sensor signal pin is low when the button is pressed and high when it is released.

#### 3.3 Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/button.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus mainboard *1|Yellow LED module *1|Button *1|3P cable *2|USB cable *1|

#### 3.4 Module Wiring Diagram

Button 1 and the yellow LED control pins at location ⑦ (left side) of the wooden house:

|Button 1 at location ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Yellow LED (S pin)|io12|

⚠️ **Important: The smart home has already been assembled. You do not need to remove and reassemble or reconnect the button and LED modules. The wiring diagram is provided again here for reference while you write the code!**

![](media/pjt3.png)


#### 3.5 Experiment Code 1: Reading the Button Value

Read the state of button 1 at location ⑦ (left side) of the wooden house and display it in the Serial Monitor. This lets you see the button's state directly; the value will be either 0 or 1.

![](media/pjtx3.png)

#### 3.6 Experiment Results 1

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the upload succeeds and the board is powered on, click ![](media/AB0.png) in the Serial Monitor window and set the baud rate to 9600. The data printed in the Serial Monitor shows that pressing button 1 at location ⑦ (left side) of the wooden house changes the button state value, as shown below.


![](media/A0.png)

#### 3.7  Desk Lamp Experiment Code 2

Count the number of times button 1 at location ⑦ (left side) of the wooden house is clicked, then calculate the remainder when the count is divided by 2. The resulting number is printed.

![](media/pjtx4.png)

#### 3.8 Experiment Results 2

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the upload succeeds and the board is powered on, click ![](media/AB0.png) in the Serial Monitor window and set the baud rate to 9600. The number of times button 1 at location ⑦ (left side) of the wooden house has been clicked is printed. Click button 1 once to turn on the LED, then click it again to turn off the LED.

![Img](../../media/image-03.gif)

![](media/FBA19.png)