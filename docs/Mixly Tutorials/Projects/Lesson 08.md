### Lesson 8: Fan

#### 8.1 Project Introduction

The 130 motor control module uses the HR1124S motor control chip. The HR1124S is a single-channel H-bridge driver designed for DC motor applications. Its H-bridge driver section uses PMOS and NMOS power transistors with low on-resistance. The low on-resistance reduces power loss, allowing the chip to operate safely for longer. In addition, the HR1124S has low standby and quiescent operating currents, making it suitable for toy applications.

This module is compatible with various microcontroller boards, such as the Arduino series. The module features a red, reverse-polarity-protected terminal block with a 2.54 mm pitch. In this experiment, the motor's direction is controlled by the voltage polarity applied to the two signal terminals, IN+ and IN-. PWM output controls the fan speed, causing the motor to turn.

#### 8.2 Module Information

**(1) Component Information:**

The 130 motor control module uses the HR1124S motor control chip. The HR1124S is a single-channel H-bridge driver designed for DC motor applications. Its H-bridge driver section uses PMOS and NMOS power transistors with low on-resistance. The low on-resistance reduces power loss, allowing the chip to operate safely for longer. In addition, the HR1124S has low standby and quiescent operating currents, making it suitable for toy applications.

This module is compatible with various microcontroller boards, such as the Arduino series. The module features a red, reverse-polarity-protected terminal block with a 2.54 mm pitch. In this experiment, the motor's direction is controlled by the voltage polarity applied to the two signal terminals, IN+ and IN-. PWM output controls the fan speed, causing the motor to turn.

![](media/motor-schematic-diagram.png)

|Operating voltage:|3.3-5V(DC)|Maximum current:|200mA (DC5V)|
|-|-|-|-|
|Maximum power:|1W|Control interface:|Two digital pins (digital input)|
|Operating temperature:|-10°C ~+50°C|Environmental compliance:|ROHS|

**(2) Control Method**

Two pins are required to control the fan motor: one pin is IN+ and the other is IN-. The PWM value ranges from 0 to 255. The fan turns when the PWM outputs on the two pins have a nonzero difference.

|IN+ - INB- = -45|Rotate clockwise|
|-|-|
|IN+- IN- ;= 45|Rotate counterclockwise|
|IN+ == 0 , IN- == 0|Stop|

#### 8.3 Experiment Components

|![](media/esp32.png)|![](media/button.png)|![](media/motor.png)|![](media/fan2.png)|
|-|-|-|-|
|ESP32 Plus board *1|Buttons *2|130 motor module *1|Fan blade *1|
|![](media/4p.png)|![](media/3p.png)|![](media/usb.png)| |
|4P cable *1|3P cable *2|USB cable *1| |

#### 8.4 Module Wiring Diagram

Button 1 at position ⑦ (left side) of the wooden house, button 2 at position ⑨ (right side) of the wooden house, and the control pins of the 130 motor module:

|Button 1 at position ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Button 2 at position ⑨ (right side) of the wooden house (S pin)|io32|
|Motor module IN+ pin|io19|
|Motor module IN- pin|io18|

⚠️ **Important: The smart home has already been assembled. You do not need to disassemble and reassemble the button module or the 130 motor module, or redo the wiring. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt8.png)

#### 8.5 Experiment Code 1: Controlling the Fan

Control the fan's direction and speed.

![](media/pjty13.png)

#### 8.6 Experiment Results 1

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload2.png) to upload the example code to the ESP32 board. After the example code uploads successfully, power on the board. You will see the fan rotate clockwise and counterclockwise at different speeds.

![Img](../../media/image-08.gif)

#### 8.7 Experiment Code 2: Using Buttons to Control the Fan

This simple fan is switched on and off with button 1 at position ⑦ (left side) of the wooden house, while button 2 at position ⑨ (right side) controls the fan speed.

![](media/pjty14.png)

#### 8.8 Experiment Results 2

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload2.png) to upload the example code to the ESP32 board. After the example code uploads successfully, power on the board. First, press button 1 at position ⑦ (left side) of the wooden house; the fan starts rotating. Then press button 2 at position ⑨ (right side) of the wooden house to adjust the speed. You can select different fan speeds. Finally, press button 1 at position ⑦ (left side) of the wooden house to stop the fan.

![Img](../../media/image-08-1.gif)