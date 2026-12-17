### Lesson 13: Morse Code

#### 13.1 Project Introduction

Morse code, also known as the Morse code system, is a signal code made up of intermittent signals. Different sequences represent different English letters, numbers, and punctuation marks.

We will now use it as the password for our door.

#### 13.2 Information About Morse Code

The characters corresponding to Morse code are as follows:

![](media/morse-code.png)

#### 13.3 Components

|![](media/esp32.png)|![](media/button.png)|![](media/servo.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus board *1|Button *2|180-degree servo *1|3P cable *2|
|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)| |
|I2C LCD1602 module *1|4P cable *1|USB cable *1| |

#### 13.4 Module Wiring Diagram

Button 1 at position ⑦ (left side) of the wooden house, Button 2 at position ⑨ (right side), and the control pins for the door servo and I2C 1602 LCD module:

|Button 1 at position ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Button 2 at position ⑨ (right side) of the wooden house (S pin)|io32|
|Door servo (orange-yellow wire pin)|io13|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home has already been assembled. You do not need to disassemble and reassemble the buttons, servo, and I2C 1602 LCD module or redo their wiring. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt13.png)

#### 13.5 Experiment Code 

Simply use ![](media/morse-code2.png) as the correct password.

This program makes it easy to implement button clicks, double-clicks, and long presses. For Morse code, a click represents “.” and a long press followed by release represents “-”. (“.” means clicking the button; “-” means holding the button for more than 2 seconds.)

![](media/pjtx19.png)

#### 13.6 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload.png) to upload the example code to the ESP32 controller board. After the example code uploads successfully, power on the board. The LCD1602 displays “Enterpassword”. Click or long-press Button 1 at position ⑦ (left side) of the wooden house to enter the password. The correct password is “.--.-.” (“.” means clicking the button; “-” means holding the button for more than 2 seconds.) Then click Button 2 at position ⑨ (right side) of the wooden house. The door opens, and the LCD1602 displays “open”. After 3 seconds, the door closes and the LCD1602 displays close. After 5 seconds, the LCD1602 displays enteragain. If you enter any other, incorrect password, the door will not move, and the LCD1602 displays error.

![](media/image-13.gif)
