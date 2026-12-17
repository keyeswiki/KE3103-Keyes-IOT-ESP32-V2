### Lesson 5: Playing Music

#### 5.1 Project Introduction

In this experiment, a passive buzzer is used to play music. A passive buzzer uses PWM (pulse-width modulation) pulses to adjust the tone,

PWM is commonly used to adjust the brightness of LEDs, the frequency of a passive buzzer, or the rotational speed of a motor. This also makes it easy to control the speed of a motor-driven wheel. The benefits of PWM are even more apparent when working with Arduino robots.

Music needs to be both “in tune” and “in rhythm.” The duration of each note is its beat. We can set the beat by specifying a delay. For example: 1 beat is 1 second, or 1000 milliseconds; 1/2 beat is 0.5 seconds, or 500 milliseconds; 1/4 beat is 0.25 seconds, or 250 milliseconds; 1/8 beat is 0.125 seconds, or 125 milliseconds…. Try combining different tones and beats to see how the results vary.

#### 5.2 Module Specifications

![](media/buzzer-schematic-diagram.png)

Operating voltage: 3.3–5 V (DC)

Current: 50 mA

Operating temperature: -10°C to +50°C

Dimensions: 31.6 mm x 23.7 mm

Interface: 3-pin interface

Input signal: digital signal (square wave)

#### 5.3 Component Overview

Passive buzzer: It does not contain an internal oscillation circuit. To control it, input square waves of different frequencies to the component's positive terminal and connect the negative terminal to ground. This causes the speaker amplifier component to produce sounds at different frequencies.

#### 5.4 Required Components

|![](media/esp32.png)|![](media/buzzer.png)|![](media/button.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus board *1|Passive buzzer module *1|Button *1|3P cable *2|USB cable *1|

#### 5.5 Module Wiring Diagram

Control pins for Button 1 and the passive buzzer at position ⑦ (left side) of the wooden house:

|Button 1 at position ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Passive buzzer (S pin)|io25|

⚠️ **Important: The smart home has already been assembled. You do not need to remove and reassemble or reconnect the button module and passive buzzer. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt5.png)

#### 5.6 Experiment Code 1: Playing “Happy Birthday”

Open the “Thonny” software, then click “This PC” → “D:” → “MicroPython Resources” → “MicroPython_Code”. Then double-click “Project_5.1_buzzer.py” with the left mouse button.

```python
# Author: www.keyes-robot.com

from machine import Pin, PWM
from time import sleep
buzzer = PWM(Pin(25))

buzzer.duty(1000) 

# Happy Birthday
buzzer.freq(294)
sleep(0.25)
buzzer.freq(440)
sleep(0.25)
buzzer.freq(392)
sleep(0.25)
buzzer.freq(532)
sleep(0.25)
buzzer.freq(494)
sleep(0.25)
buzzer.freq(392)
sleep(0.25)
buzzer.freq(440)
sleep(0.25)
buzzer.freq(392)
sleep(0.25)
buzzer.freq(587)
sleep(0.25)
buzzer.freq(532)
sleep(0.25)
buzzer.freq(392)
sleep(0.25)
buzzer.freq(784)
sleep(0.25)
buzzer.freq(659)
sleep(0.25)
buzzer.freq(532)
sleep(0.25)
buzzer.freq(494)
sleep(0.25)
buzzer.freq(440)
sleep(0.25)
buzzer.freq(698)
sleep(0.25)
buzzer.freq(659)
sleep(0.25)
buzzer.freq(532)
sleep(0.25)
buzzer.freq(587)
sleep(0.25)
buzzer.freq(532)
sleep(0.5)
buzzer.duty(0)
```

#### 5.7 Experiment Results 1

Connect the wires according to the wiring diagram. Connect the ESP32 controller board to the computer using a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to run the sample code. You will hear the passive buzzer play “Happy Birthday” once.

![](media/AB1.png)

