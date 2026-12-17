### Lesson 17: Voice-Enabled Rain Detection System

***Caution: Water splashed onto other sensors may cause a short circuit and device failure. Water splashed onto batteries may cause them to heat up or explode. Be especially careful when using the device, particularly when it is used by young children, who must be supervised by a parent or guardian. To ensure the safe operation of the device, follow the relevant usage guidelines and safety regulations.***

#### 17.1 Project Introduction

This tutorial explains how to create a rain detection system using a raindrop sensor, buzzer, I2C LCD1602 module, voice recognition module, and ESP32. When the sensor detects rain, the ESP32 can trigger various actions, such as sending a notification, activating a sprinkler, or turning on a buzzer. This system can be used to monitor rainfall in gardens or farms, or to detect leaks in roofs or buildings. The raindrop sensor can be easily connected to an ESP32 development board to create a simple and effective rain detection system.

When the raindrop sensor detects rain, it sends a signal to the ESP32 development board, which can trigger various actions. For example, a buzzer can sound an alarm to alert the user that it is raining, and the current rainfall percentage can be displayed on the I2C LCD1602 module. You can also speak a command such as “What is the current rainfall?” to the voice recognition module. After receiving the corresponding command, the module can announce the current rainfall percentage. This feature is especially useful for outdoor gardening or agriculture, allowing users to take the necessary precautions to avoid overwatering plants.

In addition, a rain detection system using a raindrop sensor and ESP32 can detect leaks in roofs or buildings, helping to prevent damage caused by water intrusion. Overall, the raindrop sensor is a versatile and effective tool for detecting the presence of water in a variety of applications.

#### 17.2 Components

|![](media/esp32.png)|![](media/SU-03T-1.png)|![](media/stem.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|Voice recognition module *1|Raindrop sensor* 1|3P cable *2|
|![](media/lcd2.png)|![](media/buzzer.png)|![](media/4p.png)|![](media/usb.png)|
|I2C LCD1602 module *1|Passive buzzer *1|4P cable *2|USB cable *1|


#### 17.3 Module Wiring Diagram

Control pins for the voice recognition module, passive buzzer, I2C LCD1602 module, and raindrop sensor:

|Raindrop sensor (S pin)|io26|
|-|-|
|Passive buzzer (S pin)|io25|
|Voice recognition module (TXD pin)|io16|
|Voice recognition module (RXD pin)|io27|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home device has already been assembled. You do not need to disassemble and reassemble or rewire the raindrop sensor, passive buzzer, I2C LCD1602 module, or voice recognition module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt18.png)

#### 17.4 Experimental Code

**Note: You can set the threshold values in the code according to your actual needs.**

Open the “Thonny” software, then click “This PC” → “D:” → “MicroPython Resources” → “MicroPython_Code”. Then double-click “Project_17_rainwater_detection_system.py” with the left mouse button.

