/*  
 * Project: btn_fan
 * Description: Button-controlled fan, simulating a multi-speed fan
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#define fanPin1 19    // Fan control pin 1
#define fanPin2 18    // Fan control pin 2
#define btn1 4       // Button pin 1
#define btn2 32       // Button pin 2

int btn_count = 0;    // Count of button 1 presses
int btn_count2 = 0;   // Count of button 2 presses
int speed_val = 130;  // Initial fan speed (PWM value)

void setup() {
  Serial.begin(9600);
  pinMode(btn1, INPUT);
  pinMode(btn2, INPUT);
  pinMode(fanPin1, OUTPUT);
  pinMode(fanPin2, OUTPUT);
}

void loop() {
  boolean btn1_val = digitalRead(btn1);
  
  // Handle button 1 (power/speed control)
  if(btn1_val == 0) // If the button is pressed
  {
    delay(10);  // Debounce delay
    if(btn1_val == 0) // Confirm the button press
    {
      boolean btn_state = 1;
      while(btn_state == 1) // Wait for the button to be released
      {
        boolean btn_val = digitalRead(btn1);
        if(btn_val == 1)  // If the button is released
        {
          btn_count++;    // Increment the counter
          Serial.println(btn_count);
          btn_state = 0;  // Exit the loop
        }
      }
    }
    
    boolean power_state = btn_count % 2; // Toggle power state (0 or 1)
    
    while(power_state == 1) // While the fan is on
    {
      digitalWrite(fanPin1, LOW);  // Set direction
      analogWrite(fanPin2, speed_val); // Set speed
      
      // Handle button 2 (speed adjustment)
      boolean btn2_val = digitalRead(btn2);
      if(btn2_val == 0) // If the speed button is pressed
      {
        delay(10); // Debounce delay
        if(btn2_val == 0) // Confirm the press
        {
          boolean btn_state2 = 1;
          while(btn_state2 == 1) // Wait for release
          {
            boolean btn2_val = digitalRead(btn2);
            if(btn2_val == 1) // If the button is released
            {
              btn_count2++; // Increment the speed level
              if(btn_count2 > 3) // Cycle through 1–3
              {
                btn_count2 = 1;
              }
              
              // Set the speed based on the count
              switch(btn_count2)
              {
                case 1: 
                  speed_val = 130; // Low speed
                  Serial.println(speed_val);
                  break;
                case 2: 
                  speed_val = 180; // Medium speed
                  Serial.println(speed_val);
                  break;
                case 3: 
                  speed_val = 230; // High speed
                  Serial.println(speed_val);
                  break;
              }
              btn_state2 = 0;
            }
          }
        }
      }
      
      // Check whether the power is off
      btn1_val = digitalRead(btn1);
      if(btn1_val == 0) // If the power button is pressed
      {
        delay(10); // Debounce delay
        if(btn1_val == 0) // Confirm the press
        {
          digitalWrite(fanPin1, LOW); // Turn off the fan
          analogWrite(fanPin2, 0);
          power_state = 0;  // Exit the fan control loop
        }
      }
    }
  }
}