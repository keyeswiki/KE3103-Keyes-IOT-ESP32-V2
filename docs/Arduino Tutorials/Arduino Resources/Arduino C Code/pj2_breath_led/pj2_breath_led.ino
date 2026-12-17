/*  
 * Project: breath_led
 * Description: LED gradually brightens and dims, creating a breathing-light effect
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <Arduino.h>
#define led_y 12    // Define the LED pin

void setup()
{
  pinMode(led_y, OUTPUT);  // Set the pin to output mode
}

void loop()
{
  for(int i = 0; i < 255; i++)  // For loop: increment variable i to 255
  {
    analogWrite(led_y, i);  // Use PWM output to control LED brightness
    delay(3);
  }
  
  for(int i = 255; i > 0; i--)  // For loop: decrement variable i to 0
  {
    analogWrite(led_y, i);
    delay(3);
  }
}