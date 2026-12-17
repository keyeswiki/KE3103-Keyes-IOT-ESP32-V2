# Author : www.keyes-robot.com

# Import the machine, time, and LCD modules. 
from machine import Pin, PWM
from time import sleep_ms, ticks_ms 
from machine import I2C, Pin 
from i2c_lcd import I2cLcd 

DEFAULT_I2C_ADDR = 0x27

i2c = I2C(scl=Pin(22), sda=Pin(21), freq=400000) 
lcd = I2cLcd(i2c, DEFAULT_I2C_ADDR, 2, 16)

button1 = Pin(4, Pin.IN, Pin.PULL_UP)
button2 = Pin(32, Pin.IN, Pin.PULL_UP)
count = 0
time_count = 0
password = ""   #Enter password
correct_password = "-.-"  #Correct password
lcd.move_to(0, 0)
lcd.putstr("Enter password")
pwm = PWM(Pin(13))  
pwm.freq(50)
pwm.duty(25)  #Close the door
sleep_ms(1000)

while True:
    btnVal1 = button1.value()  # Read the button value 1
    if(btnVal1 == 0):
        sleep_ms(10)
        while(btnVal1 == 0):
            time_count = time_count + 1  #Start timing how long the button is pressed
            sleep_ms(200)                #Increment the time by 200 ms
            btnVal1 = button1.value()
            if(btnVal1 == 1):
                count = count + 1
                print(count)
                print(time_count)
                if(time_count > 3):      #If the button is pressed for more than 200*3 ms, add "-" to the password
                    lcd.clear()
                    lcd.move_to(0, 1)
                    password = password + "-"
                else:
                    lcd.clear()
                    lcd.move_to(0, 1)
                    password = password + "."  #Otherwise, add "."
                lcd.putstr('{}'.format(password)) 
                time_count = 0
                 
    btnVal2 = button2.value()
    if(btnVal2 == 0):
        if(password == correct_password):  #If the entered password is correct
            lcd.clear()
            lcd.putstr("open")
            pwm.duty(120)  #Open the door
            password = ""  #Clear the password
            sleep_ms(1000)
        else:              #If the password is incorrect
            lcd.clear()
            lcd.putstr("close")
            pwm.duty(25)  #Close the door  
            sleep_ms(1000)
            lcd.clear()
            lcd.putstr("error")
            sleep_ms(1000)
            lcd.clear()
            lcd.putstr("enter again")
            password = ""  #Clear the password