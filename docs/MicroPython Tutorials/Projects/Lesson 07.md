### Lesson 7: Ambient Lighting

#### 7.1 Project Introduction

The smart home's ambient lighting consists of four SK6812 RGB LEDs. RGB LEDs are simple lighting modules whose colors can be adjusted to produce different lighting effects. They are widely used for decorative lighting and venue arrangements in buildings, bridges, roads, gardens, courtyards, and floors, as well as for creating a festive atmosphere during Christmas, Halloween, Valentine's Day, Easter, National Day, and other holidays. In this experiment, we will create various lighting effects.

#### 7.2 Module Information

**SK6812RGB:** As shown in the schematic, these four RGB LEDs are connected in series. With sufficient voltage and current, hundreds of RGB LEDs can be connected and controlled individually with a single signal wire, allowing any LED to display any color. Each RGB LED is an independent pixel composed of the three primary colors R, G, and B. Each pixel supports 256 levels of brightness and can display 16,777,216 colors for full-color output. Each pixel also contains an intelligent digital interface, a data latch, and signal-conditioning and amplification circuitry. The built-in signal-conditioning circuit effectively ensures consistent pixel colors.

The data protocol uses single-wire return-to-zero communication. After a pixel is reset on power-up, its S pin receives data from the controller. The first 24 bits of data are captured by the first pixel and sent to its internal data latch. The 6812 RGB communication protocol and driver are already encapsulated at a lower level, so you can use them simply by calling the function interface. The LEDs offer low-voltage operation, energy efficiency, high brightness, a wide viewing angle, good consistency, ultra-low power consumption, and a long service life.

![](media/rgb1.png)

#### 7.3 Components

|![](media/esp32.png)|![](media/button.png)|![](media/SK6812RGB.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus board *1|Buttons *2|SK6812RGB LED *1|3P cables *3|USB cable *1|

#### 7.4 Module Wiring Diagram

Button 1 at position ⑦ (left) on the wooden house, button 2 at position ⑨ (right), and the control pin of the SK6812RGB LED module:

|SK6812RGB LED (S pin)|io26|
|-|-|
|Button 1 at position ⑦ (left) on the wooden house (S pin)|io4|
|Button 2 at position ⑨ (right) on the wooden house (S pin)|io32|

⚠️ **Important: The smart home is already assembled. You do not need to remove and reinstall the LED module or reconnect its wires. The wiring diagram is provided here to help you write the code!**

![](media/pjt7.png)

#### 7.5 Experiment Code 1: Controlling the SK6812  

Control the SK6812 to display various lighting effects

Open the “Thonny” software, click “This PC” → “D:” → “MicroPython materials” → “MicroPython_code”, then double-click “Project_07.1_RGB_sk6812.py” with the left mouse button.

```python
# Author: www.keyes-robot.com

# Import the Pin, neopiexl, and time modules.
from machine import Pin
import neopixel
import time

# Define the pin connected to the new pixel and the number of LEDs.
pin = Pin(26, Pin.OUT)
np = neopixel.NeoPixel(pin, 4) 

# Brightness: 0 - 255
brightness=100                                
colors=[[brightness,0,0],                    #Red
        [0,brightness,0],                    #Green
        [0,0,brightness],                    #Blue
        [brightness,brightness,brightness],  #White
        [0,0,0]]                             #Off

# Nest two for loops to make the module repeatedly display five states: red, green, blue, white, and off.    
while True:
    for i in range(0,5):
        for j in range(0,4):
            np[j]=colors[i]
            np.write()
            time.sleep_ms(50)
        time.sleep_ms(500)
    time.sleep_ms(500)
```

#### 7.6 Experiment Results 1

Connect the wires according to the wiring diagram. Connect the ESP32 controller board to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to start running the example code.

![](media/AB1.png)

After the example code starts running, you will see the smart home's ambient light display red, green, blue, and white, then turn off.


![Img](../../media/image-07.gif)

Click ![](media/1311.png) “Stop/Start backend process” to exit the program.

#### 7.7 Experiment Code 2: Changing Light Colors with Buttons 

Use the two buttons to switch the ambient light color left and right.

Open the “Thonny” software, click “This PC” → “D:” → “MicroPython materials” → “MicroPython_code”, then double-click “Project_07.2_btn_sk6812.py” with the left mouse button.


```python
# Author: www.keyes-robot.com

# Import the Pin, neopiexl, and time modules.
from machine import Pin
import neopixel
import time

button1 = Pin(4, Pin.IN, Pin.PULL_UP)
button2 = Pin(32, Pin.IN, Pin.PULL_UP)
count = 0

# Define the pin connected to the new pixel and the number of LEDs.
pin = Pin(26, Pin.OUT)
np = neopixel.NeoPixel(pin, 4) 

# Brightness: 0 - 255 
brightness=100                                
colors=[[0,0,0],                             #Off
        [brightness,0,0],                    #Red
        [0,brightness,0],                    #Green
        [0,0,brightness],                    #Blue
        [brightness,brightness,0],           #Yellow
        [brightness,0,brightness],           #Magenta
        [brightness,brightness,brightness]   #White
        ]                              

def func_color(val):
    for j in range(0,4):
        np[j]=colors[val]
        np.write()
        time.sleep_ms(50)
        
# Nest two for loops to make the module repeatedly display five states: red, green, blue, white, and off.    
while True:
    btnVal1 = button1.value()  # Read the value of button 1
    #print("button1 =",btnVal1)  #Print in the shell window
    if(btnVal1 == 0):
        time.sleep(0.01)
        while(btnVal1 == 0):
            btnVal1 = button1.value()
            if(btnVal1 == 1):
                count = count - 1
                print(count)
                if(count <= 0):
                    count = 0
                
    btnVal2 = button2.value()        
    if(btnVal2 == 0):
        time.sleep(0.01)
        while(btnVal2 == 0):
            btnVal2 = button2.value()
            if(btnVal2 == 1):
                count = count + 1
                print(count)
                if(count >= 6):
                    count = 6
    
    if(count == 0):
        func_color(0)
    elif(count == 1):
        func_color(1)
    elif(count == 2):
        func_color(2)
    elif(count == 3):
        func_color(3)
    elif(count == 4):
        func_color(4)
    elif(count == 5):
        func_color(5)
    elif(count == 6):
        func_color(6)
```

#### 7.8 Experiment Results 2

Connect the wires according to the wiring diagram. Connect the ESP32 controller board to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to start running the example code.

![](media/AB1.png)

After the example code starts running, click button 2 at position ⑨ (right) on the wooden house to cycle the SK6812RGB module through red, green, blue, yellow, magenta, and white. Click button 1 at position ⑦ (left) on the wooden house to cycle through magenta, yellow, blue, green, red, and off. Use buttons 1 and 2 at positions ⑦ (left) and ⑨ (right) on the wooden house to change the ambient light color.

![Img](../../media/image-07-1.gif)

Click ![](media/1311.png) “Stop/Start backend process” to exit the program.