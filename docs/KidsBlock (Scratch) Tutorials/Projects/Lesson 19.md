### Lesson 19  Voice-Controlled Temperature and Humidity System

#### 19.1 Project Introduction

This tutorial explains how to use a temperature and humidity sensor, fan module, smart voice module, and I2C LCD1602 module to build an intelligent temperature and humidity control system.

The system's temperature and humidity sensor measures the ambient temperature and humidity, and controls the fan to cool the environment as needed. When the temperature exceeds the set threshold, the system automatically turns on the fan to lower the ambient temperature below the set value. The I2C LCD1602 module displays the current temperature and humidity readings. You can also speak commands such as “What is the current temperature?” and “What is the current humidity?” to the smart voice module. After receiving the corresponding command, the module announces the current temperature and humidity percentage. This system automatically regulates ambient temperature and humidity, making it highly useful for projects that require environmental control.

This application uses single-wire communication to read data from the XHT11 temperature and humidity sensor and display the temperature and humidity readings on the I2C LCD1602 module. It can also announce the current temperature and humidity readings. When the temperature or humidity exceeds the set threshold, the fan module turns on to lower the temperature and protect plants and animals in the home. This module is easy to install and offers powerful functionality. It supports speed adjustment through PWM and data transmission through single-wire communication. Overall, this application is a practical solution that helps users monitor and control their home environment.

#### 19.2 Components

|![](media/esp32.png)|![](media/xht11.png)|![](media/SU-03T-1.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|XHT11 sensor *1|Smart voice module *1|3P cable *1|
|![](media/lcd2.png)|![](media/motor.png)|![](media/4p.png)|![](media/usb.png)|
|I2C LCD1602 module *1|130 motor module *1|4P cable *3|USB cable *1|

#### 19.3 Module Wiring Diagram

Control pins for the smart voice module, XHT11 temperature and humidity sensor, I2C LCD1602 module, and 130 motor module:

|XHT11 temperature and humidity sensor (S pin)|io17|
|-|-|
|130 motor module (IN+ pin)|io18|
|130 motor module (IN- pin)|io19|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home setup has already been assembled. You do not need to disassemble and reassemble or rewire the XHT11 temperature and humidity sensor, motor module, I2C LCD1602 module, or smart voice module. The wiring diagram is included here for your convenience when writing the code!**

![](media/pjt20.png)

#### 19.4 Experiment Code

⚠️ **Note: You can set the threshold values in the code according to your actual requirements.**

![](media/pjtx26.png)

#### 19.5 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the code uploads successfully and the system is powered on, the LCD1602 display shows the ambient humidity and temperature readings detected by the XHT11 sensor in real time. When the air temperature is at least 28℃ or the air humidity is above 70%RH, the fan module turns on to cool and dehumidify the environment. When the air temperature is below 28℃ and the air humidity is at most 70%RH, the fan module turns off (the fan provides simulated cooling, so its cooling effect is limited). This achieves automatic temperature and humidity control for a farm while saving energy.

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to activate it. The speaker then plays the response “How can I help you?”;

After waking the smart voice module, speak into the microphone and say a command such as “What is the current temperature?” or “What is the temperature now?” The module then announces “Reading the temperature for you” + “The current temperature is” + “the temperature detected by the XHT11 temperature and humidity sensor” + “degrees”;

Speak into the microphone and say a command such as “What is the current humidity?” or “What is the humidity now?” The module then announces “Reading the humidity for you” + “The current humidity is” + “the humidity reading detected by the XHT11 temperature and humidity sensor.”

![Img](../../media/image-19.gif)

