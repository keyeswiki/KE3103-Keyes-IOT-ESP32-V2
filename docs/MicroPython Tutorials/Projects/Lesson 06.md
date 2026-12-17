### Lesson 6: Automatic Doors and Windows

#### 6.1 Project Introduction

When building a smart home, we often attach servos to doors, windows, and other fixtures. The servo can then turn to open or close them, adding smart functionality to the home. An automatic door or window needs a drive mechanism, so we use a 180-degree servo. Adding sensors can make it even more automated. For example, adding a raindrop sensor allows the window to close automatically when it rains, while adding an RFID reader enables card-based door unlocking.

#### 6.2 Servo Reference

**Servo:** A servo is a position-controlled actuator. It mainly consists of a housing, circuit board, coreless motor, gears, and position sensor. It works by receiving a signal from a receiver or microcontroller. An internal reference circuit generates a reference signal with a period of 20ms and a pulse width of 1.5ms. The resulting DC offset voltage is compared with the potentiometer voltage to produce a voltage difference. An IC on the circuit board determines the direction of rotation and drives the coreless motor. The gears transmit the motor's power to the servo horn, while the position sensor feeds back a signal to determine whether the target position has been reached. Servos are suitable for control systems that require the angle to change continuously and remain at a set position. When the motor speed is constant, the reduction gear train turns the potentiometer until the voltage difference is 0, at which point the motor stops.

Servos are available in many specifications, but they all have three wires: brown, red, and orange (colors may vary by brand). Brown is GND, red is the positive power supply, and orange is the signal wire.

![](media/servo1.png)

A servo is controlled by pulses of variable width, transmitted over the orange control wire. Typically, the reference signal period for PWM servo control is 20ms (50Hz). The pulse width should theoretically be between 1ms and 2ms, corresponding to servo angles from 0° to 180°. In practice, however, many servos use a wider pulse-width range of 0.5ms to 2.5ms. You may need to determine the exact range through testing.

![](media/servo2.png)

Testing shows that the servo's pulse range is 0.65ms~2.5ms. For a 180-degree servo, the control relationship is as follows:

|High-level duration|Servo angle|Reference signal period (20ms)|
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
|ESP32 Plus board *1|Raindrop sensor module *1|180-degree servo *2|3P cable *1|USB cable *1|

#### 6.4 Module Wiring Diagram

Control pins for the raindrop sensor, window servo, and door servo:

|Window servo (orange-yellow wire pin)|io5|
|-|-|
|Door servo (orange-yellow wire pin)|io13|
|Raindrop sensor (S pin)|io34|

⚠️ **Important: The smart home setup has already been assembled. You do not need to remove and reinstall or reconnect the raindrop sensor and servos. The wiring diagram is provided again here for reference when writing your code!**

![](media/pjt6.png)

#### 6.5 Experiment Code 1: Rotate the Door Back and Forth

Open the “Thonny” software, click “This PC” → “D:” → “MicroPython Materials” → “MicroPython_Code”, then double-click “Project_06.1_servo.py” with the left mouse button.

```python
# Author : www.keyes-robot.com

from machine import Pin, PWM
import time
pwm = PWM(Pin(13))  
pwm.freq(50)

'''
Duty cycle corresponding to the angle
0°----2.5%----25
45°----5%----51.2
90°----7.5%----77
135°----10%----102.4
180°----12.5%----128
'''
angle_0 = 25
angle_90 = 77
angle_180 = 128

while True:
    pwm.duty(angle_0)
    time.sleep(1)
    pwm.duty(angle_90)
    time.sleep(1)
    pwm.duty(angle_180)
    time.sleep(1)
```

#### 6.6 Experiment Results 1

Connect the wires according to the wiring diagram. Connect the ESP32 controller board to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to run the example code.

![](media/AB1.png)

Once the example code starts running, you will see the door servo move the door back and forth.

![Img](../../media/image-06.gif)

Click ![](media/1311.png)“Stop/Start backend process” to exit the program.

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> If the servo is moving without an external DC power supply connected (or if the external supply voltage is insufficient), the USB serial connection may be lost and the program may exit. Replace the batteries with fresh ones, connect the external power supply, and click the button ![](media/1305.png) again to rerun the example code. The later experiments involving servos, fans, and ESP32 WiFi also require an external DC power supply with sufficient voltage (preferably fresh batteries).**

![](media/WXEA00.png)


#### 6.7 Experiment Code 2: Close the Window Automatically When It Rains

Use the window servo together with the raindrop sensor to build a device that automatically closes the window when it rains.

**Raindrop sensor:** This is an analog-input sensor. The larger the area of its detection surface covered by water, the higher the value it returns (analog value range 0~4096, voltage range 0~3.3V).

Open the “Thonny” software, click “This PC” → “D:” → “MicroPython Materials” → “MicroPython_Code”, then double-click “Project_06.2_auto_window.py” with the left mouse button.

```python
# Author : www.keyes-robot.com

# Import the Pin, ADC, and DAC modules.
from machine import ADC,Pin,DAC,PWM
import time
pwm = PWM(Pin(5))  
pwm.freq(50)

# Enable the ADC and configure its range to 0-3.3V
adc=ADC(Pin(34))
adc.atten(ADC.ATTN_11DB)
adc.width(ADC.WIDTH_12BIT)
pwm.duty(80) 
time.sleep(1)

# Read the ADC value every 0.1 seconds, convert it to a DAC value and output it, then print the data in the “Shell” window.
try:
    while True:
        adcVal=adc.read()
        dacVal=adcVal//16 
        voltage = adcVal / 4095.0 * 3.3
        print("ADC Val:",adcVal,"DACVal:",dacVal,"Voltage:",voltage,"V")
        if(voltage > 0.6):
            pwm.duty(25)
            time.sleep(1)
        else:
            pwm.duty(80)
            time.sleep(1)
        time.sleep(0.1)
except:
    pass
```

#### 6.8 Experiment Results 2

Connect the wires according to the wiring diagram. Connect the ESP32 controller board to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to run the example code.

![](media/AB1.png)

Once the example code starts running, the window will open automatically. Then touch the raindrop sensor with a damp finger; when the voltage value is greater than 0.6, the window will close.



![Img](../../media/image-06-1.gif)

![](media/AMB1.png)

Click ![](media/1311.png)“Stop/Start backend process” to exit the program.