/*  
 * Project: pyroelectric
 * Description: Read the high and low levels of the PIR sensor
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#define pyroelectric 14

void setup() {
  Serial.begin(9600);
  pinMode(pyroelectric, INPUT);
}

void loop() {
  boolean pyroelectric_val = digitalRead(pyroelectric);
  Serial.print("pyroelectric value = ");
  Serial.println(pyroelectric_val);
  delay(200);
}
