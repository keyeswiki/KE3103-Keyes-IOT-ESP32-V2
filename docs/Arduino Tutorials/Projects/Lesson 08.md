### Lesson 8: Fan

#### 8.1 Project Introduction

The 130 motor control module uses the HR1124S motor control chip. The HR1124S is a single-channel H-bridge driver chip for DC motor applications. Its H-bridge drive section uses PMOS and NMOS power transistors with low on-resistance. This low on-resistance reduces power loss in the chip, allowing it to operate safely for longer. In addition, the HR1124S has low standby and quiescent currents, making it suitable for toy applications.

This module is compatible with various microcontroller boards, such as the Arduino series. The module's red, reverse-polarity-protected terminal block has a 2.54 mm pitch. In this experiment, the motor's direction is controlled by the voltage polarity applied to the two signal terminals, IN+ and IN-. PWM output controls the fan speed, making the motor spin.

#### 8.2 Module Information

**(1) Component Overview:**

The 130 motor control module uses the HR1124S motor control chip. The HR1124S is a single-channel H-bridge driver chip for DC motor applications. Its H-bridge drive section uses PMOS and NMOS power transistors with low on-resistance. This low on-resistance reduces power loss in the chip, allowing it to operate safely for longer. In addition, the HR1124S has low standby and quiescent currents, making it suitable for toy applications.

This module is compatible with various microcontroller boards, such as the Arduino series. The module's red, reverse-polarity-protected terminal block has a 2.54 mm pitch. In this experiment, the motor's direction is controlled by the voltage polarity applied to the two signal terminals, IN+ and IN-. PWM output controls the fan speed, making the motor spin.

![](media/motor-schematic-diagram.png)

|Operating voltage:|3.3-5V(DC)|Maximum current:|200mA (DC5V)|
|-|-|-|-|
|Maximum power:|1W|Control interface:|Two digital ports (digital input)|
|Operating temperature:|-10°C ~+50°C|Environmental compliance:|ROHS|

**(2) Control Method**

Two pins are needed to control the fan motor: one pin is IN+ and the other is IN-. The PWM value ranges from 0 to 255. The fan spins when there is a sufficient difference between the PWM outputs of the two pins.

|IN+ - INB- = -45|Clockwise rotation|
|-|-|
|IN+- IN- ;= 45|Counterclockwise rotation|
|IN+ == 0 , IN- == 0|Stop|

#### 8.3 Required Components

|![](media/esp32.png)|![](media/button.png)|![](media/motor.png)|![](media/fan2.png)|
|-|-|-|-|
|ESP32 Plus board *1|Button *2|130 motor module *1|Fan blade *1|
|![](media/4p.png)|![](media/3p.png)|![](media/usb.png)||
|4P cable *1|3P cable *2|USB cable *1||

#### 8.4 Module Wiring Diagram

Button 1 at position ⑦ (left side) of the wooden house, button 2 at position ⑨ (right side) of the wooden house, and the control pins of the 130 motor module:

|Button 1 at position ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Button 2 at position ⑨ (right side) of the wooden house (S pin)|io32|
|Motor module IN+ pin|io19|
|Motor module IN- pin|io18|

⚠️ **Important: The smart home setup is already assembled. Do not disassemble and reassemble the button modules or the 130 motor module, or redo their wiring. The wiring diagram is provided here to help you write the code!**

![](media/pjt8.png)

#### 8.5 Experiment Code 1: Fan Control 

Control the fan's direction and speed.

```c
/*  
 * Project: Fan
 * Description: Fan rotation
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#define fanPin1 19
#define fanPin2 18

void setup() {
  pinMode(fanPin1, OUTPUT);
  pinMode(fanPin2, OUTPUT);
}

void loop() {
  digitalWrite(fanPin1, LOW); //pwm = 0
  analogWrite(fanPin2, 180);
  delay(3000);
  digitalWrite(fanPin1, LOW);
  digitalWrite(fanPin2, LOW);
  delay(1000);
  digitalWrite(fanPin1, HIGH); //pwm = 255
  analogWrite(fanPin2, 210);
  delay(3000);
  digitalWrite(fanPin1, LOW);
  digitalWrite(fanPin2, LOW);
  delay(1000);
}
```

#### 8.6 Experiment Results 1

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board (ESP32 Dev Module) and appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 board. After the code uploads successfully, power on the board. You will see the fan rotate clockwise and counterclockwise at different speeds.

![Img](../../media/image-08.gif)

#### 8.7 Experiment Code 2: Fan Control with Buttons 

This simple fan is switched on and off using button 1 at position ⑦ (left side) of the wooden house, while button 2 at position ⑨ (right side) controls the fan speed.

```c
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

int btn_count = 0;    // Count button 1 presses
int btn_count2 = 0;   // Count button 2 presses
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
          while(btn_state2 == 1) // Wait for the button to be released
          {
            boolean btn2_val = digitalRead(btn2);
            if(btn2_val == 1) // If the button is released
            {
              btn_count2++; // Increment the speed level
              if(btn_count2 > 3) // Cycle through levels 1-3
              {
                btn_count2 = 1;
              }
              
              // Set the speed based on the counter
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
      
      // Check whether the fan should be turned off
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
```

#### 8.8 Experiment Results 2

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board (ESP32 Dev Module) and appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 board. After the code uploads successfully, power on the board. First, press button 1 at position ⑦ (left side) of the wooden house to start the fan. Then press button 2 at position ⑨ (right side) to adjust the speed. Finally, press button 1 at position ⑦ (left side) again to stop the fan.

![Img](../../media/image-08-1.gif)