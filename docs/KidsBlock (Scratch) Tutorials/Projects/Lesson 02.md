### Lesson 2: Breathing LED

#### 2.1 Project Introduction

In our previous studies, we learned that an LED can be on or off. How can we set it to an intermediate state and make it “half-lit”? That’s what we’ll learn here. A breathing LED fades from off to on and then from on to off, just like “breathing.” So, how do we control an LED’s brightness? We’ll use the ESP32’s PWM to achieve this.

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

An analog signal is continuous in both time and value. In contrast, a digital signal, or discrete-time signal, is a time series made up of a sequence of numbers. Most signals in everyday life are analog. A familiar example of an analog signal is how the temperature changes continuously throughout the day, rather than suddenly jumping from 0 to 10. However, the value of a digital signal can change instantaneously. This change is represented by the digits 1 and 0 (the basis of binary code). As shown below, we can see the difference between them more easily.

![](media/Analog-Digital.png)

In practice, we often use binary as a digital signal, as a sequence of 0s and 1s. Because a binary signal has only two values (0 or 1), it is highly stable and reliable. Finally, analog and digital signals can be converted into one another.

**PWM：**

Pulse-width modulation (PWM) is an effective way to use digital signals to control analog circuits. A conventional processor cannot directly output an analog signal. PWM makes this conversion (converting a digital signal into an analog signal) very convenient. PWM uses digital pins to send a square wave at a certain frequency, alternating between high and low outputs over time. The total time for each high-and-low pair is generally fixed and is called the period (note: the reciprocal of the period is the frequency). The duration of the high output is usually called the pulse width. The duty cycle is the pulse width (PW) as a percentage of the total waveform period (T). The longer the high output lasts, the greater the duty cycle and the higher the corresponding voltage in the analog signal. The figure below shows how the analog signal voltage varies between 0V and 3.3V (with a high level of 3.3V) for pulse widths of 0%-100%.

![](media/PWM1.png)

The higher the PWM duty cycle, the greater the output power. Now that we understand this relationship, we can use PWM to control the brightness of an LED, the speed of a DC motor, and more. As shown above, PWM is not a true analog signal; its effective voltage value is equivalent to that of the corresponding analog signal. Therefore, we can control the output power of LEDs and other output modules to achieve different effects.

**ESP32 and PWM**

On the ESP32, the LEDC (PWM) controller has 16 independent channels. Each channel can independently control the frequency, duty cycle, and even the resolution. Unlike traditional PWM pins, ESP32 PWM output pins are configurable, and each channel can have one or more PWM output pins. The relationship between the maximum frequency and bit resolution is shown in the following formula:

![](media/ESP32-PWM.png)

The maximum bit value is 31. For example, with an 8-bit PWM resolution (2 to the power of 8 = 256; range: 0 to 255), the maximum frequency is 80,000,000/255 = 312,500Hz.)

#### 2.4 Experiment Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|Yellow LED module *1|3P cable *1|USB cable *1|

#### 2.5 Module Wiring Diagram

Control pin for the yellow LED:

* Yellow LED (S pin) io12

⚠️ **Important: The smart home kit is already assembled. There is no need to take the LED module apart and reassemble or rewire it. The wiring diagram is provided again here to help you write the code!**


![](media/pjt1.png)


#### 2.6 Experiment Code

![](media/pjtx2.png)

#### 2.7 Experiment Results

Connect the wires according to the wiring diagram, connect the external power supply, select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button![](media/upload.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully, you’ll see the yellow LED gradually brighten and dim, as if it were breathing.

![Img](../../media/image-02.gif)