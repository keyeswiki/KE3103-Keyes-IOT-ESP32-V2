### Lesson 2: Breathing LED

#### 2.1 Project Introduction

In our previous studies, we learned that an LED can be on or off. So how can we set it to an intermediate state? How can we make the LED “half-lit”? That is what we will learn in this lesson. A breathing LED gradually brightens from off, then dims back to off, just like “breathing.” So how do we control the brightness of an LED? We will use the ESP32's PWM to achieve this.

#### 2.2 Module Information

![](media/led-schematic-diagram.png)

|Operating voltage:|DC 3.3-5V|
|-|-|
|Operating current:| 20mA|
|Maximum power:|0.1W|
|Control interface:|Digital pin (digital input)|
|Operating temperature:|-10°C ~ +50°C|
|LED display color:|Yellow|

#### 2.3 Component Knowledge

![](media/PWM.png)

**Analog & Digital**

An analog signal is continuous in both time and value. In contrast, a digital signal, or discrete-time signal, is a sequence of values. Most signals in everyday life are analog. A familiar example of an analog signal is how the temperature changes continuously throughout the day, rather than jumping instantly from 0 to 10. The value of a digital signal, however, can change instantaneously. This change is represented by the digits 1 and 0 (the basis of binary code). As shown below, we can more easily see the difference between them.

![](media/Analog-Digital.png)

In practical applications, we often use binary for digital signals—that is, a series of 0s and 1s. Because a binary signal has only two values (0 or 1), it is highly stable and reliable. Finally, analog and digital signals can be converted from one to the other.

**PWM：**

Pulse-width modulation (PWM) is an effective way to use digital signals to control analog circuits. A standard processor cannot directly output an analog signal. PWM makes this conversion (from a digital signal to an analog signal) very convenient. PWM uses a digital pin to send a square wave at a certain frequency, alternating between high and low levels for set periods of time. The total time for each high-and-low cycle is generally fixed and is called the period (Note: the reciprocal of the period is the frequency). The duration of the high-level output is usually called the pulse width. The duty cycle is the pulse width (PW) expressed as a percentage of the total waveform period (T). The longer the high-level output lasts, the greater the duty cycle and the higher the corresponding voltage in the analog signal. The figure below shows how the analog signal voltage varies between 0V and 3.3V (with a high level of 3.3V) for pulse widths from 0% to 100%.

![](media/PWM1.png)

The longer the PWM duty cycle, the greater the output power. Now that we understand this relationship, we can use PWM to control the brightness of an LED, the speed of a DC motor, and so on. As shown above, PWM is not a true analog signal; its effective voltage is equivalent to that of the corresponding analog signal. Therefore, we can control the output power of LEDs and other output modules to achieve different effects.

**ESP32 and PWM**

Almost all ESP32 input/output pins can be used for PWM (pulse-width modulation). These pins can be used to control motors, LED lights, colors, and more.

#### 2.4 Experiment Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|Yellow LED module *1|3P cable *1|USB cable *1|

#### 2.5 Module Wiring Diagram

Control pin for the yellow LED:

* Yellow LED (S pin) io12

⚠️ **Important: The smart home setup is already assembled. You do not need to remove and reinstall or reconnect the LED module. The wiring diagram is provided here again to help you write the code!**


![](media/pjt1.png)


#### 2.6 Experiment Code

Open the “Thonny” software, click “This PC” → “D:” → “MicroPython Materials” → “MicroPython_Code”. Then double-click “Project_02_breath_led.py” with the left mouse button.


```python
# Author : www.keyes-robot.com

import time
from machine import Pin,PWM

#The ESP32 PWM pin output method differs from that of traditional controllers. Its frequency and duty cycle can be changed using PWM parameters during initialization.
#Set the output frequency of GPIO 12 to 10000Hz and the duty cycle to 0, then assign it to PWM.
pwm =PWM(Pin(12,Pin.OUT),10000,0)

try:
    while True: 
#The duty cycle range is 0-1023, so we use the first for loop to control PWM and change the duty cycle value,
#making the PWM output go from 0% to 100%; the second for loop makes the PWM output go from 100% to 0%.
 
        for i in range(0,1023):
            pwm.duty(i)
            time.sleep_ms(1)
            
        for i in range(0,1023):
            pwm.duty(1023-i)
            time.sleep_ms(1)  
except:
#Each time PWM is used, a hardware timer is enabled to work with it. Therefore, after each use of PWM,
#call deinit() to turn off the timer. Otherwise, PWM may not work the next time.
    pwm.deinit()
```

#### 2.7 Experiment Results

Connect the wires according to the wiring diagram. Connect the ESP32 mainboard to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button![](media/1305.png) to start running the example code.

![](media/AB1.png)

After the example code starts running, you will see the yellow LED gradually brighten and dim, as if it were breathing.

![Img](../../media/image-02.gif)

Click ![](media/1311.png)“Stop/Start backend process” to exit the program.

