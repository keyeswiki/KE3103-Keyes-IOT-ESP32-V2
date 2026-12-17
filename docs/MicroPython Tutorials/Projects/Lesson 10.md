### Lesson 10: Flammable Gas Detection

#### 10.1 Project Introduction

When the MQ-2 gas sensor detects a high concentration of flammable gas, the buzzer sounds an alarm and the display shows dangerous.

#### 10.2 Module Information

![](media/gas.png)

**(1) Component Overview**

**MQ-2 Analog Gas Sensor:** The gas-sensitive material used is tin dioxide (SnO2), which has low conductivity in clean air. When flammable gas is present in the environment around the sensor, its conductivity increases as the concentration of flammable gas in the air rises. A simple circuit can convert changes in conductivity into an output signal corresponding to the gas concentration.

The MQ-2 analog gas sensor is highly sensitive to propane and smoke, and is also ideal for detecting natural gas and other flammable vapors. This sensor can detect a variety of flammable gases and is a low-cost sensor suitable for many applications.

It is widely used in household gas leak alarms, industrial flammable gas alarms, and portable gas detectors.

In addition, after power is applied, an indicator on the sensor module lights up green. Adjust the blue potentiometer (**using a flat-head screwdriver**) until the other indicator (red) is at the threshold between off and on for maximum sensitivity.

![](media/gas1.png)

⚠️ **Important: The MQ-2 analog gas sensor must be heated for a while before use so that its output resistance and voltage are more accurate. However, the heating voltage should not be too high, or the internal signal wire may melt and break.**

**(2) Parameters**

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

⚠️ **Important:** The MQ-2 gas sensor has both digital and analog pins. In this project, we will connect only the sensor's digital pin (D pin) to IO23 to detect whether flammable gas is present.

|MQ-2 gas sensor (D pin)|io23|
|-|-|
|Passive buzzer (S pin)|io25|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home setup has already been assembled, so you do not need to take apart and reassemble or rewire the MQ-2 gas sensor, passive buzzer, and I2C 1602 LCD module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt10.png)

#### 10.5 Experiment Code 

Open the “Thonny” software, then click “This PC” → “D:” → “MicroPython Resources” → “MicroPython_Code”. Then double-click “Project_10_gas_lcd.py” with the left mouse button.

```python
# Author : www.keyes-robot.com

from time import sleep_ms, ticks_ms 
from machine import I2C, Pin, PWM 
from i2c_lcd import I2cLcd
import time

DEFAULT_I2C_ADDR = 0x27

i2c = I2C(scl=Pin(22), sda=Pin(21), freq=400000) 
lcd = I2cLcd(i2c, DEFAULT_I2C_ADDR, 2, 16)

gas = Pin(23, Pin.IN, Pin.PULL_UP)

buzzer = PWM(Pin(25))
buzzer.duty(0)

while True:
    gasVal = gas.value()  # Read the MQ-2 value
    print("gas =",gasVal) # Print it in the shell window
    #lcd.move_to(1, 1)
    #lcd.putstr('val: {}'.format(gasVal))
    if(gasVal == 1):
        lcd.clear()
        lcd.move_to(1, 0)
        lcd.putstr('Safety')
        buzzer.duty(0)
    else:
        lcd.clear()
        lcd.move_to(1, 0)
        lcd.putstr('dangerous')
        buzzer.duty(440) 
        time.sleep(0.1)
        buzzer.duty(0)
        time.sleep(0.1)
    time.sleep(0.1) #Delay 0.1 seconds
```

#### 10.6 Experiment Results

Connect the wires according to the wiring diagram. Connect the ESP32 mainboard to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button![](media/1305.png) to run the example code.

![](media/AB1.png)

After the example code starts running, you will see the following: the display shows safety under normal conditions. When the gas sensor detects a hazardous gas, such as a flammable alkane gas (use a lighter and gently press the gas-release lever without igniting it; for safety, you can also exhale toward the sensor), the buzzer sounds an alarm when the concentration reaches a certain level, and the display shows dangerous.

![Img](../../media/image-10.gif)

Click ![](media/1311.png)“Stop/Start Backend Process” to exit the program.