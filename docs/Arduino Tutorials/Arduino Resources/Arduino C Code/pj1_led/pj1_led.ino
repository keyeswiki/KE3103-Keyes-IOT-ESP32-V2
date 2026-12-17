/*  
 * Project: led
 * Description: LED blinking
 * Compile IDE：ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#define led_y 12  // Define the yellow LED pin as 12

void setup()  
{    // Code in the setup function runs only once  
  pinMode(led_y, OUTPUT);  // Set the pin to output mode 
}

void loop()  
{     // Code inside the loop function runs repeatedly
  digitalWrite(led_y, HIGH);  // Set the led_y pin to HIGH (turn on the LED)
  delay(200);     // Delay in milliseconds 
  digitalWrite(led_y, LOW);   // Set the led_y pin to LOW (turn off the LED)
  delay(200);  
}