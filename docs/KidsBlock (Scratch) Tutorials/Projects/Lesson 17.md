### Lesson 17: Voice-Enabled Rain Detection System

***Note: Spilling water on other sensors may cause a short circuit and device failure. Spilling water on batteries may cause them to overheat or explode. Please use the equipment with extra care, especially when children are using it; they must be supervised by an adult. To ensure safe operation, follow the relevant usage guidelines and safety regulations.***

#### 17.1 Project Introduction

This tutorial explains how to use a raindrop sensor, buzzer, I2C LCD1602 module, smart voice module, and ESP32 to create a rain detection system. When the sensor detects rain, the ESP32 can trigger various actions, such as sending a notification, activating a sprinkler, or turning on the buzzer. This system can be used to monitor rainfall in gardens or agricultural settings, or to detect leaks in roofs or buildings. The raindrop sensor can be easily connected to an ESP32 development board to create a simple and effective rain detection system.

When the raindrop sensor detects rain, it sends a signal to the ESP32 development board, which can trigger various actions. For example, a buzzer can sound an alarm to alert the user that it is raining, and the current rainfall percentage can be displayed on the I2C LCD1602 module. You can also speak commands such as “What is the current rainfall?” to the smart voice module. After receiving the corresponding command, the module can announce the current rainfall percentage. This feature is particularly useful for outdoor gardening or agriculture, allowing users to take necessary precautions and avoid overwatering plants.

In addition, a rain detection system using a raindrop sensor and ESP32 can detect leaks in roofs or buildings, helping to prevent damage caused by water intrusion. Overall, the raindrop sensor is a versatile and effective tool for detecting the presence of water in a variety of applications.

#### 17.2 Experiment Components

|![](media/esp32.png)|![](media/SU-03T-1.png)|![](media/stem.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|Smart voice module *1|Raindrop sensor *1|3P cable *2|
|![](media/lcd2.png)|![](media/buzzer.png)|![](media/4p.png)|![](media/usb.png)|
|I2C LCD1602 module *1|Passive buzzer *1|4P cable *2|USB cable *1|


#### 17.3 Module Wiring Diagram

Control pins for the smart voice module, passive buzzer, I2C LCD1602 module, and raindrop sensor:

|Raindrop sensor (S pin)|io26|
|-|-|
|Passive buzzer (S pin)|io25|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home system has already been assembled. You do not need to disassemble and reassemble or rewire the raindrop sensor, passive buzzer, I2C LCD1602 module, or smart voice module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt18.png)

#### 17.4 Experiment Code

**Note: You can set the threshold values in the code according to the actual conditions.**

![](media/pjtx24.png)

#### 17.5 Experiment Results

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board (ESP32 Dev Module) and appropriate serial port (COMxx), then click the button ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully and the device is powered on, the I2C LCD1602 display shows information about the current rainfall percentage (touch the detection area on the raindrop sensor with a damp hand). The higher the rainfall percentage detected by the raindrop sensor, the louder the buzzer alarm.

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it. The speaker will then play the response “How can I help you?”;

After waking the smart voice module, speak into the microphone and say a command such as “What is the current rainfall?” or “What is the current rain level?” The module will then announce: “Reading the current rainfall for you” + “The current rainfall is [percent] percent” + “the rainfall percentage calculated from the raindrop sensor’s analog value.”

![Img](../../media/image-17.gif)
