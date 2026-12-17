# Author: www.keyes-robot.com

from machine import Pin, PWM
import time

# Define button pin
btn1 = Pin(4, Pin.IN, Pin.PULL_UP)
btn_count = 0
music_flag = False

# Buzzer pin (assume GPIO25 is used)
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
    buzzer.duty(0)    # Stop the sound
    time.sleep_ms(10)

def play_ode_to_joy():
    # Ode to Joy sheet music (example frequencies and durations)
    melody = [
        (392, 200), (392, 200), (440, 200), (466, 200),
        (466, 200), (440, 200), (392, 200), (349, 200),
        (329, 200), (329, 200), (349, 200), (392, 200),
        (392, 300), (349, 100), (349, 400)
    ]
    for note in melody:
        play_tone(note[0], note[1])

def play_christmas():
    # Christmas song sheet music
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
    buzzer.duty(0)  # Turn off the buzzer initially

def loop():
    global btn_count, music_flag
    
    btn1_val = btn1.value()
    
    if btn1_val == 0:  # Button pressed
        time.sleep_ms(10)  # Debounce delay
        
        if btn1_val == 0:  # Confirm the button is still pressed
            btn_state = True
            
            while btn_state:
                btn_val = btn1.value()
                
                if btn_val == 1:  # Button released
                    music_flag = True
                    btn_count += 1
                    print("Button count:", btn_count)
                    
                    # Loop counter from 1 to 3
                    if btn_count == 4:
                        btn_count = 1
                    
                    # Play different songs based on the counter
                    if music_flag:
                        if btn_count == 1:
                            play_ode_to_joy()
                        elif btn_count == 2:
                            play_christmas()
                        elif btn_count == 3:
                            play_tetris()
                        music_flag = False
                    
                    btn_state = False  # Exit the waiting loop

# Main program
setup()
while True:
    loop()
    time.sleep_ms(10)  # Reduce CPU usage