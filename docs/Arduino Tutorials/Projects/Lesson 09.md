### Lesson 9 LCD1602 Display

#### 9.1 Project Introduction

![](media/lcd.jpeg)

In modern society, people probably spend more time looking at screens than anything else—computers, phones, and all kinds of electronic products. Screens are one of the best ways for people to interact with electronic devices: they are intuitive and clear.

The Keyes I2C 1602 LCD module is a liquid crystal display module that can display 2 lines of 16 characters each. The LCD displays white text on a blue background and has a built-in I2C communication module. When using it, you only need to connect it to the microcontroller's I2C interface, greatly reducing the microcontroller's resource usage. The original 1602 LCD required 7 IO ports to start and operate, while the Keyes I2C 1602 LCD module has a built-in Arduino IIC/I2C interface, saving 5 IO ports. It is compatible with the Arduino LCD library and is very easy to use.

An LCD is ideal for printing data and displaying numbers. It can display 32 characters (16x2). There is a blue potentiometer on the back of the Keyes I2C 1602 LCD module; turn it to adjust the contrast. When connecting it, make sure not to reverse the LCD's GND and VCC connections, or the LCD may be damaged.

#### 9.2 Module Information

|Operating voltage:|DC5V|I2C address:|0x27|Control interface:|I2C|
|-|-|-|-|-|-|
|Operating current:| 130mA|Operating temperature:|0°C ~ 45°C (recommended)|Driver chip:|PCF8574T|

|GND: A ground pin|VCC: A pin connected to the +5V power supply|SDA: A pin connected to SDA (or A4) for IIC communication|
|-|-|-|
|SCL: A pin connected to SCL (or A5) for IIC communication|Backlight (white text on a blue background)|Adjustable contrast|

#### 9.3 Components

|![](media/esp32.png)|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|I2C LCD1602 module *1|4P cable *1|USB cable *1|

#### 9.4 Module Wiring Diagram

Control pins of the I2C 1602 LCD module:

|I2C 1602 LCD module (SDA pin)|SDA|
|-|-|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home has already been assembled, so you do not need to remove and reassemble or reconnect the I2C 1602 LCD module. The wiring diagram is provided here again to make it easier for you to write the code!**

![](media/pjt9.png)

#### 9.5 Experiment Code for Displaying Strings on the Screen

```c
/*  
 * Project: lcd
 * Description: Display a string on the LCD
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C mylcd(0x27,16,2);

void setup(){
  mylcd.init();
  mylcd.backlight();
  mylcd.clear();
}

void loop(){
  mylcd.setCursor(0, 0);
  mylcd.print("hello");
  mylcd.setCursor(0, 1);
  mylcd.print("keyes"); 
}
```

#### 9.6 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully and the board is powered on, the first line of the LCD1602 displays hello, and the second line displays keyes.

![](media/image-09.jpg)

#### 9.7 Code Explanation

LiquidCrystal_I2C lcd (0x27,16,2): This LCD1602 can display 2 lines of 16 characters, and its LCD IIC address is 0x27

mylcd.init ()：LCD initialization function

mylcd.backlight ()：LCD clear-screen function

mylcd.print ("Hello, world!")：Content displayed on the LCD