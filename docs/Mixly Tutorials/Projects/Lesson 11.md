### Lesson 11: Temperature and Humidity Monitor

#### 11.1 Project Introduction

![](media/xht11-1.png)

The XHT11 temperature and humidity sensor (fully compatible with the DHT11) is a combined temperature and humidity sensor with calibrated digital signal output. Its accuracy is ±5% RH for humidity and ±2℃ for temperature; its measurement ranges are 5–95% RH for humidity and -20~60℃ for temperature. The XHT11 uses dedicated digital module acquisition and temperature and humidity sensing technologies to ensure high reliability and excellent long-term stability. It includes a resistive humidity-sensing element and an NTC temperature-sensing element, making it suitable for temperature and humidity measurements where high accuracy and real-time response are not required.

The XHT11 has three pins: V, G, and S. S is the data output pin and uses serial communication.

#### 11.2 Module Information

![](media/dht11-schematic-diagram.png)

|Operating voltage:|3.3V-5V (DC)|
|-|-|
|Maximum operating current:|50mA|
|Maximum power:|0.25W|
|Control interface:|Digital bidirectional single bus|
|Temperature range:|0-50℃ (±2℃)|
|Humidity range:|20-90%RH (±5%RH)|
|Operating temperature:|-25℃~+60℃|

**Single-bus protocol definition for the XHT11 temperature and humidity sensor:**

|Name|Single-bus protocol definition|
|-|-|
|Start signal|The microprocessor pulls the data bus (SDA) low for at least 18ms (no more than 30ms) to notify the sensor to prepare data.|
|Response signal|The sensor pulls the data bus (SDA) low for 83µs, then high for 87µs to respond to the host's start signal.|
|Humidity|The high byte contains the integer part of the humidity value, and the low byte contains the fractional part.|
|Temperature|The high byte contains the integer part of the temperature value, and the low byte contains the fractional part. If Bit8 of the low byte is 1, the temperature is negative; otherwise, it is positive.|
|Checksum|Checksum = humidity high byte + humidity low byte + temperature high byte + temperature low byte|

**XHT11 temperature and humidity sensor data timing diagram:**

After the user host (MCU) sends a start signal, the XHT11
switches from low-power mode to high-speed mode. After the host's start signal ends, the XHT11
sends a response signal, transmits 40 bits of data, and triggers a measurement. The signal transmission is shown in the figure.

![](media/dht11-diagram.png)

#### 11.3 Experiment Components

|![](media/esp32.png)|![](media/xht11.png)|![](media/3p.png)|
|-|-|-|
|ESP32 Plus board *1|XHT11 sensor* 1|3P cable *1|
|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)|
|I2C LCD1602 module *1|4P female cable *1|USB cable *1|

#### 11.4 Module Wiring Diagram

Control pins for the XHT11 temperature and humidity sensor and I2C 1602 LCD module:

|XHT11 temperature and humidity sensor (S pin)|io17|
|-|-|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home system has already been assembled. You do not need to remove and reassemble or reconnect the XHT11 temperature and humidity sensor and I2C 1602 LCD module. The wiring diagram is provided again here to make it easier for you to write the code!**

![](media/pjt11.png)

#### 11.5 Experiment Code

![](media/pjty17.png)

#### 11.6 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload2.png) to upload the example code to the ESP32 board. After the code uploads successfully and the board is powered on, the LCD1602 displays the temperature as T = \*\* ℃ (the code uses C to represent ℃ because using ℃ directly in code can cause garbled text) and the humidity as H = \*\* %RH. Blow a few breaths toward the temperature and humidity sensor, and you will see the readings rise.

![Img](../../media/image-11.gif)