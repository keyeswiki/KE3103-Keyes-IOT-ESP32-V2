### Lesson 4: Motion-Activated Light

#### 4.1 Project Introduction

Like a button, a pyroelectric infrared motion sensor is a digital sensor with two possible states: 0 or 1. It can only detect people when they are moving.

Pyroelectric infrared motion sensors have many applications in everyday life, such as automatic lights on stairways and automatic faucets at sinks.

#### 4.2 Module Information

![](media/pir-schematic-diagram.png)

|Operating voltage:|DC 4.5-6.5V|
|-|-|
|Maximum operating current:|50MA|
|Quiescent current:|50uA|
|Control interface:|Digital output (high level: 3.3V, low level: 0V)|
|Control signal:|Digital signal 1/0|
|Operating temperature:|-10 ~ 50 ℃|
|Maximum detection range:|4 meters|
|Sensing angle:|＜100° cone angle|


#### 4.3 Component Overview

**Pyroelectric infrared motion sensor:** This is a pyroelectric infrared motion sensor based on the pyroelectric effect. It detects infrared signals emitted by moving people or animals. A Fresnel lens can extend the sensor's detection range. It primarily uses an RE200B-P sensor element. When a person or animal moves nearby, the sensor detects the infrared radiation, converts it into a digital signal, and outputs a high level. It can be used in a variety of applications to detect human movement. Traditional pyroelectric infrared sensors are large, have complex circuitry, and are not very reliable.

We are now introducing this new pyroelectric infrared motion sensor, which integrates a digital pyroelectric infrared sensor and connection pins. It features high sensitivity, strong reliability, ultra-low power consumption, a compact size, light weight, an ultra-low-voltage operating mode, and a simple peripheral circuit.

#### 4.4 Components

|![](media/esp32.png)|![](media/pir.png)|![](media/yellow-led2.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus mainboard *1|Pyroelectric infrared motion sensor *1|Yellow LED module *1|3P cable *2|USB cable *1|

#### 4.5 Module Wiring Diagram

Control pins for the pyroelectric infrared motion sensor and yellow LED:

|Pyroelectric infrared motion sensor (S pin)|io14|
|-|-|
|Yellow LED (S pin)|io12|

⚠️ **Important: The smart home system is already assembled. There is no need to remove and reinstall or reconnect the pyroelectric infrared motion sensor and LED module. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt4.png)

#### 4.6 Experiment Code 1: Reading the Pyroelectric Infrared Motion Sensor Value

Print the status value of the pyroelectric infrared motion sensor to the serial monitor.

```c
/*  
 * Project: pyroelectric
 * Description: Read the high or low level from the infrared motion sensor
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
```

#### 4.7 Experiment Results 1

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 development board. After the code uploads successfully, open the Serial Monitor and set the baud rate to 9600. The data printed in the Serial Monitor shows that the reading is 0 when you stand still in front of the sensor, and changes to 1 when you move slightly.

![](media/pjt-value.png)

#### 4.8  Experiment Code 2: Motion-Activated Light

The LED lights up as soon as someone moves in front of the pyroelectric infrared motion sensor.

```c
/*  
 * Project: pyroelectric_led
 * Description: Use the infrared motion sensor to control the yellow LED
 * Compile IDE: ARDUINO IDE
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
    digitalWrite(led_y, LOW);   // Turn off the LED when there is no motion
  }
}
```

#### 4.9 Experiment Results 2

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 development board. After the code uploads successfully, move your hand in front of the sensor. The LED lights up and turns off after you remain still for a few seconds.

![Img](../../media/image-04.gif)