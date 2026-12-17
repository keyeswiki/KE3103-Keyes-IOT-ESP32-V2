# Author: www.keyes-robot.com

#Import the Pin, neopiexl, and time modules.
from machine import Pin
import neopixel
import time

button1 = Pin(4, Pin.IN, Pin.PULL_UP)
button2 = Pin(32, Pin.IN, Pin.PULL_UP)
count = 0

#Define the pin connected to the NeoPixel and the number of LEDs.
pin = Pin(26, Pin.OUT)
np = neopixel.NeoPixel(pin, 4) 

#Brightness: 0 - 255 
brightness=100                                
colors=[[0,0,0],                             #Off
        [brightness,0,0],                    #Red
        [0,brightness,0],                    #Green
        [0,0,brightness],                    #Blue
        [brightness,brightness,0],           #Yellow
        [brightness,0,brightness],           #Magenta
        [brightness,brightness,brightness]   #White
        ]                              

def func_color(val):
    for j in range(0,4):
        np[j]=colors[val]
        np.write()
        time.sleep_ms(50)
        
#Nest two for loops so the module repeatedly displays five states: red, green, blue, white, and OFF.    
while True:
    btnVal1 = button1.value()  # Read the value of button 1
    #print("button1 =",btnVal1)  #Print it in the shell window
    if(btnVal1 == 0):
        time.sleep(0.01)
        while(btnVal1 == 0):
            btnVal1 = button1.value()
            if(btnVal1 == 1):
                count = count - 1
                print(count)
                if(count <= 0):
                    count = 0
                
    btnVal2 = button2.value()        
    if(btnVal2 == 0):
        time.sleep(0.01)
        while(btnVal2 == 0):
            btnVal2 = button2.value()
            if(btnVal2 == 1):
                count = count + 1
                print(count)
                if(count >= 6):
                    count = 6
    
    if(count == 0):
        func_color(0)
    elif(count == 1):
        func_color(1)
    elif(count == 2):
        func_color(2)
    elif(count == 3):
        func_color(3)
    elif(count == 4):
        func_color(4)
    elif(count == 5):
        func_color(5)
    elif(count == 6):
        func_color(6)