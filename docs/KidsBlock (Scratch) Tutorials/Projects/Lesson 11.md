### Lesson 11: Temperature and Humidity Meter

#### 11.1 Project Introduction

![](media/xht11-1.png)

The XHT11 temperature and humidity sensor (fully compatible with the DHT11) is a combined temperature and humidity sensor with calibrated digital signal output. Its accuracy is: humidity ±5%RH and temperature ±2℃; its measurement range is: humidity 5-95%RH and temperature -20~60℃. The XHT11 uses dedicated digital module acquisition and temperature and humidity sensing technologies to ensure high reliability and excellent long-term stability. The XHT11 includes a resistive humidity-sensing element and an NTC temperature-sensing element, making it well suited to temperature and humidity measurements where high accuracy and real-time response are not required.

The XHT11 has three pins: V, G, and S. S is the data output pin and uses serial communication.

#### 11.2 Module Information

![](media/dht11-schematic-diagram.png)

|Operating voltage:|3.3V-5V（DC）|
|-|-|
|Maximum operating current:|50mA|
|Maximum power:|0.25W|
|Control interface:|Digital bidirectional single-bus|
|Temperature range:|0-50℃（±2℃）|
|Humidity range:|20-90%RH（±5%RH）|
|Operating temperature:|-25℃~+60℃|

**XHT11 temperature and humidity sensor single-bus format definition:**

|Name|Single-bus format definition|
|-|-|
|Start signal|The microprocessor pulls the data bus (SDA) low for at least 18ms (no more than 30ms) to notify the sensor to prepare data.|
|Response signal|The sensor pulls the data bus (SDA) low for 83µs, then high for 87µs in response to the host's start signal.|
|Humidity|The high byte is the integer part of the humidity data, and the low byte is the fractional part of the humidity data.|
|Temperature|The high byte is the integer part of the temperature data, and the low byte is the fractional part. If Bit8 of the low byte is 1, the temperature is negative; otherwise, it is positive.|
|Checksum|Checksum = humidity high byte + humidity low byte + temperature high byte + temperature low byte|

**XHT11 temperature and humidity sensor data timing diagram:**

After the user host (MCU) sends a start signal, the XHT11
switches from low-power mode to high-speed mode. After the host's start signal ends, the XHT11
sends a response signal, transmits 40 bits of data, and triggers a measurement. The signal transmission is shown in the diagram.

![](media/dht11-diagram.png)

#### 11.3 Experiment Components

|![](media/esp32.png)|![](media/xht11.png)|![](media/3p.png)|
|-|-|-|
|ESP32 Plus mainboard *1|XHT11 sensor *1|3P cable *1|
|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)|
|I2C LCD1602 module *1|4P cable *1|USB cable *1|

#### 11.4 Module Wiring Diagram

Control pins for the XHT11 temperature and humidity sensor and I2C 1602 LCD module:

|XHT11 temperature and humidity sensor (S pin)|io17|
|-|-|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home setup is already assembled. There is no need to disassemble and reassemble or rewire the XHT11 temperature and humidity sensor and I2C 1602 LCD module. The wiring diagram is provided again here to make it easier for you to write the code!**

![](media/pjt11.png)

#### 11.5 Experiment Code

![](media/pjtx17.png)

#### 11.6 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully, power on the board. The LCD1602 displays the temperature as T = ** ℃ (the code uses C to represent ℃, because using ℃ directly in the code can cause garbled text) and the humidity as H = ** %RH. Blow a few breaths onto the temperature and humidity sensor, and you will see the temperature and humidity readings rise.

![Img](../../media/image-11.gif)