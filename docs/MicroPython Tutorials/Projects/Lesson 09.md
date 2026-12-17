### Lesson 9 LCD1602 Display

#### 9.1 Project Introduction

![](media/lcd.jpeg)

In modern society, people probably face screens more than anything else every day—computers, mobile phones, and all kinds of electronic products. Screens are one of the best ways for people to interact with electronic devices: they are intuitive and clear.

The Keyes I2C 1602 LCD module is a liquid crystal display module that can display 2 rows of 16 characters each. The LCD displays white text on a blue background and comes with an I2C communication module. When using it, you only need to connect it to the microcontroller's I2C interface, greatly conserving the microcontroller's resources. The original 1602 LCD required 7 IO ports to start and operate, while the Keyes I2C 1602 LCD module has a built-in Arduino IIC/I2C interface, saving 5 IO ports. It is compatible with the Arduino LCD library and is very easy to use.

An LCD is ideal for printing data and displaying numbers. It can display 32 characters (16x2). There is a blue potentiometer on the back of the Keyes I2C 1602 LCD module; turn it to adjust the contrast. When connecting the LCD, make sure not to reverse GND and VCC, or the LCD may be damaged.

#### 9.2 Module Information

|Operating voltage:|DC5V|I2C address:|0x27|Control interface:|I2C|
|-|-|-|-|-|-|
|Operating current:| 130mA|Operating ambient temperature:|0°C ~ 45°C (recommended)|Driver chip:|PCF8574T|

|GND: a pin connected to ground|VCC: a pin connected to the +5V power supply|SDA: a pin connected to SDA (or A4) for IIC communication|
|-|-|-|
|SCL: a pin connected to SCL (or A5) for IIC communication|Backlight (white text on a blue background)|Adjustable contrast|

#### 9.3 Components

|![](media/esp32.png)|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|I2C LCD1602 module *1|4P cable *1|USB cable *1|

#### 9.4 Module Wiring Diagram

Control pins of the I2C 1602 LCD module:

|I2C 1602 LCD module (SDA pin)|SDA|
|-|-|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home project is already assembled, so there is no need to disassemble and reassemble it or reconnect the I2C 1602 LCD module. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt9.png)

#### 9.5 Experiment Code for Displaying Text on the Screen

Open the “Thonny” software, then click “This PC” → “D:” → “Python Materials” → “Python_Code”. Then double-click “Project_09_lcd1602.py” with the left mouse button.

```python
# Author : www.keyes-robot.com

from time import sleep_ms, ticks_ms 
from machine import I2C, Pin 
from i2c_lcd import I2cLcd 

DEFAULT_I2C_ADDR = 0x27

i2c = I2C(scl=Pin(22), sda=Pin(21), freq=400000) 
lcd = I2cLcd(i2c, DEFAULT_I2C_ADDR, 2, 16)

lcd.move_to(1, 0)
lcd.putstr('Hello')
lcd.move_to(1, 1)
lcd.putstr('keyes')
```

#### 9.6 Experiment Results

Connect the wires according to the wiring diagram, then connect the ESP32 development board to the computer using a Micro USB data cable for power, and connect the external power supply. Then click the button![](media/1305.png); the example code will start running.

![](media/AB1.png)

After the example code starts running, you will see “hello” displayed on the first line of the LCD1602 and “keyes” on the second line.

![](media/WHAB1.png)

![](media/image-09.jpg)

Click![](media/1311.png)“Stop/Start Backend Process” to exit the program.