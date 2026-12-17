### Lesson 3: Desk Lamp

#### 3.1 Project Introduction

A typical desk lamp uses an LED and a button. Press the button to turn the light on or off.

When the button is pressed, the microcontroller reads a low level; when it is released, it reads a high level. In this experiment, we use the button and a yellow LED to create an extension: the yellow LED turns on when the button is pressed (that is, when a low level is read) and turns off when the button is released (that is, when a high level is read). This lets one module control another.

#### 3.2 Module Reference

![](media/button-schematic-diagram.png)

The schematic is shown below. The button has four pins: pins 1 and 3 are connected, and pins 2 and 4 are connected. When the button is not pressed, pins 1 and 3 are disconnected from pins 2 and 4, and signal terminal S reads a high level pulled up by the 4.7K pull-up resistor R1. When the button is pressed, pins 1 and 3 connect to pins 2 and 4. Signal terminal S is connected to GND, so the read level is low. In other words, the sensor signal terminal is low when the button is pressed and high when it is released.

#### 3.3 Required Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/button.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus mainboard *1|yellow LED module *1|button *1|3P cable *2|USB cable *1|

#### 3.4 Module Wiring Diagram

Button 1 and yellow LED control pins at position ⑦ (left side) of the Wooden House:

|Button 1 at position ⑦ (left side) of the Wooden House (S pin)|io4|
|-|-|
|Yellow LED (S pin)|io12|

⚠️ **Important: The smart home has already been assembled. You do not need to remove and reassemble or reconnect the button and LED modules. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt3.png)


#### 3.5 Experiment Code 1: Read Button Value

Read the state of the button at position ⑦ (left side) of the Wooden House and display it in the Serial Monitor. This lets you easily see the button state and obtain one of two values: 0 or 1.

```c
/*  
 * Project: button
 * Description: Read the button's high or low level
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#define btn1 4

void setup() {
  Serial.begin(9600);
  pinMode(btn1, INPUT);
}

void loop() {
  boolean btn1_val = digitalRead(btn1);
  Serial.print("button1 = ");
  Serial.println(btn1_val);
  delay(100);
}
```

#### 3.6 Experiment Results 1

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click ![](media/cou0.png) to upload the example code to the ESP32 mainboard. After the code uploads successfully, power on the board, open the Arduino IDE Serial Monitor, and set the baud rate to 9600, as shown below.

![](media/ide4.png)

Press button 1 at position ⑦ (left side) of the Wooden House again to see the button state change, as shown below.

![](media/button-value.png)

#### 3.7  Desk Lamp Experiment Code 2

Count the number of times button 1 at position ⑦ (left side) of the Wooden House is clicked, then take the count modulo 2. The resulting number is printed.

```c
/*  
 * Project: button_led
 * Description: Button-controlled LED
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#define btn1 4
#define led_y 12
int btn_count = 0; // Button counter

void setup() 
{
  Serial.begin(9600);
  pinMode(btn1, INPUT);
  pinMode(led_y, OUTPUT);
}

void loop() 
{
  boolean btn1_val = digitalRead(btn1);
  if(btn1_val == 0) // Button pressed
  {
    delay(10);  // Debounce delay of 10ms
    if(btn1_val == 0) // Confirm that the button is still pressed
    {
      boolean btn_state = 1;
      while(btn_state == 1) // Loop until the button is released
      {
        boolean btn_val = digitalRead(btn1);
        if(btn_val == 1)  // Button released
        {
          btn_count++;    // Increment the button counter
          Serial.println(btn_count);
          btn_state = 0;  // Exit the loop
        }
      }
    }
    boolean value = btn_count % 2; // Modulo operation (0 or 1)
    if(value == 1)
    {
      digitalWrite(led_y, HIGH); // Turn on the LED
    }
    else
    {
      digitalWrite(led_y, LOW); // Turn off the LED
    }
  }
}
```

#### 3.8 Experiment Results 2

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click ![](media/cou0.png) to upload the example code to the ESP32 mainboard. After the code uploads successfully, open the Serial Monitor and set the baud rate to 9600. The number of clicks on button 1 at position ⑦ (left side) of the Wooden House is printed. Click the button once to turn on the LED, then click it again to turn the LED off.

![Img](../../media/image-03.gif)

#### 3.9 Code Explanation

digitalRead(button): Reads the button's digital level, HIGH or LOW. If nothing is connected to the pin, digitalRead() can return HIGH or LOW (and may change randomly).

if..else.. statement: When the logical condition in the parentheses after if is true, the code inside the braces is executed; otherwise, the code after else inside {} is executed.