### Lesson 8: Fan

#### 8.1 Project Introduction

The 130 motor control module uses the HR1124S motor control chip. The HR1124S is a single-channel H-bridge driver chip designed for DC motor applications. Its H-bridge driver uses low-on-resistance PMOS and NMOS power transistors. The low on-resistance reduces power loss, allowing the chip to operate safely for longer. In addition, the HR1124S has low standby current and low quiescent operating current, making it suitable for toy applications.

This module is compatible with a variety of microcontroller boards, such as the Arduino series. The module has a built-in red, reverse-connection-proof terminal with 2.54 mm spacing. In this experiment, the motor's direction is controlled by the voltage polarity applied to the two signal terminals, IN+ and IN-. PWM output controls the fan speed, making the motor turn.

#### 8.2 Module Information

**(1) Component Information:**

The 130 motor control module uses the HR1124S motor control chip. The HR1124S is a single-channel H-bridge driver chip designed for DC motor applications. Its H-bridge driver uses low-on-resistance PMOS and NMOS power transistors. The low on-resistance reduces power loss, allowing the chip to operate safely for longer. In addition, the HR1124S has low standby current and low quiescent operating current, making it suitable for toy applications.

This module is compatible with a variety of microcontroller boards, such as the Arduino series. The module has a built-in red, reverse-connection-proof terminal with 2.54 mm spacing. In this experiment, the motor's direction is controlled by the voltage polarity applied to the two signal terminals, IN+ and IN-. PWM output controls the fan speed, making the motor turn.

![](media/motor-schematic-diagram.png)

|Operating voltage:|3.3-5V(DC)|Maximum current:|200mA (DC5V)|
|-|-|-|-|
|Maximum power:|1W|Control interface:|Two digital pins (digital input)|
|Operating temperature:|-10°C ~+50°C|Environmental compliance:|ROHS|

**(2) Control Method**

Two pins are needed to control the fan motor: one pin is IN+ and the other is IN-. The PWM value ranges from 0 to 255. The fan turns when the PWM outputs on the two pins have a certain difference.

|IN+ - INB- = -45|Clockwise rotation|
|-|-|
|IN+- IN- ;= 45|Counterclockwise rotation|
|IN+ == 0 , IN- == 0|Stop|

#### 8.3 Components

|![](media/esp32.png)|![](media/button.png)|![](media/motor.png)|![](media/fan2.png)|
|-|-|-|-|
|ESP32 Plus board *1|Buttons *2|130 motor module *1|Fan blade *1|
|![](media/4p.png)|![](media/3p.png)|![](media/usb.png)| |
|4-pin cable *1|3P cable *2|USB cable *1| |

#### 8.4 Module Wiring Diagram

Button 1 at position ⑦ (left side) of the wooden house and the control pins of the 130 motor module:

|Button 1 at position ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Motor module IN+ pin|io19|
|Motor module IN- pin|io18|

⚠️ **Important: The smart home has already been assembled. You do not need to remove and reassemble or reconnect the button module and 130 motor module. The wiring diagram is provided again here to make it easier for you to write the code!**

![](media/pjt8.png)

#### 8.5 Experiment Code 1: Controlling the Fan

Open the “Thonny” software, click “This PC” → “D:” → “MicroPython materials” → “MicroPython_Code”, then double-click “Project_08.1_fan.py” with the left mouse button.


```python
# Author : www.keyes-robot.com

from machine import Pin,PWM
import time
# Two motor pins
INA =PWM(Pin(19,Pin.OUT),10000,0)#INA corresponds to IN+
INB =PWM(Pin(18,Pin.OUT),10000,2)#INB corresponds to IN- 

try:
    while True:
        #Counterclockwise for 2 seconds
        INA.duty(0) #Duty cycle range: 0-1023
        INB.duty(700)
        time.sleep(2)
        #Stop for 1 second
        INA.duty(0)
        INB.duty(0)
        time.sleep(1)
        #Rotate clockwise for 2 seconds
        INA.duty(700)
        INB.duty(0)
        time.sleep(2)
        #Stop for 1 second
        INA.duty(0)
        INB.duty(0)
        time.sleep(1)
except:
    INA.duty(0)
    INB.duty(0)
    INA.deinit()
    INB.deinit()
```

#### 8.6 Experiment Results 1

Connect the wires according to the wiring diagram. Connect the ESP32 controller board to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to start running the example code.

![](media/AB1.png)

After the example code starts running, you will see the fan on the motor module rotate clockwise and counterclockwise.

![Img](../../media/image-08.gif)

Click ![](media/1311.png) “Stop/Start Backend Process” to exit the program.

#### 8.7 Experiment Code 2: Fan Button Switch

A simple fan that can be switched on and off with Button 1.

Open the “Thonny” software, click “This PC” → “D:” → “MicroPython materials” → “MicroPython_Code”, then double-click “Project_08.2_button_fan.py” with the left mouse button.

```python
# Author : www.keyes-robot.com

from machine import Pin,PWM
import time
# Two motor pins
INA =PWM(Pin(19,Pin.OUT),10000,0)##INA corresponds to IN+
INB =PWM(Pin(18,Pin.OUT),10000,2)#INB corresponds to IN-
button1 = Pin(4, Pin.IN, Pin.PULL_UP)
count = 0

try:
    while True:
        btnVal1 = button1.value()  # Read the value of Button 1
        if(btnVal1 == 0):
            time.sleep(0.01)
            while(btnVal1 == 0):
                btnVal1 = button1.value()
                if(btnVal1 == 1):
                    count = count + 1
                    print(count)
        val = count % 2
        if(val == 1):
            INA.duty(0) #Duty cycle range: 0-1023
            INB.duty(700)
        else:
            INA.duty(0)
            INB.duty(0)
except:
    INA.duty(0)
    INB.duty(0)
    INA.deinit()
    INB.deinit()
```

#### 8.8 Experiment Results 2

Connect the wires according to the wiring diagram. Connect the ESP32 controller board to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to start running the example code.

![](media/AB1.png)

After the example code starts running, press Button 1 at position ⑦ (left side) of the wooden house once to start the fan, then press Button 1 at the same position again to stop it.

![](media/image-08-1.gif)

Click ![](media/1311.png) “Stop/Start Backend Process” to exit the program.