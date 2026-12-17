# Author : www.keyes-robot.com

from machine import Pin
import time

button1 = Pin(4, Pin.IN, Pin.PULL_UP)

while True:
    btnVal1 = button1.value()  # Read the value of button 1
    print("button1 =",btnVal1)  #Print it in the shell window
    time.sleep(0.1) #Delay 0.1 seconds

