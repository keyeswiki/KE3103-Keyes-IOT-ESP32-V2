/*  
 * Project: Servo
 * Description: Door rotation
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <ESP32Servo.h>
Servo myservo;  // Create a servo object to control the servo
                // Up to 16 servo objects can be created on the ESP32
                
int pos = 0;    // Variable to store the servo position
// Recommended PWM GPIO pins on the ESP32 include 2,4,12-19,21-23,25-27,32-33 
int servoPin = 13;
                
void setup() {
	myservo.attach(servoPin); // Attach the servo on pin 5 to the servo object
  myservo.write(0);
	delay(1000);
}

void loop() {
	for (pos = 0; pos <= 180; pos += 1) { // From 0° to 180°
		// In 1-degree increments
		myservo.write(pos);    // Tell the servo to move to the position stored in the variable “pos”
		delay(15);             // Wait 15 ms for the servo to reach the position
	}
	for (pos = 180; pos >= 0; pos -= 1) { // From 180° to 0°
		myservo.write(pos);    // Tell the servo to move to the position stored in the variable “pos”
		delay(15);             // Wait 15 ms for the servo to reach the position
	}
}
