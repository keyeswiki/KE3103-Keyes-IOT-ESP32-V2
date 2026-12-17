### Lesson 6: Automatic Doors and Windows

#### 6.1 Project Introduction

When building a smart home, we often attach servos to doors, windows, and other fixtures. The servos can then turn to open or close them, adding smart functionality to the home. An automatic door or window needs an actuator, so we use a 180-degree servo. Adding sensors makes it even more automated. For example, adding a raindrop sensor can automatically close the window when it rains, while adding an RFID reader can enable card-based door access.

#### 6.2 Servo Information

**Servo:** A servo is a position-control actuator consisting mainly of a housing, circuit board, coreless motor, gears, and position sensor. It works by receiving a signal from a receiver or microcontroller. An internal reference circuit generates a reference signal with a 20 ms period and a 1.5 ms pulse width. The servo compares the received DC offset voltage with the potentiometer voltage to obtain a voltage difference. An IC on the circuit board determines the direction of rotation, then drives the coreless motor. The gears transmit the motor's power to the servo horn, while the position sensor returns a signal to indicate whether the target position has been reached. Servos are suitable for control systems that require the angle to change continuously and remain at a set position. When the motor runs at a constant speed, the gear train turns the potentiometer until the voltage difference reaches zero, at which point the motor stops.

Servos are available in many specifications, but they all have three wires: brown, red, and orange (colors may vary by manufacturer). Brown is GND, red is the positive power supply, and orange is the signal wire.

![](media/servo1.png)

A servo is controlled by pulses of variable width, transmitted over the orange control wire. Typically, the reference signal period for PWM servo control is 20 ms (50 Hz). In theory, the pulse width should be between 1 ms and 2 ms, corresponding to servo angles from 0° to 180°. In practice, however, many servos use a pulse-width range of 0.5 ms to 2.5 ms. You may need to determine the actual range through testing.

![](media/servo2.png)

Testing shows that the servo's pulse range is 0.65 ms to 2.5 ms. The control relationship for a 180-degree servo is as follows:

|Pulse width|Servo angle|Reference signal period (20 ms)|
|-|-|-|
|0.65ms|0 degrees|0.65ms high + 19.35ms low|
|1.5ms|90 degrees|1.5ms high + 18.5ms low|
|2.5ms|180 degrees|2.5ms high + 17.5ms low|

**Servo specifications:**

|Operating voltage:|DC 4.8V〜6V|Operating angle range:|Approximately 180° (at 500→2500μsec)|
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

#### 6.3 Components

|![](media/esp32.png)|![](media/stem.png)|![](media/servo.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus mainboard *1|Raindrop sensor module *1|180-degree servo *2|3P cable *1|USB cable *1|

#### 6.4 Module Wiring Diagram

Control pins for the raindrop sensor, window servo, and door servo:

|Window servo (orange/yellow wire pin)|io5|
|-|-|
|Door servo (orange/yellow wire pin)|io13|
|Raindrop sensor (S pin)|io34|

⚠️ **Important: The smart home assembly is already complete. There is no need to remove and reinstall or reconnect the raindrop sensor and servos. The wiring diagram is provided here to help you write the code!**

![](media/pjt6.png)

#### 6.5 Experiment Code 1: Rotate the Door Back and Forth 

![](media/pjtx9.png)

#### 6.6 Experiment Results 1

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the code uploads successfully and the power is turned on, the “smart home door” will rotate back and forth from 0 to 180 degrees, turning one degree every 15 ms.

![Img](../../media/image-06.gif)

#### 6.7  Experiment Code 2: Automatically Close the Window When It Rains  

Use the window servo with the raindrop sensor to build a device that automatically closes the window when it rains.

**Raindrop sensor:** This is an analog input sensor. The larger the area of the detection surface covered by water, the higher the returned value (range: 0–4096).

![](media/pjtx10.png)

#### 6.8 Experiment Results 2

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the code uploads successfully and the power is turned on, the window will open automatically. Then touch the raindrop sensor with a damp hand; when the analog value is greater than 1500, the window will close.

![Img](../../media/image-06-1.gif)