Click ![](media/1311.png) “Stop/Start backend process” to exit the program.

#### 5.8 Code Flowchart

![](media/project05.png)

#### 5.9 Music Box Experiment Code

Build a music box that switches between songs using Button 1 at position ⑦ (left side) of the wooden house.

Open the “Thonny” software, then click “This PC” → “D:” → “MicroPython Resources” → “MicroPython_Code”. Then double-click “Project_5.2_music.py” with the left mouse button.

```python
# Author: www.keyes-robot.com

from machine import Pin, PWM
import time

# Define the button pin
btn1 = Pin(4, Pin.IN, Pin.PULL_UP)
btn_count = 0
music_flag = False

# Buzzer pin (assumed to use GPIO25)
buzzer = PWM(Pin(25))

# Define note frequencies (examples; adjust as needed)
NOTE_B0  = 31
NOTE_C1  = 33
NOTE_CS1 = 35
NOTE_D1  = 37
# ... more note definitions

# Simple music playback function
def play_tone(frequency, duration):
    if frequency == 0:
        buzzer.duty(0)
        time.sleep_ms(duration)
        return
    buzzer.freq(frequency)
    buzzer.duty(512)  # 50% duty cycle
    time.sleep_ms(duration)
    buzzer.duty(0)    # Stop sound
    time.sleep_ms(10)

def play_ode_to_joy():
    # Ode to Joy notation (example frequencies and durations)
    melody = [
        (392, 200), (392, 200), (440, 200), (466, 200),
        (466, 200), (440, 200), (392, 200), (349, 200),
        (329, 200), (329, 200), (349, 200), (392, 200),
        (392, 300), (349, 100), (349, 400)
    ]
    for note in melody:
        play_tone(note[0], note[1])

def play_christmas():
    # Christmas song notation
    melody = [
        (262, 200), (262, 200), (294, 400),
        (262, 400), (349, 400), (330, 800)
    ]
    for note in melody:
        play_tone(note[0], note[1])

def play_tetris():
    # Tetris theme
    melody = [
        (330, 200), (247, 200), (262, 200), (294, 200),
        (330, 200), (247, 200), (262, 200), (330, 200),
        (294, 200), (262, 200), (247, 200), (196, 200)
    ]
    for note in melody:
        play_tone(note[0], note[1])

def setup():
    buzzer.duty(0)  # Initially turn off the buzzer

def loop():
    global btn_count, music_flag
    
    btn1_val = btn1.value()
    
    if btn1_val == 0:  # Button pressed
        time.sleep_ms(10)  # Debounce delay
        
        if btn1_val == 0:  # Confirm that the button is still pressed
            btn_state = True
            
            while btn_state:
                btn_val = btn1.value()
                
                if btn_val == 1:  # Button released
                    music_flag = True
                    btn_count += 1
                    print("Button count:", btn_count)
                    
                    # Cycle count from 1 to 3
                    if btn_count == 4:
                        btn_count = 1
                    
                    # Play a different song based on the count
                    if music_flag:
                        if btn_count == 1:
                            play_ode_to_joy()
                        elif btn_count == 2:
                            play_christmas()
                        elif btn_count == 3:
                            play_tetris()
                        music_flag = False
                    
                    btn_state = False  # Exit the wait loop

# Main program
setup()
while True:
    loop()
    time.sleep_ms(10)  # Reduce CPU usage
```

#### 5.10 Experiment Results 2

Connect the wires according to the wiring diagram. Connect the ESP32 controller board to the computer using a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to run the sample code.

![](media/AB1.png)

After the sample code starts running, press Button 1 at position ⑦ (left side) of the wooden house once to play Ode_to_Joy. After playback finishes, press Button 1 again to play christmas. After that playback finishes, press Button 1 again to play tetris.

![Img](../../media/image-05.gif)

Click ![](media/1311.png) “Stop/Start backend process” to exit the program.