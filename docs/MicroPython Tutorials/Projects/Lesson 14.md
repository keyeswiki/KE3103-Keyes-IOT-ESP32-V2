### Lesson 14: Voice-Controlled Lighting System

#### 14.1 Project Introduction

This tutorial first explains in detail how the smart voice module works, its pin functions, how to connect the circuit, and how to control it using a microcontroller such as the ESP32. Then, you will use the smart voice module to control an LED, enabling voice commands to turn the LED on and off and change its brightness.

#### 14.2 Module Information

![](media/SU-03T.png)

**Smart voice module:** Voice recognition is handled by the MUS516P6 offline voice recognition chip. The chip uses a 32-bit RSIC architecture core and includes a DSP instruction set specifically designed for signal processing and voice recognition, an FPU for floating-point operations, and an FFT accelerator. The smart voice module communicates with the host via serial communication and supports up to 150 voice commands. Voice commands and firmware can be customized on the user platform, and command phrases can be changed freely. Development is simple and requires no coding. The module includes a firmware download chip, so firmware can be downloaded using only a data cable. It supports voice-controlled volume adjustment and wake-word learning, with sensitive recognition and high accuracy.


**Technical Specifications:**

- Operating voltage: 3.3V~5.5V
- Load: LDO output 3.3V; external load must not exceed 150MA
- Power supply and standby current: 500MA/60MA
- Hardware: 10 IO ports / 1 UART (serial port) / 5 ADCs / 2 PWMs / 1 I2S / 1 SPI / 1 I2C
- Audio output: 1 MONO amplifier output interface
- Voice commands: 70 (supports up to 150)
- FLASH: 2M
- Speaker power: 8 ohms, 1W
- Supported languages: Default firmware supports Chinese (English firmware can also be generated)
- Operating temperature: 0~80℃
- Dimensions: 47.73mm*23.93mm
- Weight: 8.96g

#### 14.3 Importing Firmware

