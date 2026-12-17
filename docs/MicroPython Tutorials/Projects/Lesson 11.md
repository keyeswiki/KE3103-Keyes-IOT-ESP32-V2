### Lesson 11: Temperature and Humidity Meter

#### 11.1 Project Introduction

![](media/xht11-1.png)

The XHT11 temperature and humidity sensor (fully compatible with the DHT11) is a combined temperature and humidity sensor with calibrated digital signal output. Its accuracy is ±5%RH for humidity and ±2℃ for temperature; its measurement ranges are 5–95%RH for humidity and -20~60℃ for temperature. The XHT11 uses dedicated digital-module acquisition and temperature and humidity sensing technologies to ensure high reliability and excellent long-term stability. The sensor includes a resistive humidity-sensing element and an NTC temperature-sensing element, making it suitable for temperature and humidity measurements where high accuracy and real-time response are not required.

The XHT11 has three pins: V, G, and S. The S pin is the data output pin and uses serial communication.

#### 11.2 Module Information

![](media/dht11-schematic-diagram.png)

|Operating voltage:|3.3V-5V (DC)|
|-|-|
|Maximum operating current:|50mA|
|Maximum power:|0.25W|
|Control interface:|Digital bidirectional single-bus|
|Temperature range:|0-50℃ (±2℃)|
|Humidity range:|20-90%RH (±5%RH)|
|Operating temperature:|-25℃~+60℃|

**XHT11 temperature and humidity sensor single-bus format definition:**

|Name|Single-bus format definition|
|-|-|
|Start signal|The microprocessor pulls the data bus (SDA) low for at least 18ms (no more than 30ms) to notify the sensor to prepare data.|
|Response signal|The sensor pulls the data bus (SDA) low for 83µs, then high for 87µs to respond to the host's start signal.|
|Humidity|The high byte contains the integer part of the humidity value, and the low byte contains the fractional part.|
|Temperature|The high byte contains the integer part of the temperature value, and the low byte contains the fractional part. If Bit8 of the temperature low byte is 1, the temperature is negative; otherwise, it is positive.|
|Checksum|Checksum = humidity high byte + humidity low byte + temperature high byte + temperature low byte|

**XHT11 temperature and humidity sensor data timing diagram:**

After the user host (MCU) sends a start signal, the XHT11
switches from low-power mode to high-speed mode. After the host's start signal ends, the XHT11
sends a response signal, outputs 40 bits of data, and triggers one measurement. The signal transmission is shown in the figure.

![](media/dht11-diagram.png)

#### 11.3 Components

|![](media/esp32.png)|![](media/xht11.png)|![](media/3p.png)|
|-|-|-|
|ESP32 Plus board *1|XHT11 sensor *1|3P cable *1|
|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)|
|I2C LCD1602 module *1|4P cable *1|USB cable *1|

#### 11.4 Module Wiring Diagram

Control pins for the XHT11 temperature and humidity sensor and I2C 1602 LCD module:

|XHT11 temperature and humidity sensor (S pin)|io17|
|-|-|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home project has already been assembled. You do not need to disassemble and reassemble or rewire the XHT11 temperature and humidity sensor and I2C 1602 LCD module. The wiring diagram is provided again here to make it easier for you to write the code!**

![](media/pjt11.png)

#### 11.5 Experiment Code

Open the “Thonny” software, then click “This PC” → “D:” → “MicroPython Materials” → “MicroPython_Code”. Then double-click “Project_11_XHT11.py” with the left mouse button.


```python
# Author : www.keyes-robot.com

# Import the machine, time, and dht modules
import machine
import time
import dht
from time import sleep_ms, ticks_ms 
from machine import I2C, Pin 
from i2c_lcd import I2cLcd 

# Associate the DHT11 with pin 17.
DHT = dht.DHT11(machine.Pin(17))

DEFAULT_I2C_ADDR = 0x27

i2c = I2C(scl=Pin(22), sda=Pin(21), freq=400000) 
lcd = I2cLcd(i2c, DEFAULT_I2C_ADDR, 2, 16)

while True:
    DHT.measure() # Take one measurement with the DHT11.
   # Call the DHT's built-in functions to get the temperature and humidity readings and print them in “Shell”.
    print('temperature:',DHT.temperature(),'℃','humidity:',DHT.humidity(),'%')
    lcd.move_to(1, 0) 
    lcd.putstr('Temp:{}C'.format(DHT.temperature()))
    lcd.move_to(1, 1)
    lcd.putstr('Hum:{}%RH'.format(DHT.humidity()))
    time.sleep_ms(500)
```

#### 11.6 Experiment Results

Connect the wires according to the wiring diagram, connect the ESP32 controller board to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to start running the sample code.

![](media/AB1.png)

After the sample code starts running, you will see the LCD1602 display show the temperature value, T = \*\* ℃ (the code uses C to represent ℃ because using ℃ directly in the code may cause garbled text), and the humidity value, H = \*\* %RH. Breathe onto the temperature and humidity sensor a few times, and you will see the temperature and humidity readings increase.

![Img](../../media/image-11.gif)

Click ![](media/1311.png)“Stop/Start Backend Process” to exit the program.