### Lesson 7: Ambient Lighting

#### 7.1 Project Introduction

The smart home's ambient lighting consists of 4 SK6812 RGB LEDs. RGB LEDs are simple light-emitting modules whose colors can be adjusted to create different lighting effects. They are widely used for decorative lighting and event setups in buildings, bridges, roads, gardens, courtyards, floors, and other settings, as well as for creating a festive atmosphere during Christmas, Halloween, Valentine's Day, Easter, National Day, and other holidays. In this experiment, we will create various lighting effects.

#### 7.2 Module Information

**SK6812 RGB:** As shown in the schematic, these four RGB LEDs are connected in series. With sufficient voltage and current, hundreds of RGB LEDs can be connected and controlled individually using a single signal wire, allowing each LED to display any color. Each RGB LED is an independent pixel composed of the three primary colors R, G, and B. Each pixel supports 256 brightness levels, enabling full-color display of 16,777,216 colors. The pixel also contains an intelligent digital interface, a data latch, and signal-conditioning and amplification drive circuitry. Its built-in signal-conditioning circuit ensures highly consistent pixel colors.

The data protocol uses single-wire return-to-zero communication. After a pixel is powered on and reset, its S terminal receives data transmitted by the controller. The first 24 bits of data are extracted by the first pixel and sent to the data latch inside the pixel. The 6812 RGB communication protocol and driver have already been encapsulated at a lower level, so you can use them simply by calling the function interface. The LEDs are easy to use and offer low-voltage operation, energy efficiency, high brightness, a wide viewing angle, good consistency, ultra-low power consumption, and a long service life.

![](media/rgb1.png)

#### 7.3 Experiment Components

|![](media/esp32.png)|![](media/button.png)|![](media/SK6812RGB.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus board *1|Buttons *2|SK6812 RGB light *1|3P wires *3|USB cable *1|

#### 7.4 Module Wiring Diagram

Button 1 at position ⑦ (left) on the wooden house, button 2 at position ⑨ (right) on the wooden house, and the control pin of the SK6812 RGB light module:

|SK6812 RGB light (S pin)|io26|
|-|-|
|Button 1 at position ⑦ (left) on the wooden house (S pin)|io4|
|Button 2 at position ⑨ (right) on the wooden house (S pin)|io32|

⚠️ **Important: The smart home has already been assembled. You do not need to remove and reinstall the LED module or reconnect its wires. The wiring diagram is included here to help you write the code!**

![](media/pjt7.png)

#### 7.5 Experiment Code 1: Controlling the SK6812

Control the SK6812 to display various lighting effects

![](media/pjty11.png)

#### 7.6 Experiment Results 1

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload2.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully, the smart home's ambient light will display various colors and lighting effects.

![](media/image-07.gif)

#### 7.7 Experiment Code 2: Change Light Colors with Buttons

Use the two buttons to switch the ambient light color left and right.

![](media/pjty12.png)

#### 7.8 Experiment Results 2

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button![](media/upload2.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully, power on the device and press button 2 at position ⑨ (right) on the wooden house. The SK6812 RGB module will light up in red, green, blue, yellow, magenta, white, and other colors in sequence. Press button 1 at position ⑦ (left) on the wooden house to cycle through magenta, yellow, blue, green, red, and off. Use buttons 1 and 2 at positions ⑦ (left) and ⑨ (right) on the wooden house to change the ambient light color.

![Img](../../media/image-07-1.gif)