### Lesson 10: Combustible Gas Detection

#### 10.1 Project Introduction

When the MQ-2 gas sensor detects a high concentration of combustible gas, the buzzer sounds an alarm and the display shows dangerous.

#### 10.2 Module Information

![](media/gas.png)

**(1) Component Information**

**MQ-2 Analog Gas Sensor:** The gas-sensitive material used is tin dioxide (SnO2), which has low conductivity in clean air. When combustible gas is present in the sensor's environment, the sensor's conductivity increases as the concentration of combustible gas in the air increases. A simple circuit can convert changes in conductivity into an output signal corresponding to the gas concentration.

The MQ-2 analog gas sensor is highly sensitive to propane and smoke, and is also ideal for detecting natural gas and other combustible vapors. This sensor can detect various combustible gases and is a low-cost sensor suitable for a wide range of applications.

It is widely used in household gas leak alarms, industrial combustible gas alarms, and portable gas detection instruments.

In addition, after power is applied, an indicator on the sensor module lights up green. Adjust the blue potentiometer (**use a flat-head screwdriver**) until the other indicator (red) is at the threshold between off and on for maximum sensitivity.

![](media/gas1.png)

⚠️ **Important: The MQ-2 analog gas sensor must be heated for a while before use so that its output resistance and voltage are more accurate. However, the heating voltage should not be too high, or the internal signal wire may fuse.**

**(2) Parameters**

![](media/gas-schematic-diagram.png)

|Operating voltage:|3.3-5V|
|-|-|
|Operating current:|160mA (DC5V)|
|Operating temperature:|0°C ~ 40°C|
|Control interface:|Digital and analog output|
|Detection range:|300-10000ppm (combustible gases)|
|Concentration slope:|≤0.6(R3000ppm/R1000ppm C3H8)|
|Sensitivity:|Rs(in air)/Rs(1000ppm isobutane)≥5|
|Sensitive element surface resistance (Rs)|2KΩ-20KΩ(in 2000ppm C3H8 )|

#### 10.3 Experiment Components

|![](media/esp32.png)|![](media/gas.png)|![](media/buzzer.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|MQ2 sensor *1|Passive buzzer module *1|3P cable *1|
|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)| |
|I2C LCD1602 module *1|4P cable *2|USB cable *1| |

#### 10.4 Module Wiring Diagram

Control pins for the MQ-2 gas sensor, passive buzzer, and I2C 1602 LCD module:

⚠️ **Important: The MQ-2 gas sensor has both digital and analog pins. In this project, we will connect only the sensor's digital pin (D pin) to IO23 to detect whether combustible gas is present.**

|MQ-2 gas sensor (D pin)|io23|
|-|-|
|Passive buzzer (S pin)|io25|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Note: The smart home system has already been assembled. You do not need to disassemble and reassemble or reconnect the MQ-2 gas sensor, passive buzzer, and I2C 1602 LCD module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt10.png)

#### 10.5 Experiment Code

![](media/pjtx16.png)

#### 10.6 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button![](media/upload.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully and power is applied, the display shows safety under normal conditions. When the gas sensor detects a hazardous gas, such as a combustible alkane gas (use a lighter and gently press the gas release lever without igniting it; for safety, you can also breathe onto the sensor), the buzzer sounds an alarm once the gas reaches a certain concentration, and the display shows dangerous.

![Img](../../media/image-10.gif)