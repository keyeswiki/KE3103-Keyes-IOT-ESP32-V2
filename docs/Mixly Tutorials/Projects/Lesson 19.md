### Lesson 19  Voice-Controlled Temperature and Humidity System

#### 19.1 Project Introduction

This tutorial explains how to build an intelligent temperature and humidity control system using a temperature and humidity sensor, a fan module, a smart voice module, and an I2C LCD1602 module.

The system's temperature and humidity sensor measures the ambient temperature and humidity, and controls the fan for cooling as needed. When the temperature exceeds the set threshold, the system automatically turns on the fan to lower the ambient temperature below the set value. The system's I2C LCD1602 module displays the current temperature and humidity. You can also say commands such as “What is the current temperature?” and “What is the current humidity?” to the smart voice module. After receiving a matching command, the module announces the current temperature or humidity percentage. This system can automatically regulate ambient temperature and humidity, making it highly useful for projects that need environmental control.

This application uses single-wire communication to retrieve data from the XHT11 temperature and humidity sensor and display the temperature and humidity readings on the I2C LCD1602 module. It can also announce the detected temperature and humidity. When the temperature or humidity exceeds the set threshold, the fan module turns on to lower the temperature and protect plants and animals in the home. This type of module is easy to install and powerful. It supports speed adjustment using PWM and data transmission over a single-wire connection. Overall, this application is a practical solution that can help users monitor and control their home environment.

#### 19.2 Components

|![](media/esp32.png)|![](media/xht11.png)|![](media/SU-03T-1.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus Board *1|XHT11 Sensor *1|Smart Voice Module *1|3P Cable *1|
|![](media/lcd2.png)|![](media/motor.png)|![](media/4p.png)|![](media/usb.png)|
|I2C LCD1602 Module *1|130 Motor Module *1|4P Cable *3|USB Cable *1|

#### 19.3 Module Wiring Diagram

Control pins for the smart voice module, XHT11 temperature and humidity sensor, I2C LCD1602 module, and 130 motor module:

|XHT11 Temperature and Humidity Sensor (S pin)|io17|
|-|-|
|130 Motor Module (IN+ pin)|io18|
|130 Motor Module (IN- pin)|io19|
|Smart Voice Module (TXD pin)|io16|
|Smart Voice Module (RXD pin)|io27|
|I2C 1602 LCD Module (SDA pin)|SDA|
|I2C 1602 LCD Module (SCL pin)|SCL|

⚠️ **Important: The smart home system has already been assembled. You do not need to disassemble and reassemble or rewire the XHT11 temperature and humidity sensor, motor module, I2C LCD1602 module, or smart voice module. The wiring diagram is provided here to help you write the code!**

![](media/pjt20.png)

#### 19.4 Experimental Code 

⚠️ **Note: You can set the condition thresholds in the code according to your actual requirements.**

![](media/pjty26.png)

#### 19.5 Experimental Results 

Wire the components according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button ![](media/upload2.png) to upload the code. After the upload succeeds, the LCD1602 displays the ambient humidity and temperature readings detected by the XHT11 sensor in real time. When the air temperature is at least 28℃ or the air humidity is greater than 70%RH, the fan module turns on to cool and dehumidify the air. When the air temperature is below 28℃ and the air humidity is at most 70%RH, the fan module turns off. (The fan provides simulated cooling, so its cooling effect is limited.) This provides automatic temperature and humidity control for the farm while saving energy.

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it. The speaker will then play the reply “How can I help you?”;

After waking the smart voice module, speak into the microphone and say a command such as “What is the current temperature?” or “What is the temperature now?” The module will then announce “Reading the temperature for you” + “The current temperature is” + “the temperature detected by the XHT11 temperature and humidity sensor” + “degrees”;

Speak into the microphone and say a command such as “What is the current humidity?” or “What is the humidity now?” The module will then announce “Reading the humidity for you” + “The current humidity is” + “percent” + “the humidity detected by the XHT11 temperature and humidity sensor”.

![Img](../../media/image-19.gif)