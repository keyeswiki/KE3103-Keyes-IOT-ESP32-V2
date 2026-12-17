# Author : www.keyes-robot.com

#Import the Pin, neopiexl, and time modules.
from machine import Pin
import neopixel
import time

#Define the pin connected to the neopixel and the number of LEDs.
pin = Pin(26, Pin.OUT)
np = neopixel.NeoPixel(pin, 4) 

#Brightness:0 - 255
brightness=100                                
colors=[[brightness,0,0],                    #Red
        [0,brightness,0],                    #Green
        [0,0,brightness],                    #Blue
        [brightness,brightness,brightness],  #White
        [0,0,0]]                             #Off

#Use two nested for loops to make the module repeatedly display five states: red, green, blue, white, and OFF.     
while True:
    for i in range(0,5):
        for j in range(0,4):
            np[j]=colors[i]
            np.write()
            time.sleep_ms(50)
        time.sleep_ms(500)
    time.sleep_ms(500)