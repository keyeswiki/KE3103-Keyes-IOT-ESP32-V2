### Lesson 10: Flammable Gas Detection

#### 10.1 Project Introduction

When the MQ-2 gas sensor detects a high concentration of flammable gas, the buzzer sounds an alarm and the display shows dangerous.

#### 10.2 Module Information

![](media/gas.png)

**(1) Component Overview**

**MQ-2 Analog Gas Sensor:** The gas-sensitive material used is tin dioxide (SnO2), which has low conductivity in clean air. When flammable gas is present in the sensor's environment, the sensor's conductivity increases as the concentration of flammable gas in the air increases. A simple circuit can convert changes in conductivity into an output signal corresponding to the gas concentration.

The MQ-2 analog gas sensor is highly sensitive to propane and smoke, and is also well suited to detecting natural gas and other flammable vapors. This sensor can detect a variety of flammable gases and is a low-cost option suitable for many applications.

It is widely used in household gas leak alarms, industrial flammable gas alarms, and portable gas detection instruments.

Additionally, after power is applied, an indicator on the sensor module lights green. Adjust the blue potentiometer (**using a flathead screwdriver**) until the other indicator (red) is at the threshold between off and on for maximum sensitivity.

![](media/gas1.png)

⚠️ **Important: The MQ-2 analog gas sensor must be heated for a while before use so that its output resistance and voltage are more accurate. However, the heating voltage should not be too high, or the internal signal wire may burn out.**

**(2) Specifications**

![](media/gas-schematic-diagram.png)

|Operating voltage:|3.3-5V|
|-|-|
|Operating current:|160mA (DC5V)|
|Operating temperature:|0°C ~ 40°C|
|Control interface:|Digital and analog outputs|
|Detection range:|300-10000ppm (flammable gases)|
|Concentration slope:|≤0.6(R3000ppm/R1000ppm C3H8)|
|Sensitivity:|Rs(in air)/Rs(1000ppm isobutane)≥5|
|Sensitive element surface resistance (Rs)|2KΩ-20KΩ(in 2000ppm C3H8 )|

#### 10.3 Experimental Components

|![](media/esp32.png)|![](media/gas.png)|![](media/buzzer.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|MQ2 sensor *1|Passive buzzer module *1|3P cable *1|
|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)| |
|I2C LCD1602 module *1|4P cable* 2|USB cable *1| |

#### 10.4 Module Wiring Diagram

Control pins for the MQ-2 gas sensor, passive buzzer, and I2C 1602 LCD module:

⚠️ **Important: The MQ-2 gas sensor has both digital and analog pins. In this project, we will connect only the sensor's digital pin (D pin) to IO23 to detect whether flammable gas is present.**

|MQ-2 gas sensor (D pin)|io23|
|-|-|
|Passive buzzer (S pin)|io25|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Note: The smart home setup has already been assembled, so you do not need to disassemble and reassemble or rewire the MQ-2 gas sensor, passive buzzer, and I2C 1602 LCD module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt10.png)

#### 10.5 Experimental Code 

```c
/*  
 * Project: gas_lcd
 * Description: LCD displays MQ2 gas readings and alerts for gas leaks
 * Compilation IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize the LCD and I2C address 0x27, with 16 columns and 2 rows
LiquidCrystal_I2C mylcd(0x27, 16, 2);

#define gasPin 23    // Gas sensor input pin
#define buzPin 25    // Buzzer output pin

// LCD display update status flags
boolean dangerDisplayed = 1;
boolean safetyDisplayed = 1;

void setup() {
  Serial.begin(9600);
  
  // Initialize the LCD
  mylcd.init();
  mylcd.backlight();
  mylcd.clear();
  
  // Set pin modes
  pinMode(buzPin, OUTPUT);
  pinMode(gasPin, INPUT);
  
  // Display the initial message
  mylcd.setCursor(0, 0);
  mylcd.print("safety");
}

void loop() {
  boolean gasVal = digitalRead(gasPin);  // Read the gas sensor value
  Serial.println(gasVal);
  
  if(gasVal == 0)  // If dangerous gas is detected
  {
    while(dangerDisplayed == 1)  // Update the display if needed
    {
      mylcd.clear();
      mylcd.setCursor(0, 0);
      mylcd.print("dangerous");
      dangerDisplayed = 0;
      safetyDisplayed = 1;
    }
    
    // Sound the buzzer alarm (short pulses)
    digitalWrite(buzPin, HIGH);
    delay(1);
    digitalWrite(buzPin, LOW);
    delay(1);
  }
  else  // No dangerous gas detected
  {
    digitalWrite(buzPin, LOW);  // Ensure the buzzer is off
    
    while(safetyDisplayed == 1)  // Update the display if needed
    {
      mylcd.clear();
      mylcd.setCursor(0, 0);
      mylcd.print("safety");
      dangerDisplayed = 1;
      safetyDisplayed = 0;
    }
  }
}
```

#### 10.6 Experimental Results

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button![](media/cou0.png) to upload the example code to the ESP32 mainboard. After the code uploads successfully and power is applied, the display shows safety under normal conditions. When the gas sensor detects a dangerous gas, such as a flammable alkane gas (use a lighter and gently press the gas release to release gas without lighting it; for safety, you can also breathe onto the sensor), the buzzer sounds an alarm when the concentration reaches a certain level, and the display shows dangerous.

![Img](../../media/image-10.gif)