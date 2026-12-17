/*  
 * Project: pyroelectric_led
 * Description: PIR sensor controls the yellow LED
 * Compilation IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#define pyroelectric 14
#define led_y 12  // Yellow LED pin definition

void setup() 
{
  Serial.begin(9600);
  pinMode(pyroelectric, INPUT);
  pinMode(led_y, OUTPUT);  // Set the pin to output mode
}

void loop() 
{
  boolean pyroelectric_val = digitalRead(pyroelectric);
  
  Serial.print("pyroelectric value = ");
  Serial.println(pyroelectric_val);
  
  delay(200);
  
  if(pyroelectric_val == 1)
  {
    digitalWrite(led_y, HIGH);  // Turn on the LED when motion is detected
  }
  else
  {
    digitalWrite(led_y, LOW);   // Turn off the LED when no motion is detected
  }
}