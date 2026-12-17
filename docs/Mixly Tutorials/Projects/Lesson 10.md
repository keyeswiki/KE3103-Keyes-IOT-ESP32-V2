### Lesson 10: Flammable Gas Detection

#### 10.1 Project Introduction

When the MQ-2 gas sensor detects a high concentration of flammable gas, the buzzer sounds an alarm and the display shows dangerous.

#### 10.2 Module Information

![](media/gas.png)

**(1) Component Basics**

**MQ-2 Analog Gas Sensor:** The gas-sensitive material used is tin dioxide (SnO2), which has low conductivity in clean air. When flammable gas is present in the environment around the sensor, its conductivity increases as the concentration of flammable gas in the air rises. A simple circuit can convert changes in conductivity into an output signal corresponding to the gas concentration.

The MQ-2 analog gas sensor is highly sensitive to propane and smoke, and is also well suited to detecting natural gas and other combustible vapors. This sensor can detect a variety of flammable gases and is a low-cost sensor suitable for many applications.

Widely used in household gas leak alarms, industrial combustible gas alarms, and portable gas detectors.

In addition, after power-up, an indicator on the sensor module lights green. Adjust the blue potentiometer (**use a flat-head screwdriver**) until the other indicator (which lights red) is at the threshold between off and on; sensitivity is then highest.

![](media/gas1.png)

⚠️ **Important: The MQ-2 analog gas sensor must be preheated for a while before use to ensure more accurate resistance and voltage readings. However, the heating voltage should not be too high, or the internal signal wire may melt.**

**(2) Specifications**

![](media/gas-schematic-diagram.png)

|Operating voltage:|3.3-5V|
|-|-|
|Operating current:|160mA (DC5V)|
|Operating temperature:|0°C ~ 40°C|
|Control interface:|Digital, analog output|
|Detection range:|300-10000ppm (flammable gases)|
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

⚠️ **Important: The MQ-2 gas sensor has both digital and analog pins. In this project, we will connect only the sensor's digital pin (D pin) to IO23 to detect whether flammable gas is present.**

|MQ-2 gas sensor (D pin)|io23|
|-|-|
|Passive buzzer (S pin)|io25|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home system is already assembled, so you do not need to disassemble and reassemble or rewire the MQ-2 gas sensor, passive buzzer, and I2C 1602 LCD module. The wiring diagram is included again here for your convenience when writing the code!**

![](media/pjt10.png)

#### 10.5 Experiment Code 

![](media/pjty16.png)

#### 10.6 Experiment Results

Connect the wires according to the wiring diagram and connect the external power supply. Select the correct board type (ESP32 Dev Module) and appropriate serial port (COMxx), then click the button![](media/upload2.png)to upload the example code to the ESP32 board. After the example code has uploaded successfully, power on the board. The screen displays safety during normal operation. When the gas sensor detects a hazardous gas, such as a flammable alkane gas (use a lighter and gently press the gas release lever without igniting it; for safety, you can also exhale toward the sensor), the buzzer sounds an alarm when the gas reaches a certain concentration, and the display shows dangerous.

![Img](../../media/image-10.gif)