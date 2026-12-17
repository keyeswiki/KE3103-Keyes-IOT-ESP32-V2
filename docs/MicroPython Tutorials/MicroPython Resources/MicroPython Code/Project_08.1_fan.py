# Author : www.keyes-robot.com

from machine import Pin,PWM
import time
#The two motor pins
INA =PWM(Pin(19,Pin.OUT),10000,0)#INA corresponds to IN+
INB =PWM(Pin(18,Pin.OUT),10000,2)#INB corresponds to IN- 

try:
    while True:
        #Counterclockwise for 2 seconds
        INA.duty(0) #Duty cycle range: 0-1023
        INB.duty(700)
        time.sleep(2)
        #Stop for 1 second
        INA.duty(0)
        INB.duty(0)
        time.sleep(1)
        #Rotate clockwise for 2 seconds
        INA.duty(700)
        INB.duty(0)
        time.sleep(2)
        #Stop for 1 second
        INA.duty(0)
        INB.duty(0)
        time.sleep(1)
except:
    INA.duty(0)
    INB.duty(0)
    INA.deinit()
    INB.deinit()