⚠️ **Important:** The smart voice module comes with the default voice firmware preinstalled, so you do not need to import it again. If the voice firmware has been lost or you want to import your own firmware, follow the instructions in [Voice Firmware Creation Guide](https://www.keyesrobot.cn/projects/KE4084/zh-cn/latest/).

⚠️ **Important:** The voice firmware we provide includes the default voice commands and spoken responses. For details, see [Default Voice Firmware](https://www.keyesrobot.cn/projects/KE4084/zh-cn/latest/), which lists some of the default voice commands and spoken responses. Please review it carefully.

#### 14.4 Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/SU-03T-1.png)|
|-|-|-|
|ESP32 Plus mainboard *1|Yellow LED module *1|Smart voice module *1|
|![](media/3p.png)|![](media/4p.png) |![](media/usb.png)|
|3P cable *2|4P cable *1|USB cable *1|

#### 14.5 Wiring Diagram

Control pins for the smart voice module and yellow LED module:

|Yellow LED (S pin)|io12|
|-|-|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|

⚠️ **Important: The smart home system is already assembled. You do not need to disassemble and reassemble or reconnect the smart voice module and yellow LED module. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt16.png)

#### 14.6 Voice Command Experiment Code 1

Wake up the smart voice module, read voice command phrases, and play spoken responses

Open the “Thonny” software, click “This PC” → “D:” → “MicroPython Materials” → “MicroPython_Code”. Then double-click “Project_14.1_voice_command.py” with the left mouse button.

```Python
# Author : www.keyes-robot.com

from machine import UART, Pin, PWM
import time

# Define pin constants
RX_PIN = 27   # Pin GPT027 is RX
TX_PIN = 16   # Pin GPT016 is TX

# Use UART2 as an alternative (if the hardware connections allow)
uart = UART(2, baudrate=9600, rx=RX_PIN, tx=TX_PIN)
 
def loop():
    if uart.any():  # Check whether data is available to read
        command = uart.read(1)  # Read one byte
        if command:
            command = command[0]  # Get the byte value
             
            # Echo the received command (optional)
            uart.write(str(command).encode())
            print(f"Execute command: {command}")

# Main program
if __name__ == "__main__":
    while True:
        loop()
        time.sleep(0.1)  # Brief delay to reduce CPU usage
```

#### 14.7 Experiment Results 1

Connect the wires according to the wiring diagram. Connect the ESP32 mainboard to the computer via a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to start running the example code.

![](media/WASZ2.jpg)

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it up. The speaker will play the response “How can I help you?” You can then view the command parameters corresponding to the voice commands received by the smart voice module in the serial monitor.

After the smart voice module wakes up, say “Turn on the desk lamp,” “Please turn on the light,” “Turn on the light,” “Switch on the light,” or “I'm home,” and the serial monitor will print the command parameter “1” while the speaker plays the corresponding response “The lighting has been turned on for you.”;

Say “Turn off the desk lamp,” “Please turn off the light,” “Turn off the light,” “I'm going to bed,” “Switch off the light,” or “I'm going out,” and the serial monitor will print the command parameter “2” while the speaker plays the corresponding response “The lighting has been turned off for you.”

Say “Make it brighter” or “Brighter,” and the serial monitor will print the command parameter “3” while the speaker plays the corresponding response “The light has been brightened.”;

Speak into the microphone on the smart voice module and say “Make it dimmer” or “Dimmer.” The serial monitor will print the command parameter “4” while the speaker plays the corresponding response “The light has been dimmed.”;

The remaining commands are not listed here individually. See the voice command and spoken response instructions below for the corresponding command parameters and message numbers:

For the default voice commands, spoken responses, and other details, see: [Default Voice Firmware](https://www.keyesrobot.cn/projects/KE4084/zh-cn/latest/)

![](media/AB1.png)


![](media/AQI11.png)

Click ![](media/1311.png) “Stop/Start backend process” to exit the program.

#### 14.8 Voice-Controlled Lighting System Experiment Code 2

Open the “Thonny” software, click “This PC” → “D:” → “MicroPython Materials” → “MicroPython_Code”. Then double-click “Project_14.2_voice_control_led.py” with the left mouse button.

```Python
# Author : www.keyes-robot.com

from machine import UART, Pin, PWM
import time

# Define pin constants
RX_PIN = 27   # Pin GPT027 is RX
TX_PIN = 16   # Pin GPT016 is TX
LED_PIN = 12  # Define the LED pin

# LED brightness levels
LED_OFF = 0
LED_DIM = 100
LED_MEDIUM = 150
LED_BRIGHT = 255

# Initialize LED PWM
led = PWM(Pin(LED_PIN))
led.freq(1000)  # Set the PWM frequency to 1kHz

# Use UART2 as an alternative (if the hardware connections allow)
uart = UART(2, baudrate=9600, rx=RX_PIN, tx=TX_PIN)
 
def setup():
    print("System starting...")
    analog_write(LED_OFF)  # Turn off the LED initially

def analog_write(value):
    """Set the LED brightness, mapping 0-255 to 0-1023"""
    pwm_value = int(value * 1023 / 255)
    led.duty(pwm_value)

def loop():
    if uart.any():  # Check whether data is available to read
        command = uart.read(1)  # Read one byte
        if command:
            command = command[0]  # Get the byte value
            
            if command == 1:
                analog_write(LED_MEDIUM)
                print("Set to medium brightness")
            elif command == 2:
                analog_write(LED_OFF)
                print("Turn off LED")
            elif command == 3:
                analog_write(LED_BRIGHT)
                print("Set to maximum brightness")
            elif command == 4:
                analog_write(LED_DIM)
                print("Set to dim light")
            else:
                print(f"Unknown command: {command}")
                return
            
            # Echo the received command (optional)
            uart.write(str(command).encode())
            print(f"Execute command: {command}")

# Main program
if __name__ == "__main__":
    setup()
    while True:
        loop()
        time.sleep(0.1)  # Brief delay to reduce CPU usage
```

#### 14.9 Experiment Results 2

Connect the wires according to the wiring diagram. Connect the ESP32 mainboard to the computer via a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to start running the example code.

![](media/AB1.png)

Once the example code is running, you can control the LED using the smart voice module.

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it up. The speaker will play the response “How can I help you?”;

After the smart voice module wakes up, say “Turn on the desk lamp,” “Please turn on the light,” “Turn on the light,” “Switch on the light,” or “I'm home.” The speaker will play the corresponding response “The lighting has been turned on for you,” and the LED will turn on;

Say “Make it brighter” or “Brighter.” The speaker will play the corresponding response “The light has been brightened,” and the LED will get brighter;

Say “Make it dimmer” or “Dimmer.” The speaker will play the corresponding response “The light has been dimmed,” and the LED will get dimmer;

Say “Turn off the desk lamp,” “Please turn off the light,” “Turn off the light,” “I'm going to bed,” “Switch off the light,” or “I'm going out.” The speaker will play the corresponding response “The lighting has been turned off for you,” and the LED will turn off.

![Img](../../media/image-14.gif)

Click ![](media/1311.png) “Stop/Start backend process” to exit the program.