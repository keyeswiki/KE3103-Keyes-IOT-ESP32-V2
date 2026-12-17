### Lesson 8: Fan

#### 8.1 Project Introduction

The 130 motor control module uses the HR1124S motor control chip. The HR1124S is a single-channel H-bridge driver chip for DC motor applications. Its H-bridge driver section uses PMOS and NMOS power transistors with low on-resistance. The low on-resistance minimizes power loss, allowing the chip to operate safely for longer. In addition, the HR1124S has low standby current and low quiescent operating current, making it suitable for toy applications.

This module is compatible with various microcontroller boards, such as Arduino boards. The module has a red, reverse-connection-protected terminal block with a 2.54mm pitch. In this experiment, the motor's direction is controlled by the voltage polarity applied to the two signal terminals, IN+ and IN-. PWM output controls the fan speed, making the motor turn.

#### 8.2. Module Information

**(1) Component Overview:**

The 130 motor control module uses the HR1124S motor control chip. The HR1124S is a single-channel H-bridge driver chip for DC motor applications. Its H-bridge driver section uses PMOS and NMOS power transistors with low on-resistance. The low on-resistance minimizes power loss, allowing the chip to operate safely for longer. In addition, the HR1124S has low standby current and low quiescent operating current, making it suitable for toy applications.

This module is compatible with various microcontroller boards, such as Arduino boards. The module has a red, reverse-connection-protected terminal block with a 2.54mm pitch. In this experiment, the motor's direction is controlled by the voltage polarity applied to the two signal terminals, IN+ and IN-. PWM output controls the fan speed, making the motor turn.

![](media/motor-schematic-diagram.png)

|Operating voltage:|3.3-5V(DC)|Maximum current:|200mA (DC5V)|
|-|-|-|-|
|Maximum power:|1W|Control interface:|Two digital pins (digital input)|
|Operating temperature:|-10°C ~+50°C|Environmental compliance:|ROHS|

**(2) Control Method**

Two pins are required to control the fan motor: one pin is IN+ and the other is IN-. The PWM value range is 0~255. The fan turns when the PWM outputs on the two pins have a nonzero difference.

|IN+ - INB- = -45|Clockwise rotation|
|-|-|
|IN+- IN- ;= 45|Counterclockwise rotation|
|IN+ == 0 , IN- == 0|Stop|

#### 8.3 Experiment Components

|![](media/esp32.png)|![](media/button.png)|![](media/motor.png)|![](media/fan2.png)|
|-|-|-|-|
|ESP32 Plus board *1|Button *2|130 motor module *1|Fan blade *1|
|![](media/4p.png)|![](media/3p.png)|![](media/usb.png)||
|4P cable *1|3P cable *2|USB cable *1||

#### 8.4 Module Wiring Diagram

Button 1 at position ⑦ (left) on the wooden house, Button 2 at position ⑨ (right) on the wooden house, and the control pins of the 130 motor module:

|Button 1 at position ⑦ (left) on the wooden house (S pin)|io4|
|-|-|
|Button 2 at position ⑨ (right) on the wooden house (S pin)|io32|
|Motor module IN+ pin|io19|
|Motor module IN- pin|io18|

⚠️ **Important: The smart home has already been assembled. You do not need to disassemble and reassemble or rewire the button modules and 130 motor module. The wiring diagram is provided here again for your convenience when writing code!**

![](media/pjt8.png)

#### 8.5 Experiment Code 1: Controlling the Fan

Control the fan's direction and speed.

![](media/pjtx13.png)

#### 8.6 Experiment Results 1

Wire the components according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button ![](media/upload.png) to upload the example code to the ESP32 controller board. After the code uploads successfully, power on the board. You will see the fan rotate clockwise and counterclockwise at different speeds.

![Img](../../media/image-08.gif)

#### 8.7 Experiment Code 2: Using Buttons to Control the Fan

This simple fan is switched on and off with Button 1 at position ⑦ (left) on the wooden house, while Button 2 at position ⑨ (right) controls the fan speed.

![](media/pjtx14.png)

#### 8.89 Experiment Results 2

Wire the components according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button ![](media/upload.png) to upload the example code to the ESP32 controller board. After the code uploads successfully, power on the board. First, press Button 1 at position ⑦ (left) on the wooden house to start the fan. Then press Button 2 at position ⑨ (right) to adjust the speed. Finally, press Button 1 at position ⑦ (left) to stop the fan.

![Img](../../media/image-08-1.gif)