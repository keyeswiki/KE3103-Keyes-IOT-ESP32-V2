/*  
 * Project: auto_window
 * Description: Raindrop sensor controls the window
 * Compilation IDE：ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <ESP32Servo.h>

#define servoPin 5
#define waterPin 34
Servo myservo;


void setup() {
  Serial.begin(9600);
  pinMode(waterPin, INPUT);
  myservo.attach(servoPin);   // Connect the servo on pin 5 to the servo object
  myservo.write(100);
  delay(1000);
}

void loop() {
  int water_val = analogRead(waterPin);
  Serial.println(water_val);
  if(water_val > 1500) {
    myservo.write(0);
    delay(1000);
  }
  else {
    myservo.write(100);
    delay(1000);
  }
}
