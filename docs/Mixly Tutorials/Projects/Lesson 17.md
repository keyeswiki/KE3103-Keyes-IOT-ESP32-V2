### Lesson 17: Voice-Controlled Rain Detection System

***Note: Water spilled on other sensors may cause a short circuit and device failure. Spilling water on batteries may cause them to overheat or explode. Use the device with extra care, especially when children are using it; they must be supervised by a parent or guardian. To ensure safe operation, follow the relevant user guides and safety guidelines.***

#### 17.1 Project Overview

This tutorial explains how to use a raindrop sensor, buzzer, I2C LCD1602 module, voice recognition module, and ESP32 to create a rain detection system. When the sensor detects rain, the ESP32 can trigger various actions, such as sending a notification, activating a sprinkler, or turning on a buzzer. This system can be used to monitor rainfall in gardens or agricultural settings, or to detect leaks in roofs or buildings. The raindrop sensor can be easily connected to an ESP32 development board to create a simple and effective rain detection system.

When the raindrop sensor detects rain, it sends a signal to the ESP32 development board, which can trigger various actions. For example, a buzzer can sound an alarm to alert the user that it is raining, and the current rainfall percentage can be displayed on the I2C LCD1602 module. The user can also say command phrases such as “What is the current rainfall?” to the voice recognition module. After receiving the corresponding command, the module can announce the current rainfall percentage. This feature is especially useful for outdoor gardening or agriculture, allowing users to take the necessary precautions to avoid overwatering plants.

In addition, a rain detection system using a raindrop sensor and ESP32 can detect leaks in roofs or buildings, helping to prevent damage caused by water intrusion. Overall, the raindrop sensor is a versatile and effective tool for detecting the presence of water in a variety of applications.

#### 17.2 Components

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

⚠️ **Important: The smart home device has already been assembled. There is no need to disassemble and reassemble or rewire the raindrop sensor, passive buzzer, I2C LCD1602 module, or smart voice module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt18.png)

#### 17.4 Experiment Code


**Note: You can set the condition threshold in the code according to your actual needs.**

![](media/pjty24.png)

#### 17.5 Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button ![](media/upload2.png) to upload the code. After the code uploads successfully, the I2C LCD1602 display shows information about the current rainfall percentage (touch the sensing area on the raindrop sensor with a wet finger). The higher the rainfall percentage detected by the raindrop sensor, the louder the buzzer alarm.

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it. The speaker will then play the response “How can I help you?”;

After the smart voice module wakes up, speak into the microphone and say a command such as “What is the current rainfall?” or “What is the rainfall now?” The module will then announce: “Reading the current rainfall for you” + “The current rainfall is [number] percent” + “[the rainfall percentage calculated from the raindrop sensor's analog reading].”

![Img](../../media/image-17.gif)
