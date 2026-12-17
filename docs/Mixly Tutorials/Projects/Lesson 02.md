### Lesson 2: Breathing LED

#### 2.1 Project Introduction

In our previous studies, we learned that an LED can be on or off. How can we make it enter an intermediate state? How can we output an intermediate level to make the LED “half-bright”? This is what we are going to learn. A breathing LED gradually changes from off to on, then from on to off, just like “breathing.” So how can we control the LED's brightness? We will use the ESP32's PWM to achieve this.

#### 2.2 Module Specifications

![](media/led-schematic-diagram.png)

|Operating voltage:|DC 3.3-5V|
|-|-|
|Operating current:| 20mA|
|Maximum power:|0.1W|
|Control interface:|Digital pin (digital input)|
|Operating temperature:|-10°C ~ +50°C|
|LED display color:|Yellow|

#### 2.3 Component Basics

![](media/PWM.png)

**Analog & Digital**

An analog signal is continuous in both time and value. In contrast, a digital signal, or discrete-time signal, is a sequence of values over time. Most signals in everyday life are analog. A familiar example of an analog signal is how the temperature changes continuously throughout the day, rather than jumping instantly from 0 to 10. However, the value of a digital signal can change instantaneously. This change is represented by the digits 1 and 0 (the basis of binary code). As shown in the figure below, it is easier to see the difference between them.

![](media/Analog-Digital.png)

In practical applications, we often use binary as a digital signal, that is, a series of 0s and 1s. Since a binary signal has only two values (0 or 1), it is very stable and reliable. Finally, analog and digital signals can be converted into each other.

**PWM：**

Pulse-width modulation (PWM) is an effective way to use digital signals to control analog circuits. A conventional processor cannot directly output an analog signal. PWM makes this conversion (converting a digital signal into an analog signal) very convenient. PWM uses a digital pin to send a square wave at a specified frequency, alternating between high and low levels over time. The total time of each high-and-low pair is generally fixed and is called the period (Note: the reciprocal of the period is the frequency). The duration of the high-level output is usually called the pulse width. The duty cycle is the pulse width (PW) as a percentage of the total waveform period (T). The longer the high-level output lasts, the higher the duty cycle, and the higher the corresponding voltage in the analog signal. The figure below shows how the analog signal voltage corresponding to pulse widths from 0% to 100% changes between 0V and 3.3V (with a high level of 3.3V).

![](media/PWM1.png)

The longer the PWM duty cycle, the higher the output power. Now that we understand this relationship, we can use PWM to control the brightness of an LED, the speed of a DC motor, and so on. As shown above, PWM is not a true analog signal; its effective voltage value is equivalent to that of the corresponding analog signal. Therefore, we can control the output power of LEDs and other output modules to achieve different effects.

**ESP32 and PWM**

On the ESP32, the LEDC (PWM) controller has 16 independent channels. Each channel can independently control frequency, duty cycle, and even resolution. Unlike traditional PWM pins, the ESP32's PWM output pins are configurable, and each channel has one or more PWM output pins. The relationship between the maximum frequency and bit resolution is shown in the following formula:

![](media/ESP32-PWM.png)

The maximum bit value is 31. For example, with an 8-bit resolution for generating PWM (2 to the 8th power = 256; value range: 0 ~ 255), the maximum frequency is 80,000,000/255 = 312,500Hz.)

#### 2.4 Components for the Experiment*

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|
|ESP32 Plus board *1|Yellow LED module *1|3P cable *1|USB cable *1|

#### 2.5 Module Wiring Diagram

Control pin for the yellow LED:

* Yellow LED (S pin) io12

⚠️ **Important: The smart home kit is already assembled. You do not need to remove and reinstall the LED module or reconnect its wires. The wiring diagram is included here again to make it easier for you to write the code!**


![](media/pjt1.png)


#### 2.6 Experiment Code

![](media/pjty2.png)

#### 2.7 Experiment Results

Connect the wires according to the wiring diagram, connect the external power supply, select the correct board type (ESP32 Dev Module) and appropriate serial port (COMxx), then click the button![](media/upload2.png) to upload the example code to the ESP32 mainboard. After the example code is uploaded successfully, you will see the yellow LED gradually brighten and dim, as if it were breathing.

![Img](../../media/image-02.gif)
