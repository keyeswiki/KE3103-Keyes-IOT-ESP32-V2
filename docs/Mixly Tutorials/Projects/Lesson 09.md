### Lesson 9: LCD1602 Display

#### 9.1 Project Introduction

![](media/lcd.jpeg)

In modern society, people probably face screens more than anything else every day—computers, mobile phones, and all kinds of electronic products. Screens are one of the best ways for people to interact with electronic devices: they are intuitive and clear.

The Keyes I2C 1602 LCD module is a liquid crystal display module that can display 2 lines, with 16 characters per line. The LCD displays white text on a blue background and has a built-in I2C communication module. When using it, you only need to connect it to the microcontroller's I2C interface, which greatly reduces the microcontroller's resource usage. The original 1602 LCD required 7 IO ports to start and operate, while the Keyes I2C 1602 LCD module has a built-in Arduino IIC/I2C interface, saving 5 IO ports. It is compatible with the Arduino LCD library and is easy to use.

LCDs are ideal for printing data and displaying numbers. They can display 32 characters (16x2). On the back of the Keyes I2C 1602 LCD module is a blue potentiometer that you can turn to adjust the contrast. When connecting it, make sure the LCD's GND and VCC are not reversed, or the LCD may be damaged.

#### 9.2 Module Information

|Operating voltage:|DC5V|I2C address:|0x27|Control interface:|I2C|
|-|-|-|-|-|-|
|Operating current:| 130mA|Operating temperature:|0°C ~ 45°C (recommended)|Driver chip:|PCF8574T|

|GND: A pin connected to ground|VCC: A pin connected to the +5V power supply|SDA: A pin connected to SDA (or A4) for IIC communication|
|-|-|-|
|SCL: A pin connected to SCL (or A5) for IIC communication|Backlight (white text on a blue background)|Adjustable contrast|

#### 9.3 Components

|![](media/esp32.png)|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)|
|-|-|-|-|
|ESP32 Plus board *1|I2C LCD1602 module *1|4P cable *1|USB cable *1|

#### 9.4 Module Wiring Diagram

Control pins of the I2C 1602 LCD module:

|I2C 1602 LCD module (SDA pin)|SDA|
|-|-|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Please note: The smart home has already been assembled. There is no need to remove and reassemble or reconnect the I2C 1602 LCD module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt9.png)

#### 9.5 Experiment Code for Displaying Text on the Screen


![](media/pjty15.png)

#### 9.6 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, and select the correct board type (ESP32 Dev Module) and appropriate serial port (COMxx). Then click the button ![](media/upload2.png) to upload the example code to the ESP32 main board. After the example code uploads successfully and the board is powered on, the first line of the LCD1602 displays hello, and the second line displays keyes.

![](media/image-09.jpg)

