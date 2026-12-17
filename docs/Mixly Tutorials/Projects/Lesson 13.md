### Lesson 13: Morse Code

#### 13.1 Project Introduction

Morse code, also known as the Morse code cipher, is a signal code made up of short and long signals. Different sequences are used to represent different English letters, numbers, and punctuation marks.

Now we will use it as the password for our door.

#### 13.2 Reference Information on Morse Code

The characters corresponding to Morse code are as follows:

![](media/morse-code.png)

#### 13.3 Experiment Components

|![](media/esp32.png)|![](media/button.png)|![](media/servo.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus board *1|button *2|180-degree servo *1|3P cable *2|
|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)| |
|I2C LCD1602 module *1|4P cable *1|USB cable *1| |

#### 13.4 Module Wiring Diagram

Button 1 at position ⑦ (left side) of the wooden house, button 2 at position ⑨ (right side) of the wooden house, and the control pins for the door servo and I2C 1602 LCD module:

|Button 1 at position ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Button 2 at position ⑨ (right side) of the wooden house (S pin)|io32|
|Door servo (orange-yellow wire pin)|io13|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home has already been assembled, so there is no need to disassemble and reassemble the buttons, servo, and I2C 1602 LCD module or reconnect the wiring. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt13.png)

#### 13.5 Experiment Code 

Simply use morse code as the password.

The functions for single-clicking, double-clicking, and long-pressing the button are implemented very simply. For Morse code, a click represents “.” and a long press followed by release represents “-”. (“.” means clicking the button, and “-” means holding the button for more than 2 seconds.)

![](media/pjty19.png)

#### 13.7 Experiment Results

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload2.png) to upload the example code to the ESP32 main board. After the example code uploads successfully, power on the board. The LCD1602 displays “Enterpassword”. Click or long-press button 1 at position ⑦ (left side) of the wooden house to enter the password. If the password “.--.-.” is entered correctly (“.” means clicking the button, and “-” means holding the button for more than 2 seconds), then press button 2 at position ⑨ (right side) of the wooden house. The door will rotate open, and the LCD1602 will display “open”. After 3 seconds, the door will rotate closed, and the LCD1602 will display close. After 5 seconds, the LCD1602 will display enteragain. If any other incorrect password is entered, the door will not move and the LCD1602 will display error.

![](media/image-13.gif)