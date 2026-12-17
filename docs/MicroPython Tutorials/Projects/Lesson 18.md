### Lesson 18: Voice-Controlled Fan System

#### 18.1 Project Introduction

Summer is here, and fans have become little lifesavers at home and in shopping malls. But adjusting the fan speed manually every time can be a bit of a hassle, right? Imagine being able to simply speak and have the fan obey—how convenient would that be! Voice control is a real blessing for anyone who likes to take it easy. No hands needed: just give a voice command to turn the fan on or off, adjust its speed, and more.

Imagine coming home and saying a command such as “Turn on the fan” to feel a cool breeze right away. If the fan is running too slowly, say something like “Turn it up” to increase the airflow. If it is running too fast, say something like “Turn it down” to reduce the airflow. When you need to go out, say something like “Turn off the fan,” and it will stop immediately.

This convenience can greatly improve quality of life, especially for people with limited mobility and shopping mall owners.


The voice-controlled fan system combines a smart voice module and a motor module to adjust the temperature in your home using voice commands.

#### 18.2 Components

|![](media/esp32.png)|![](media/SU-03T-1.png)|![](media/motor.png)|
|-|-|-|
|ESP32 Plus mainboard *1|Smart voice module *1|130 motor module *1|
|![](media/fan2.png)|![](media/4p.png)|![](media/usb.png)|
|Fan blade *1|4P cable *2|USB cable *1|

#### 18.3 Wiring Diagram

Control pins for the smart voice module and 130 motor module:

|130 motor module (IN+ pin)|io19|
|-|-|
|130 motor module (IN- pin)|io18|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|


⚠️ **Important: The smart farm has already been assembled. You do not need to remove and reassemble or reconnect the motor module and smart voice module. The wiring diagram is included here again to help you write the code!**

![](media/pjt19.png)

#### 18.4 Example Code

Open the “Thonny” software, then click “This PC” → “D:” → “MicroPython Materials” → “MicroPython_Code”. Double-click “Project_18_voice_control_fan_system.py” with the left mouse button.

```Python
# Author : www.keyes-robot.com

from machine import UART, Pin, PWM
import time

# Define pin constants
RX_PIN = 27      # Pin GPT027 is RX
TX_PIN = 16      # Pin GPT016 is TX

# Two motor pins
INA =PWM(Pin(19,Pin.OUT),10000,0) #INA corresponds to IN+
INB =PWM(Pin(18,Pin.OUT),10000,2) #INB corresponds to IN-

# Use UART2 as an alternative (if the hardware connections allow)
uart = UART(2, baudrate=9600, rx=RX_PIN, tx=TX_PIN)

def setup():
    print("System starting...")
    INA.duty(0) # Turn the fan off initially
    INB.duty(0) 
    
def loop():
    if uart.any():  # Check whether data is available to read
        command = uart.read(1)  # Read one byte
        if command:
            command = command[0]  # Get the byte value
            
            if command == 5:
                INA.duty(700) #Duty cycle range: 0-1023
                INB.duty(0)
                print("Turn on the fan")
            elif command == 7:
                INA.duty(1000) 
                INB.duty(0)
                print("Increase the speed")
            elif command == 8:
                INA.duty(700) 
                INB.duty(0)
                print("Decrease the speed")
            elif command == 6:
                INA.duty(0) 
                INB.duty(0)
                print("Turn off the fan")
            else:
                print(f"Unknown command: {command}")
                return
            
            # Send the received command back (optional)
            uart.write(str(command).encode())
            print(f"Executing command: {command}")

# Main program
if __name__ == "__main__":
    setup()
    while True:
        loop()
        time.sleep(0.1)  # Brief delay to reduce CPU usage
```

#### 18.5 Experiment Results

Connect the wires according to the wiring diagram. Connect the ESP32 mainboard to the computer using a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to run the example code.

![](media/AB1.png)

Once the example code is running, control the fan by voice.

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it. The speaker will respond, “How can I help you?”;

After waking the smart voice module, say a command such as “Turn on the fan,” “Please turn on the fan,” or “Turn on the fan” into the microphone. The speaker will respond, “The fan has been turned on for you,” and the fan will start spinning;

Say a command such as “Increase the fan speed” or “A little faster” into the microphone. The speaker will respond, “The fan speed has been increased,” and the fan will spin faster;

Say “Decrease the fan speed” or “A little slower” into the microphone. The speaker will respond, “The fan speed has been reduced,” and the fan will spin more slowly;

Say a command such as “Turn off the fan,” “Please turn off the fan,” “Turn off the fan,” or “Switch off the fan” into the microphone. The speaker will respond, “The fan has been turned off for you,” and the fan will stop.

![Img](../../media/image-18.gif)

Click ![](media/1311.png)“Stop/Start Backend Process” to exit the program.

