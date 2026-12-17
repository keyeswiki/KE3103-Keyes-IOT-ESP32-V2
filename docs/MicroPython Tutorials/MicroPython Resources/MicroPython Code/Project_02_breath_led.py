# Author : www.keyes-robot.com

import time
from machine import Pin,PWM

#The output method of ESP32 PWM pins differs from that of traditional controllers. The frequency and duty cycle can be changed through the PWM parameters during initialization.
#Set the output frequency of GPIO 12 to 10000Hz and the duty cycle to 0, then assign it to PWM.
pwm =PWM(Pin(12,Pin.OUT),10000,0)

try:
    while True: 
#The duty cycle ranges from 0-1023, so we use the first for loop to control PWM and change the duty cycle value,
#making the PWM output go from 0% -100%; use the second for loop to make the PWM output go from 100%-0%.
 
        for i in range(0,1023):
            pwm.duty(i)
            time.sleep_ms(1)
            
        for i in range(0,1023):
            pwm.duty(1023-i)
            time.sleep_ms(1)  
except:
#A hardware timer is enabled whenever PWM is used. Therefore, after each use of PWM,
#call deinit() to turn off the timer. Otherwise, PWM may not work the next time.
    pwm.deinit()