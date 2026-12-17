### Lesson 6: Automatic Doors and Windows

#### 6.1 Project Overview

When building a smart home, we often attach servos to doors, windows, and other fixtures. The servos can then turn to open or close the doors and windows, making home life smarter. An automatic door or window needs an actuator, so we use a 180-degree servo. Adding sensors makes the system even more automated. For example, a raindrop sensor can automatically close a window when it rains, while an RFID reader can enable card-based door access.

#### 6.2 About Servos

**Servo:** A servo is a position-control actuator consisting mainly of a housing, circuit board, coreless motor, gears, and a position detector. It works by receiving a signal from a receiver or microcontroller. Inside the servo, a reference circuit generates a reference signal with a period of 20 ms and a width of 1.5 ms. The servo compares the received DC offset voltage with the potentiometer voltage and produces a voltage difference. An IC on the circuit board determines the direction of rotation and drives the coreless motor. The motor's power is transmitted through reduction gears to the servo arm, while the position detector sends back a signal to determine whether the target position has been reached. Servos are suitable for control systems that require continuously adjustable angles and the ability to hold a position. When the motor rotates at a constant speed, the reduction gear train turns the potentiometer until the voltage difference reaches 0, at which point the motor stops.

Servos are available in many specifications, but they all have three wires: brown, red, and orange (wire colors may vary by brand). Brown is GND, red is the positive power supply, and orange is the signal wire.

![](media/servo1.png)

The servo system is controlled by pulses of variable width, transmitted over the orange control wire. Typically, the reference signal period for PWM servo control is 20 ms (50 Hz). In theory, the pulse width should be between 1 ms and 2 ms, corresponding to a servo angle of 0° to 180°. In practice, however, the pulse width range for many servos is 0.5 ms to 2.5 ms; you may need to calibrate it yourself.

![](media/servo2.png)

Testing shows that the servo pulse range is 0.65 ms~2.5 ms. The control relationship for a 180-degree servo is as follows:

|High-level duration|Servo angle|Reference signal period (20ms)|
|-|-|-|
|0.65ms|0 degrees|0.65ms high + 19.35ms low|
|1.5ms|90 degrees|1.5ms high + 18.5ms low|
|2.5ms|180 degrees|2.5ms high + 17.5ms low|

**Servo specifications:**

|Operating voltage:|DC 4.8V〜6V|Operating angle range:|Approximately 180°(at 500→2500μsec)|
|-|-|-|-|
|Pulse width range:|500→2500 μsec|Dimensions:|22.9*12.2*30mm|

|No-load speed:|0.12±0.01 sec/60 degrees (DC 4.8V) 0.1±0.01 sec/60 degrees (DC 6V)|
|-|-|
|No-load current:|200±20mA (DC 4.8V) 220±20mA (DC 6V)|
|Stall torque:|1.3±0.01kg·cm (DC 4.8V) 1.5±0.1kg·cm (DC 6V)|
|Stall current:|≦850mA (DC 4.8V) ≦1000mA (DC 6V)|
|Standby current:|3±1mA (DC 4.8V) 4±1mA (DC 6V)|
|Weight:|9±1g (without servo horn)|
|Operating temperature:|-30℃~60℃|

#### 6.3 Required Components

|![](media/esp32.png)|![](media/stem.png)|![](media/servo.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus mainboard *1|Raindrop sensor module *1|180-degree servo *2|3P cable *1|USB cable *1|

#### 6.4 Module Wiring Diagram

Control pins for the raindrop sensor, window servo, and door servo:

|Window servo (orange-yellow wire pin)|io5|
|-|-|
|Door servo (orange-yellow wire pin)|io13|
|Raindrop sensor (S pin)|io34|

⚠️ **Important: The smart home setup is already assembled. You do not need to remove and reassemble or rewire the raindrop sensor and servos. The wiring diagram is provided again here to make it easier for you to write the code!**

![](media/pjt6.png)

#### 6.5 Experiment Code 1: Move the Door Back and Forth

![](media/pjty9.png)

#### 6.6 Experiment Results 1

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and appropriate serial port (COMxx), then click the button ![](media/upload2.png) to upload the example code to the ESP32 mainboard. Once the example code has uploaded successfully, power on the board. The “smart home door” will rotate back and forth from 0 to 180 degrees, moving one degree every 15ms.

![Img](../../media/image-06.gif)

#### 6.7 Experiment Code 2: Automatically Close the Window When It Rains

Use a window servo together with a raindrop sensor to build a device that automatically closes the window when it rains.

**Raindrop sensor:** This is an analog input sensor. The greater the area of its detection surface covered by water, the higher the value it returns (range: 0~4096).

![](media/pjty10.png)

#### 6.8 Experiment Results 2

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and appropriate serial port (COMxx), then click the button ![](media/upload2.png) to upload the example code to the ESP32 mainboard. Once the example code has uploaded successfully, the window will begin to open automatically. Then touch the raindrop sensor with a damp hand (when the analog value is >1500), and the window will close.

![Img](../../media/image-06-1.gif)