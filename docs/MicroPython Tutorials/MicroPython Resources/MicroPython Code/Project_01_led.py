# Author : www.keyes-robot.com

from machine import Pin
import time

led = Pin(12, Pin.OUT)# Create an LED object, connect the external LED to pin 12, and set pin 12 to output mode
while True:
    led.value(1)# Turn on the LED
    time.sleep(1)# Delay for 1 second
    led.value(0)# Turn off the LED
    time.sleep(1)# Delay for 1 second