### Lesson 6: Automatic Doors and Windows

#### 6.1 Project Introduction

When building a smart home, we often attach servos to doors, windows, and other fixtures. The servos can then turn to open or close the doors and windows, bringing smart functionality to everyday home life. An automatic door or window needs an actuator, so we use a 180-degree servo. Adding sensors makes the system even more automated. For example, adding a raindrop sensor can automatically close the windows when it rains, while adding an RFID reader can enable card-based door unlocking.

#### 6.2 Servo Reference

**Servo:** A servo is a position-controlled actuator consisting mainly of a housing, circuit board, coreless motor, gears, and position sensor. It works by receiving a signal from a receiver or microcontroller. A reference circuit inside the servo generates a reference signal with a 20 ms period and a 1.5 ms pulse width. The servo compares the received DC offset voltage with the potentiometer voltage to obtain a voltage difference. An IC on the circuit board determines the direction of rotation and drives the coreless motor. The motor's power is transmitted to the servo arm through reduction gears, while the position sensor sends back a signal to determine whether the target position has been reached. Servos are suitable for control systems that require continuously variable angles to be maintained. When the motor speed is constant, the reduction gear train turns the potentiometer until the voltage difference is zero, at which point the motor stops.

Servomotors are available in various specifications, but they all have three wires: brown, red, and orange (the colors may vary by manufacturer). Brown is GND, red is the positive power supply, and orange is the signal wire.

![](media/servo1.png)

The servo system is controlled by pulses of variable width, transmitted over the orange control wire. Typically, the reference signal period for PWM servo control is 20 ms (50 Hz). The theoretical pulse width range is 1 ms to 2 ms, corresponding to servo angles of 0° to 180°. In practice, however, the pulse width range for many servos is 0.5 ms to 2.5 ms; you should determine the exact range by testing.

![](media/servo2.png)

Testing shows that the servo's pulse width range is 0.65 ms to 2.5 ms. The control relationship for a 180-degree servo is as follows:

|High-level duration|Servo angle|Reference signal period (20ms)|
|-|-|-|
|0.65ms|0 degrees|0.65ms high + 19.35ms low|
|1.5ms|90 degrees|1.5ms high + 18.5ms low|
|2.5ms|180 degrees|2.5ms high + 17.5ms low|

**Servo specifications:**

|Operating voltage:|DC 4.8V〜6V|Operating angle range:|Approximately 180° (500→2500μsec)|
|-|-|-|-|
|Pulse width range:|500→2500 μsec|Dimensions:|22.9*12.2*30mm|

|No-load speed:|0.12±0.01 sec/60 degrees (DC 4.8V) 0.1±0.01 sec/60 degrees (DC 6V)|
|-|-|
|No-load current:|200±20mA (DC 4.8V) 220±20mA (DC 6V)|
|Stall torque:|1.3±0.01kg·cm (DC 4.8V) 1.5±0.1kg·cm (DC 6V)|
|Stall current:|≦850mA (DC 4.8V) ≦1000mA (DC 6V)|
|Standby current:|3±1mA (DC 4.8V) 4±1mA (DC 6V)|
|Weight:|9±1g (without servo horn)|
|Operating temperature:|-30℃~60℃|

#### 6.3 Experiment Components

|![](media/esp32.png)|![](media/stem.png)|![](media/servo.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus board *1|Raindrop sensor module *1|180-degree servo *2|3P cable *1|USB cable *1|

#### 6.4 Module Wiring Diagram

Control pins for the raindrop sensor, window servo, and door servo:

|Window servo (orange-yellow wire pin)|io5|
|-|-|
|Door servo (orange-yellow wire pin)|io13|
|Raindrop sensor (S pin)|io34|

⚠️ **Important: The smart home setup is already assembled. There is no need to remove and reassemble or rewire the raindrop sensor and servos. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt6.png)

#### 6.5 Experiment Code 1: Rotate the Door Back and Forth

```c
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
		// Move in 1-degree increments
		myservo.write(pos);    // Tell the servo to move to the position in variable “pos”
		delay(15);             // Wait 15ms for the servo to reach the position
	}
	for (pos = 180; pos >= 0; pos -= 1) { // From 180° to 0°
		myservo.write(pos);    // Tell the servo to move to the position in variable “pos”
		delay(15);             // Wait 15ms for the servo to reach the position
	}
}
```

#### 6.6 Experiment Results 1

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 controller board. After the code uploads successfully and the board is powered on, the smart home's door rotates back and forth from 0 to 180 degrees, moving 1° every 15ms.

![Img](../../media/image-06.gif)

#### 6.7 Experiment Code 2: Automatically Close the Window When It Rains

Use a window servo together with a raindrop sensor to build a device that automatically closes the window when it rains.

**Raindrop sensor:** This is an analog input sensor. The larger the area of its detection surface covered with water, the higher the value it returns (range: 0~4096).

```c
/*  
 * Project: auto_window
 * Description: Raindrop sensor controls the window
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <ESP32Servo.h>

#define servoPin 5
#define waterPin 34
Servo myservo;


void setup() {
  Serial.begin(9600);
  pinMode(waterPin, INPUT);
  myservo.attach(servoPin);   // Attach the servo on pin 5 to the servo object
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
```

#### 6.8 Experiment Results 2

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 controller board. After the code uploads successfully, the window opens automatically. Then touch the raindrop sensor with a damp hand; when the analog reading water_val>1500, the window will close.

![Img](../../media/image-06-1.gif)