```python
# Author : www.keyes-robot.com

from machine import Pin, PWM, I2C, UART, ADC
import time
import math

# Pin definitions
RX_PIN = 27
TX_PIN = 16
STEAM_PIN = 34
BUZZER_PIN = 25

# Variable definitions
yuyin = 0
analog_value = 0
value = 0

# LCD initialization
i2c = I2C(scl=Pin(22), sda=Pin(21), freq=400000)
lcd = None

try:
    from i2c_lcd import I2cLcd
    lcd = I2cLcd(i2c, 0x27, 2, 16)
    print("LCD initialization successful")
except:
    print("LCD initialization failed")

# SU-03T voice module serial port initialization
uart = UART(2, baudrate=9600, rx=RX_PIN, tx=TX_PIN)

# Raindrop sensor initialization (ADC)
steam_sensor = ADC(Pin(STEAM_PIN))
steam_sensor.atten(ADC.ATTN_11DB)  # Set measurement range to 0-3.3V

# Buzzer initialization (PWM)
buzzer = PWM(Pin(BUZZER_PIN))
buzzer.duty(0)  # Initially off

# Serial communication protocol definitions
UART_SEND_MAX = 32
UART_MSG_HEAD_LEN = 2
UART_MSG_FOOT_LEN = 2

# Message number definitions
U_MSG_bozhensgshu = 1
U_MSG_boxiaoshu = 2
U_MSG_bobao1 = 3
U_MSG_bobao2 = 4
U_MSG_bobao3 = 5
U_MSG_bobao4 = 6
U_MSG_bobao5 = 7
U_MSG_bobao6 = 8
U_MSG_bobao7 = 9
U_MSG_bobao8 = 10
U_MSG_bobao9 = 11
U_MSG_bobao10 = 12
U_MSG_bobao11 = 13
U_MSG_bobao12 = 14
U_MSG_bobao13 = 15
U_MSG_bobao14 = 16
U_MSG_bobao15 = 17
U_MSG_bobao16 = 18
U_MSG_bobao17 = 19
U_MSG_bobao18 = 20

# Message header and footer
g_uart_send_head = bytearray([0xaa, 0x55])
g_uart_send_foot = bytearray([0x55, 0xaa])

def uart_send_impl(buff):
    """Implement serial transmission"""
    uart.write(buff)

def int16_to_int32(value):
    """Convert a 16-bit integer to a 32-bit integer"""
    if value & 0x8000:  # Negative number
        return value | 0xFFFF0000
    else:  # Positive number
        return value

def uart_bobao3():
    """Announcement function 3"""
    buff = bytearray(UART_SEND_MAX)
    # Message header
    buff[0:2] = g_uart_send_head
    # Message number
    buff[2] = U_MSG_bobao3
    # Message footer
    buff[3:5] = g_uart_send_foot
    uart_send_impl(buff[:5])
    print("Sending announcement 3 command")

def uart_bozhensgshu(zhengshu):
    """Announce an integer"""
    buff = bytearray(UART_SEND_MAX)
    # Message header
    buff[0:2] = g_uart_send_head
    # Message number
    buff[2] = U_MSG_bozhensgshu
    # Integer data (32-bit, little-endian)
    value = int16_to_int32(zhengshu)
    buff[3] = value & 0xFF
    buff[4] = (value >> 8) & 0xFF
    buff[5] = (value >> 16) & 0xFF
    buff[6] = (value >> 24) & 0xFF
    # Message footer
    buff[7:9] = g_uart_send_foot
    uart_send_impl(buff[:9])
    print("Sending integer:", zhengshu)

def read_steam_sensor():
    """Read the raindrop sensor value"""
    global analog_value, value
    try:
        # Read analog value (ESP32 ADC is 12-bit, 0-4095)
        analog_value = steam_sensor.read()
        # Convert to a percentage (0-100%)
        value = round((analog_value / 4095.0) * 100)
        return True
    except Exception as e:
        print("Sensor read failed:", e)
        return False

def update_lcd():
    """Update LCD display"""
    if lcd:
        lcd.clear()
        lcd.move_to(0, 0)
        lcd.putstr("RainWater(%):")
        lcd.move_to(13, 0)
        lcd.putstr(str(value))

def play_buzzer_tone(frequency, duration):
    """Play a buzzer tone"""
    if frequency > 0:
        buzzer.freq(frequency)
        buzzer.duty(512)  # 50% duty cycle
        time.sleep_ms(duration)
        buzzer.duty(0)    # Turn off
    else:
        buzzer.duty(0)

def handle_buzzer_alarm():
    """Handle the buzzer alarm according to the rainfall"""
    if value >= 10 and value < 40:
        # Light rain alarm - 200Hz frequency
        for i in range(3):
            play_buzzer_tone(200, 100)
            time.sleep_ms(100)
        print("Light rain alarm - 200Hz frequency")
        
    elif value >= 40 and value <= 90:
        # Moderate rain alarm - 400Hz frequency
        for i in range(3):
            play_buzzer_tone(400, 100)
            time.sleep_ms(100)
        print("Moderate rain alarm - 400Hz frequency")
        
    elif value > 90:
        # Heavy rain alarm - 600Hz frequency
        for i in range(3):
            play_buzzer_tone(600, 100)
            time.sleep_ms(100)
        print("Heavy rain alarm - 600Hz frequency")

def handle_voice_command():
    """Handle voice commands"""
    global yuyin
    if uart.any():
        data = uart.read(1)
        if data:
            yuyin = data[0]  # Get byte value
            print("Voice command received:", yuyin)
            
            if yuyin == 49:  # Command 49: detect and announce rainfall
                if read_steam_sensor():
                    print("Current rainfall:", value, "%")
                    # Announcement sequence
                    time.sleep(3)
                    uart_bobao3()
                    time.sleep(3)
                    uart_bozhensgshu(value)
                    time.sleep(2)
                yuyin = 0
                return True
    return False

# Main loop
last_update_time = 0
update_interval = 500  # Update every 0.5 seconds

print("System startup complete; starting rainfall monitoring...")

while True:
    current_time = time.ticks_ms()
    
    # Handle voice commands
    handle_voice_command() 
    
    # Periodically update sensor data and display
    if time.ticks_diff(current_time, last_update_time) >= update_interval:
        if read_steam_sensor():
            # Print to serial port
            print("Rainfall: {}% (raw value: {})".format(value, analog_value))
            
            # Update LCD display
            update_lcd()
            
            # Handle buzzer alarm
            handle_buzzer_alarm()
        
        last_update_time = current_time
    
    time.sleep_ms(300)  # Brief delay
```

#### 17.5 Experiment Results

Connect the wires according to the wiring diagram. Connect the ESP32 controller board to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to run the example code.


![](media/AB1.png)

After the example code starts running, the I2C LCD1602 module display shows information about the current rainfall percentage (touch the sensing area of the raindrop sensor with a wet finger). The higher the rainfall percentage detected by the raindrop sensor, the louder the buzzer alarm sounds.

Speak into the microphone on the voice recognition module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it. The speaker will then play the reply “How can I help you?”;

After the voice recognition module wakes up, speak into the microphone and say a command such as “What is the current rainfall?” or “What is the current rain level?” The module will then announce “Reading the current rainfall for you” + “The current rainfall is [percentage] percent” + “the rainfall percentage calculated from the raindrop sensor’s analog value”.

![Img](../../media/image-17.gif)

Click ![](media/1311.png)“Stop/Start backend process” to exit the program.
