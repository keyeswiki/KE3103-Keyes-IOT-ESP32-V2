### Lesson 2: Breathing LED

#### 2.1 Project Introduction

In our previous studies, we learned that an LED can be on or off. How can we make it enter an intermediate state? How can we output an intermediate state to make the LED “half-lit”? That is what we are going to learn. A breathing LED transitions from off to on, and then from on to off, just like “breathing.” So, how do we control the brightness of an LED? We will use the ESP32's PWM to achieve this.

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

An analog signal is continuous in both time and value. In contrast, a digital signal, or discrete-time signal, is a sequence of values over time. Most signals in everyday life are analog. A familiar example of an analog signal is how the temperature changes continuously throughout the day, rather than jumping instantly from 0 to 10. However, the value of a digital signal can change instantly. This change is represented by the digits 1 and 0 (the basis of binary code). As shown in the figure below, it is easy to see the difference between them.

![](media/Analog-Digital.png)

In practical applications, we often use binary signals as digital signals, in the form of a series of 0s and 1s. Since a binary signal has only two values (0 or 1), it is highly stable and reliable. Finally, analog and digital signals can be converted between one another.

**PWM：**

Pulse-width modulation (PWM) is an effective method of using a digital signal to control an analog circuit. Ordinary processors cannot directly output analog signals. PWM makes this conversion (converting a digital signal to an analog signal) very convenient. PWM uses a digital pin to send a square wave at a specified frequency, alternating between high and low outputs over time. The total time for each high-and-low pair is generally fixed and is called the period (Note: the reciprocal of the period is the frequency). The duration of the high output is usually called the pulse width. The duty cycle is the pulse width (PW) as a percentage of the total waveform period (T). The longer the high output lasts, the longer the duty cycle and the higher the corresponding voltage in the analog signal. The figure below shows how the analog signal voltage changes between 0V and 3.3V (with a high level of 3.3V) for pulse widths ranging from 0% to 100%.

![](media/PWM1.png)

The longer the PWM duty cycle, the higher the output power. Now that we understand this relationship, we can use PWM to control the brightness of an LED, the speed of a DC motor, and so on. As shown above, PWM is not a true analog signal; its effective voltage corresponds to that of the analog signal. Therefore, we can control the output power of LEDs and other output modules to achieve different effects.

**ESP32 and PWM**

The LEDC (PWM) controller on the ESP32 has 16 independent channels. Each channel can independently control its frequency, duty cycle, and even resolution. Unlike traditional PWM pins, the ESP32's PWM output pins are configurable, and each channel has one or more PWM output pins. The relationship between the maximum frequency and bit resolution is shown in the following formula:

![](media/ESP32-PWM.png)

The maximum number of bits is 31. For example, to generate PWM with 8-bit resolution (2 to the 8th power = 256; range: 0 ~ 255), the maximum frequency is 80,000,000/255 = 312,500Hz.)

#### 2.4 Experiment Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|
|ESP32 Plus board *1|Yellow LED module *1|3P cable *1|USB cable *1|

#### 2.5 Module Wiring Diagram

Control pin for the yellow LED:

* Yellow LED (S pin) io12

⚠️ **Important: The smart home system is already assembled. You do not need to remove and reinstall or rewire the LED module. The wiring diagram is provided again here for your convenience when writing the code!**


![](media/pjt1.png)


#### 2.6 Experiment Code 

```c
/*  
 * Project: breath_led
 * Description: LED gradually brightens and dims to create a breathing effect
 * Compilation IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <Arduino.h>
#define led_y 12    // Define the LED pin

void setup()
{
  pinMode(led_y, OUTPUT);  // Set the pin to output mode
}

void loop()
{
  for(int i = 0; i < 255; i++)  // For loop: increment i to 255
  {
    analogWrite(led_y, i);  // Use PWM output to control LED brightness
    delay(3);
  }
  
  for(int i = 255; i > 0; i--)  // For loop: decrement i to 0
  {
    analogWrite(led_y, i);
    delay(3);
  }
}
```

#### 2.7 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully, the yellow LED gradually brightens and dims, appearing to breathe.

![Img](../../media/image-02.gif)

#### 2.8 Code Explanation

|pinMode(LED, OUTPUT);|Set the pin to output mode|
|-|-|
|int i = 0; 255; i ++|i goes from 0 to 255, increasing by 1 each time|
|analogWrite (led_y, i);|led_y is the PWM pin, and i is the PWM value to output (0~255)|
