### Lesson 13 Morse Code

#### 13.1 Project Introduction

Morse code is a signaling system made up of on-and-off signals. Different sequences are used to represent letters of the English alphabet, numbers, and punctuation marks.

Now we will use it as the password for our door.

#### 13.2 Morse Code Reference

The characters corresponding to Morse code are as follows:

![](media/morse-code.png)

#### 13.3 Components

|![](media/esp32.png)|![](media/button.png)|![](media/servo.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus board *1|Buttons *2|180-degree servo *1|3P cable *2|
|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)| |
|I2C LCD1602 module *1|4P cable *1|USB cable *1| |

#### 13.4 Module Wiring Diagram

Button 1 at position ⑦ (left) of the wooden house, button 2 at position ⑨ (right), and the control pins for the door servo and I2C 1602 LCD module:

|Button 1 at position ⑦ (left) of the wooden house (S pin)|io4|
|-|-|
|Button 2 at position ⑨ (right) of the wooden house (S pin)|io32|
|Door servo (orange-yellow wire pin)|io13|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home has already been assembled. There is no need to disassemble and reassemble or reconnect the buttons, servo, and I2C 1602 LCD module. The wiring diagram is provided again here to make it easier for you to write the code!**

![](media/pjt13.png)

#### 13.5 Example Code 

Simply use ![](media/morse-code1.png) as the correct password.

This example also uses the handy OneButton button library, which makes it easy to implement button clicks, double-clicks, long presses, and other functions. For Morse code, a click represents “.” and a long press followed by release represents “-”. (“.” means clicking the button, and “-” means holding the button for more than 2 seconds.)

```c
/*  
 * Project: mosDoor
 * Description: Two buttons control a door to simulate a combination lock
 * IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C mylcd(0x27,16,2);
#include "OneButton.h"
// Set up a new OneButton on pin 4.  
OneButton button1(4, true);
// Set up a new OneButton on pin 32.  
OneButton button2(32, true);
#include <ESP32Servo.h>
Servo myservo;
int servoPin = 13;
String password = "";
String correct_p = "-.-";  //password

void setup() {
  Serial.begin(115200);
  mylcd.init();
  mylcd.backlight();
  // Connect button 1 functions.
  button1.attachClick(click1);
  button1.attachLongPressStop(longPressStop1);
  // Connect button 2 functions.
  button2.attachClick(click2);
  button2.attachLongPressStop(longPressStop2);

  myservo.attach(servoPin); // Connect the servo on pin 13 to the servo object
  myservo.write(0);  //Initial state: door closed
  delay(1000);
  mylcd.setCursor(0, 0);
  mylcd.print("Enter password");
}

void loop() {
  // Continue checking the buttons:
  button1.tick();
  button2.tick();
  delay(10);
}

// ----- Button 1 callback function
// This function is called once when button1 is clicked (not double-clicked).
void click1() {
  Serial.print(".");
  password = password + '.';
  mylcd.setCursor(0, 1);
  mylcd.print(password);
} // click1

// This function is called once when button1 is released after being held down.
void longPressStop1() {
  Serial.print("-");
  password = password + '-';
  mylcd.setCursor(0, 1);
  mylcd.print(password);
} // longPressStop1

// ... The same applies to button 2:
void click2() {
  Serial.println(password);
  if(password == correct_p)
  {
    myservo.write(180);  //Open the door if the password is correct
    delay(1000);
    mylcd.clear();
    mylcd.setCursor(0, 0);
    mylcd.print("open");
  }
  else
  {
    mylcd.clear();
    mylcd.setCursor(0, 0);
    mylcd.print("error");
    delay(2000);
    mylcd.clear();
    mylcd.setCursor(0, 0);
    mylcd.print("enter again");
  }
  password = "";
} // click2

void longPressStop2() {
  //Serial.println("Button 2 longPress stop");
   myservo.write(0);  //Close the door
   delay(1000);
   mylcd.clear();
   mylcd.setCursor(0, 0);
   mylcd.print("close");
} // longPressStop2
```

#### 13.6 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 controller board. After the code uploads successfully, power on the board. The LCD1602 displays “Enter password”. Click or long-press button 1 at position ⑦ (left) of the wooden house to enter the password. If the password is correct, “-.-” (“.” means clicking the button, and “-” means holding the button for more than 2 seconds), then click button 2 at position ⑨ (right) of the wooden house. The door will open, and the LCD1602 will display “open”. Then long-press button 2 at position ⑨ (right) of the wooden house and release it to close the door. If you enter any other, incorrect password, the door will not move and the LCD1602 will display error. After two seconds, it will display enter again.

![Img](../../media/image-13.gif)
