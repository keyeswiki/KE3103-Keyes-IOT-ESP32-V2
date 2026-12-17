### Lesson 7: Ambient Lighting

#### 7.1 Project Introduction

The smart home's ambient lighting consists of four SK6812 RGB LEDs. RGB LEDs are simple light-emitting modules that can produce different lighting effects by adjusting their colors. They are widely used for decorative lighting and event setups in buildings, bridges, roads, gardens, courtyards, and floors, as well as to create a festive atmosphere during Christmas, Halloween, Valentine's Day, Easter, National Day, and other holidays. In this experiment, we will create various lighting effects.

#### 7.2 Module Information

**SK6812RGB:** As shown in the schematic, these four RGB LEDs are connected in series. With sufficient voltage and current, hundreds of RGB LEDs can be connected and controlled individually using a single signal wire, with each LED displaying any color. Each RGB LED is an independent pixel composed of the three primary colors R, G, and B. Each pixel supports 256 brightness levels, enabling full-color display of 16,777,216 colors. Each pixel also includes an intelligent digital interface, data latch, and signal-conditioning and amplification driver circuit. Its built-in signal-conditioning circuit effectively ensures highly consistent color across pixels.

The data protocol uses a single-wire return-to-zero communication method. After a pixel is powered on and reset, its S input receives data from the controller. The first 24 bits of data are extracted by the first pixel and sent to its internal data latch. The 6812RGB communication protocol and driver are encapsulated at a lower level, so you can use them by simply calling the function interface. The LEDs are easy to use and offer low-voltage operation, energy efficiency, high brightness, a wide viewing angle, good consistency, ultra-low power consumption, and a long service life.

![](media/rgb1.png)

#### 7.3 Components

|![](media/esp32.png)|![](media/button.png)|![](media/SK6812RGB.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus mainboard *1|Buttons*2|SK6812RGB LED *1|3P cable *3|USB cable *1|

#### 7.4 Module Wiring Diagram

Button 1 at position ⑦ (left) on the wooden house, button 2 at position ⑨ (right), and the control pin of the SK6812RGB LED module:

|SK6812RGB LED (S pin)|io26|
|-|-|
|Button 1 at position ⑦ (left) on the wooden house (S pin)|io4|
|Button 2 at position ⑨ (right) on the wooden house (S pin)|io32|

⚠️ **Important: The smart home is already assembled. Do not remove and reassemble the LED module or reconnect its wires. The wiring diagram is provided here to help you write the code!**

![](media/pjt7.png)

#### 7.5 SK6812 Control Experiment Code 1 

Control the SK6812 to display various lighting effects

![](media/pjtx11.png)

#### 7.6 Experiment Results 1

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click ![](media/upload.png) to upload the example code to the ESP32 controller. After the upload succeeds and the device is powered on, the smart home's ambient lights display various colors and lighting effects.

![Img](../../media/image-07.gif)

#### 7.7 Experiment Code 2: Use Buttons to Change the Light Color

Use the two buttons to cycle the ambient light color forward and backward.


![](media/pjtx12.png)

#### 7.8 Experiment Results 2

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click ![](media/upload.png) to upload the example code to the ESP32 controller. After the upload succeeds and the device is powered on, press button 2 at position ⑨ (right) on the wooden house to cycle the SK6812RGB module through red, green, blue, yellow, magenta, white, and other colors. Press button 1 at position ⑦ (left) to cycle the module through magenta, yellow, blue, green, red, and off. Use buttons 1 and 2 at positions ⑦ (left) and ⑨ (right) on the wooden house to change the ambient light color.

![Img](../../media/image-07-1.gif)
