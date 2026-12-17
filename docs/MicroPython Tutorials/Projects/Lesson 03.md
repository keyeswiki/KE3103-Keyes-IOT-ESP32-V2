### Lesson 3: Desk Lamp

#### 3.1 Project Introduction

A typical desk lamp uses an LED and a button. Press the button to turn the light on or off.

When the button is pressed, the microcontroller reads a low level; when it is released, it reads a high level. In this experiment, we use a button and a yellow LED to build an extension: the yellow LED turns on when the button is pressed (that is, when a low level is read) and turns off when the button is released (that is, when a high level is read). This lets one module control another.

#### 3.2 Module Reference

![](media/button-schematic-diagram.png)

See the schematic. The button has four pins: pins 1 and 3 are connected, as are pins 2 and 4. When the button is not pressed, pins 1/3 are disconnected from pins 2/4. The 4.7K pull-up resistor R1 pulls the signal pin S high. When the button is pressed, pins 1/3 connect to pins 2/4, connecting signal pin S to GND. The signal is then read as low. In other words, the sensor signal pin is low when the button is pressed and high when it is released.

#### 3.3 Experiment Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/button.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus mainboard *1|Yellow LED module *1|Button *1|3P cable *2|USB cable *1|

#### 3.4 Module Wiring Diagram

Button 1 and yellow LED control pins at position ⑦ (left side) of the wooden house:

|Button 1 at position ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Yellow LED (S pin)|io12|

⚠️ **Important: The smart home has already been assembled. There is no need to remove and reassemble or reconnect the button and LED modules. The wiring diagram is provided again here to make it easier for you to write the code!**

![](media/pjt3.png)


#### 3.5 Experiment Code 1: Reading the Button Value

Read the state of Button 1 at position ⑦ (left side) of the wooden house and print it in the Shell window. This lets you see the button state directly as one of two values: 0 or 1.

Open “Thonny,” click “This PC” → “D:” → “MicroPython Materials” → “MicroPython_Code,” then double-click “Project_03.1_button.py” with the left mouse button.

```python
# Author : www.keyes-robot.com

from machine import Pin
import time

button1 = Pin(4, Pin.IN, Pin.PULL_UP)

while True:
    btnVal1 = button1.value()  # Read the value of button 1
    print("button1 =",btnVal1)  #Print in the Shell window
    time.sleep(0.1) #Delay 0.1 seconds
```


#### 3.6 Experiment Results 1

Connect the wires according to the wiring diagram. Connect the ESP32 mainboard to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to run the example code. After power-up, the button value is printed in the Shell window when the button is not pressed. Press Button 1 at position ⑦ (left side) of the wooden house to see the button state change, as shown below.

![](media/CDA1.png)

Click ![](media/1311.png) “Stop/Restart Backend” to exit the program.

#### 3.7  Desk Lamp Experiment Code 2 

Count the number of times Button 1 at position ⑦ (left side) of the wooden house is clicked, then calculate the remainder when the count is divided by 2. The corresponding number will be printed.

Open “Thonny,” click “This PC” → “D:” → “MicroPython Materials” → “MicroPython_Code,” then double-click “Project_03.2_button_led.py” with the left mouse button.

```python
# Author : www.keyes-robot.com

from machine import Pin
import time

button1 = Pin(4, Pin.IN, Pin.PULL_UP)
led = Pin(12, Pin.OUT)
count = 0

while True:
    btnVal1 = button1.value()  # Read the value of button 1
    #print("button1 =",btnVal1)  #Print in the Shell window
    if(btnVal1 == 0):
        time.sleep(0.01)
        while(btnVal1 == 0):
            btnVal1 = button1.value()
            if(btnVal1 == 1):
                count = count + 1
                print(count)
    val = count % 2
    if(val == 1):
        led.value(1)
    else:
        led.value(0)
    time.sleep(0.1) #Delay 0.1 seconds
```

#### 3.8 Experiment Results 2

Connect the wires according to the wiring diagram. Connect the ESP32 mainboard to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to run the example code.

![](media/AB1.png)

After the example code starts running, the number of times Button 1 at position ⑦ (left side) of the wooden house has been clicked is printed in the Shell window. Click Button 1 once to turn on the LED, then click it again to turn off the LED.

![Img](../../media/image-03.gif)

![](media/CDA2.png)

Click ![](media/1311.png) “Stop/Restart Backend” to exit the program.