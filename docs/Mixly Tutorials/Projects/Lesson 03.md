### Lesson 3: Desk Lamp

#### 3.1 Project Introduction

A typical desk lamp uses an LED and a button. Press the button to turn the light on or off.

When the button is pressed, the microcontroller reads a low level; when it is released, it reads a high level. In this experiment, we use the button and a yellow LED to build an extension: when the button is pressed, the microcontroller reads a low level and turns on the yellow LED; when the button is released, it reads a high level and turns off the yellow LED. This lets one module control another.

#### 3.2 Module Reference

![](media/button-schematic-diagram.png)

The schematic is shown below. The button has four pins: pins 1 and 3 are connected, and pins 2 and 4 are connected. When the button is not pressed, pins 1–3 and 2–4 are disconnected. The 4.7K pull-up resistor R1 pulls the signal pin S high. When the button is pressed, pins 1–3 connect to pins 2–4, connecting signal pin S to GND. The signal therefore reads low when the button is pressed and high when it is released.

#### 3.3 Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/button.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus main board *1|Yellow LED module *1|Button *1|3P cable *2|USB cable *1|

#### 3.4 Module Wiring Diagram

Button 1 and yellow LED control pins at position ⑦ (left side) of the wooden house:

|Button 1 at position ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Yellow LED (S pin)|io12|

⚠️ **Important: The smart home has already been assembled. You do not need to remove and reassemble or rewire the button and LED modules. The wiring diagram is provided again here to make it easier for you to write the code!**

![](media/pjt3.png)


#### 3.5 Experiment Code 1: Reading the Button Value

Read the state of button 1 at position ⑦ (left side) of the wooden house and display it in the Serial Monitor. This lets you see the button state directly as either 0 or 1.

![](media/pjty3.png)

#### 3.6 Experiment Results 1

Wire the components according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button![](media/upload2.png) to upload the example code to the ESP32 main board. After the code uploads successfully and the board is powered on, open the IDE Serial Monitor by clicking![](media/Serial1.png) and set the baud rate to 9600, as shown below.

![](media/AA1.png)

Press button 1 at position ⑦ (left side) of the wooden house again to see the button state change, as shown below.

![](media/AB21.png)

#### 3.7 Experiment Code 2: Desk Lamp 

Count how many times button 1 at position ⑦ (left side) of the wooden house is clicked, then calculate the remainder when the count is divided by 2. The resulting number is displayed.

![](media/pjty4.png)

#### 3.8 Experiment Results 2

Wire the components according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button![](media/upload2.png) to upload the example code to the ESP32 main board. After the code uploads successfully and the board is powered on, open the IDE Serial Monitor by clicking![](media/Serial1.png), set the baud rate to 9600, and the number of times button 1 at position ⑦ (left side) of the wooden house has been clicked will be printed. Click button 1 once to turn on the LED, then click it again to turn off the LED.

![Img](../../media/image-03.gif)

![](media/A19.png)
