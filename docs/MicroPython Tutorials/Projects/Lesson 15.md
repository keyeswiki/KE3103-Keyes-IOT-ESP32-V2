### Lesson 15: A World of Voice-Controlled Lights

#### 15.1 Project Introduction

In the previous tutorials, you learned about the operating principles and applications of the SK6812 module, smart voice module, and passive buzzer.

In this project, the smart voice module is used to control the SK6812 RGB LED module and passive buzzer, enabling voice control of colorful lights and the buzzer to make sounds and play beautiful music.


#### 15.2 Components

|![](media/esp32.png)|![](media/SU-03T-1.png)|![](media/SK6812RGB.png)|![](media/4p.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|smart voice module *1|SK6812 RGB LED *1|4P cable *1 |
|![](media/buzzer.png)|![](media/3p.png)|![](media/usb.png)| |
|passive buzzer module *1|3P cable *2|USB cable *1| |

#### 15.3 Module Wiring Diagram

Control pins for the smart voice module, passive buzzer, and SK6812 RGB LED module:

|SK6812 RGB LED (S pin)|io26|
|-|-|
|passive buzzer (S pin)|io25|
|smart voice module (TXD pin)|io16|
|smart voice module (RXD pin)|io27|

⚠️ **Important: The smart home setup has already been assembled. You do not need to disassemble and reassemble or reconnect the smart voice module, passive buzzer, and SK6812 RGB LED module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt17.png)

#### 15.4 Experiment Code

Open the “Thonny” software, then click “This PC” → “D:” → “MicroPython Materials” → “MicroPython_Code”. Double-click “Project_15_voice_control_sk6812_buzzer.py” with the left mouse button.

```Python
# Author : www.keyes-robot.com

from machine import Pin, PWM, UART
import neopixel
import time
import math

# Define pins
LED_PIN = 26
LED_COUNT = 4
BUZZER_PIN = 25
RX_PIN = 27
TX_PIN = 16

# Initialize NeoPixel
strip = neopixel.NeoPixel(Pin(LED_PIN), LED_COUNT)

# Initialize buzzer
buzzer = PWM(Pin(BUZZER_PIN))
buzzer.duty(0)

# Initialize software serial (UART2)
uart = UART(2, baudrate=9600, rx=RX_PIN, tx=TX_PIN)

def color_wipe(color, wait):
    for i in range(len(strip)):
        strip[i] = color
        strip.write()
        time.sleep_ms(wait)

def theater_chase_rainbow(wait):
    first_pixel_hue = 0
    for a in range(30):
        for b in range(3):
            strip.fill((0, 0, 0))
            for c in range(b, len(strip), 3):
                hue = first_pixel_hue + c * 65536 // len(strip)
                rgb = hsv_to_rgb(hue / 65536.0, 1.0, 1.0)
                strip[c] = (int(rgb[0]), int(rgb[1]), int(rgb[2]))
            strip.write()
            time.sleep_ms(wait)
            first_pixel_hue += 65536 // 90

def hsv_to_rgb(h, s, v):
    if s == 0.0:
        return (v * 255, v * 255, v * 255)
    i = int(h * 6.0)
    f = (h * 6.0) - i
    p = v * (1.0 - s)
    q = v * (1.0 - s * f)
    t = v * (1.0 - s * (1.0 - f))
    i = i % 6
    if i == 0:
        return (v * 255, t * 255, p * 255)
    if i == 1:
        return (q * 255, v * 255, p * 255)
    if i == 2:
        return (p * 255, v * 255, t * 255)
    if i == 3:
        return (p * 255, q * 255, v * 255)
    if i == 4:
        return (t * 255, p * 255, v * 255)
    if i == 5:
        return (v * 255, p * 255, q * 255)

def play_tone(frequency, duration):
    if frequency == 0:
        buzzer.duty(0)
    else:
        buzzer.freq(frequency)
        buzzer.duty(512)
    time.sleep_ms(duration)
    buzzer.duty(0)

def birthday():
    tones = [
        (294, 250),  # D4
        (440, 250),  # A4
        (392, 250),  # G4
        (532, 250),  # C5
        (494, 250),  # B4
        (392, 250),  # G4
        (440, 250),  # A4
        (392, 250),   # G4
        (392, 250),  # G4
        (587, 250),  # D5
        (532, 250),  # C5  
        (392, 250),  # G4
        (784, 250), # G5
        (659, 250),  # E5
        (532, 250),  # C5  
        (494, 250),  # B4
        (440, 250),  # A4
        (698, 250),  # F5
        (659, 250),  # E5
        (532, 250),  # C5  
        (587, 250),  # D5
        (532, 500),  # C5-long duration
        (0, 0),      # Turn off buzzer
    ]
    for freq, dur in tones:
        play_tone(freq, dur)
        time.sleep_ms(50)

while True:
    if uart.any():
        command = uart.read(1)
        if command:
            cmd = ord(command)
            print("Execute command:", cmd) 
            
            if cmd == 11:
                birthday()
            elif cmd == 12:
                play_tone(0, 0)
            elif cmd == 13:
                color_wipe((255, 0, 0), 50)
            elif cmd == 14:
                color_wipe((0, 0, 0), 50)
            elif cmd == 15:
                color_wipe((0, 255, 0), 50)
            elif cmd == 16:
                color_wipe((0, 0, 0), 50)
            elif cmd == 17:
                color_wipe((0, 0, 255), 50)
            elif cmd == 18:
                color_wipe((0, 0, 0), 50)
            elif cmd == 36:
                theater_chase_rainbow(50)
            elif cmd == 37:
                color_wipe((0, 0, 0), 50)
            elif cmd == 38:
                play_tone(784, 250)
            elif cmd == 39:
                play_tone(0, 0)
            
            # Echo command (optional)
            uart.write(str(cmd))
```
#### 15.5 Experiment Results

