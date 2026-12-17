/*  
 * Project: mosDoor
 * Description: Two buttons control a simulated password lock for a door
 * Compilation IDE：ARDUINO IDE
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
  // Link button 1 functionality.
  button1.attachClick(click1);
  button1.attachLongPressStop(longPressStop1);
  // Link button 2 functionality.
  button2.attachClick(click2);
  button2.attachLongPressStop(longPressStop2);

	myservo.attach(servoPin); // Attach the servo on pin 13 to the servo object
  myservo.write(0);  //Initial state is door closed
  delay(1000);
  mylcd.setCursor(0, 0);
  mylcd.print("Enter password");
}

void loop() {
  // Continue monitoring the button:
  button1.tick();
  button2.tick();
  delay(10);
}

// ----- Button 1 callback function
// This function is called when button1 is pressed once (not twice). Press the button).
void click1() {
  Serial.print(".");
  password = password + '.';
  mylcd.setCursor(0, 1);
  mylcd.print(password);
} // click1

// This function is called once when button1 is released after being held down for a long time.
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
