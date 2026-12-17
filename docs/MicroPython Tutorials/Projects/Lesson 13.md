### Lesson 13 Morse Code

#### 13.1 Project Introduction

Morse code is a signal code made up of alternating on and off signals. Different sequences are used to represent English letters, numbers, and punctuation marks.

Now we will use it as the password for our door.

#### 13.2 About Morse Code

The characters corresponding to Morse code are shown below:

![](media/morse-code.png)

#### 13.3 Components

|![](media/esp32.png)|![](media/button.png)|![](media/servo.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus board *1|Button *2|180-degree servo *1|3P cable *2|
|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)| |
|I2C LCD1602 module *1|4P cable *1|USB cable *1| |

#### 13.4 Module Wiring Diagram

Button 1 at position ⑦ (left side) of the wooden house, button 2 at position ⑨ (right side), and the control pins for the door servo and I2C 1602 LCD module:

|Button 1 at position ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Button 2 at position ⑨ (right side) of the wooden house (S pin)|io32|
|Door servo (orange-yellow wire pin)|io13|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home is already assembled. You do not need to disassemble and reassemble or rewire the buttons, servo, or I2C 1602 LCD module. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt13.png)

#### 13.5 Experiment Code 

Simply use ![](media/morse-code1.png) as the correct password.

This is a simple way to implement button click, double-click, and long-press functions. For Morse code, a click represents “.” and a long press followed by release represents “-”. (“.” means click the button; “-” means hold the button for more than 2 seconds.)

Open the “Thonny” software, then click “This PC” → “D:” → “MicroPython Resources” → “MicroPython_Code”. Then double-click “Project_13_MorseCode.py” with the left mouse button.


```python
# Author : www.keyes-robot.com

# Import the machine, time and LCD modules. 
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
            time_count = time_count + 1  #Start counting how long the button is pressed
            sleep_ms(200)                #Increment the time by 200 ms
            btnVal1 = button1.value()
            if(btnVal1 == 1):
                count = count + 1
                print(count)
                print(time_count)
                if(time_count > 3):      #If the button is pressed for more than 200*3ms, add "-" to the password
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
```

#### 13.6 Experiment Results

Connect the wires according to the wiring diagram, connect the ESP32 controller board to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to run the sample code.

![](media/AB1.png)

After the sample code starts running, you will see the following: the LCD1602 displays “Enter password”. Click or long-press button 1 at position ⑦ (left side) of the wooden house to enter the password. If the password “-.-” is correct (“.” means click the button; “-” means hold the button for more than 2 seconds), press button 2 at position ⑨ (right side) of the wooden house. The door will rotate open and the LCD1602 will display “open”. Then, press and release button 2 at position ⑨ (right side) of the wooden house to rotate the door closed again. If you enter any other, incorrect password, the door will not move, and the LCD1602 will display error, then display enter again after 2 seconds.

![](media/WHAB1.png)

![Img](../../media/image-13.gif)

Click ![](media/1311.png)“Stop/Start backend process” to exit the program.