Connect the wires according to the wiring diagram. Connect the ESP32 mainboard to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button![](media/1305.png) to start running the example code.

![](media/AB1.png)

After the example code starts running, you can use the smart voice module to control the passive buzzer and SK6812 RGB LED.

Speak the wake word “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” into the microphone on the smart voice module to wake it up. The speaker will then play the response “How can I help you?”;

After the smart voice module wakes up, say a command such as “Play music” into the microphone. The speaker will play the corresponding response “Playing music for you,” and the buzzer will play music;

Say a command such as “Turn off music” into the microphone. The speaker will play the corresponding response “Music stopped for you,” and the buzzer will stop playing music;

Say a command such as “Turn on the red light” into the microphone. The speaker will play the corresponding response “Turning on the red light for you,” and the SK6812 LED will light up red;

Say a command such as “Turn off the red light” into the microphone. The speaker will play the corresponding response “Turning off the red light for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the green light” into the microphone. The speaker will play the corresponding response “Turning on the green light for you,” and the SK6812 LED will light up green;

Say a command such as “Turn off the green light” into the microphone. The speaker will play the corresponding response “Turning off the green light for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the blue light” into the microphone. The speaker will play the corresponding response “Turning on the blue light for you,” and the SK6812 LED will light up blue;

Say a command such as “Turn off the blue light” into the microphone. The speaker will play the corresponding response “Turning off the blue light for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the colorful lights” into the microphone. The speaker will play the corresponding response “Turning on the colorful lights for you,” and the SK6812 LED will light up in multiple colors;

Say a command such as “Turn off the colorful lights” into the microphone. The speaker will play the corresponding response “Turning off the colorful lights for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the buzzer” or “Start the buzzer” into the microphone. The speaker will play the corresponding response “Buzzer turned on,” and the buzzer will start sounding;

Say a command such as “Turn off the buzzer” or “Stop the buzzer” into the microphone. The speaker will play the corresponding response “Buzzer turned off,” and the buzzer will stop sounding.

![Img](../../media/image-15.gif)

Click ![](media/1311.png)“Stop/Start backend process” to exit the program.
