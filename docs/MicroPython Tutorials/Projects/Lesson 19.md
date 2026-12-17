### Lesson 19  Voice-Controlled Temperature and Humidity System

#### 19.1 Project Introduction

This tutorial explains how to build an intelligent temperature and humidity control system using a temperature and humidity sensor, a fan module, a smart voice module, and an I2C LCD1602 module.

The system's temperature and humidity sensor measures the ambient temperature and humidity, and controls the fan to cool the environment as needed. When the temperature exceeds the set threshold, the system automatically turns on the fan to bring the ambient temperature below the set value. The I2C LCD1602 module displays the current temperature and humidity. You can also issue commands such as “What is the current temperature?” and “What is the current humidity?” to the smart voice module. When it receives a corresponding command, the module announces the current temperature and humidity percentage. This system can automatically regulate ambient temperature and humidity, making it useful for projects that require environmental control.

This application uses single-wire communication to read data from the XHT11 temperature and humidity sensor and display the temperature and humidity values on the I2C LCD1602 module. It can also announce the detected temperature and humidity. When the temperature or humidity exceeds a set threshold, the fan module turns on to lower the temperature and protect plants and animals in the home. This type of module is easy to install and offers powerful functionality. It can adjust its speed using PWM and transmit data over a single-wire connection. Overall, this application provides a practical solution for monitoring and controlling the home environment.

#### 19.2 Components

|![](media/esp32.png)|![](media/xht11.png)|![](media/SU-03T-1.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|XHT11 sensor *1|Smart voice module *1|3P cable *1|
|![](media/lcd2.png)|![](media/motor.png)|![](media/4p.png)|![](media/usb.png)|
|I2C LCD1602 module *1|130 motor module *1|4P cable *3|USB cable *1|

#### 19.3 Module Wiring Diagram

Control pins for the smart voice module, XHT11 temperature and humidity sensor, I2C LCD1602 module, and 130 motor module:

|XHT11 temperature and humidity sensor (S pin)|io17|
|-|-|
|130 motor module (IN+ pin)|io18|
|130 motor module (IN- pin)|io19|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home setup has already been assembled. You do not need to disassemble and reassemble or rewire the XHT11 temperature and humidity sensor, motor module, I2C LCD1602 module, or smart voice module. The wiring diagram is provided here for your convenience when writing the code!**

![](media/pjt20.png)

#### 19.4 Example Code 

⚠️ **Note: You can set the threshold values in the code according to your requirements.**

Open the “Thonny” software, then click “This PC” → “D:” → “MicroPython materials” → “MicroPython_code”. Double-click “Project_19_tem_hum_control_system.py” with the left mouse button.

```Python
# Author : www.keyes-robot.com

from machine import Pin, PWM, I2C, UART
import time
import dht

# Pin definitions
RX_PIN = 27
TX_PIN = 16
DHT11_PIN = 17
MOTOR_PIN1 = 19
MOTOR_PIN2 = 18

# Variable definitions
yuyin = 0
temperature = 0
humidity = 0

# LCD initialization
i2c = I2C(scl=Pin(22), sda=Pin(21), freq=400000)
lcd = None

try:
    from i2c_lcd import I2cLcd
    lcd = I2cLcd(i2c, 0x27, 2, 16)
except:
    print("LCD initialization failed")

# SU-03T voice module serial port initialization
uart = UART(2, baudrate=9600, rx=RX_PIN, tx=TX_PIN)

# DHT11 initialization
dht_sensor = dht.DHT11(Pin(DHT11_PIN))

# Motor initialization
motor_pin1 = Pin(MOTOR_PIN1, Pin.OUT)
motor_pin2 = Pin(MOTOR_PIN2, Pin.OUT)

# Serial communication protocol definitions
UART_SEND_MAX = 32
UART_MSG_HEAD_LEN = 2
UART_MSG_FOOT_LEN = 2

# Message ID definitions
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

def uart_bobao1():
    """Announcement function 1"""
    buff = bytearray(UART_SEND_MAX)
    # Message header
    buff[0:2] = g_uart_send_head
    # Message ID
    buff[2] = U_MSG_bobao1
    # Message footer
    buff[3:5] = g_uart_send_foot
    uart_send_impl(buff[:5])

def uart_bobao2():
    """Announcement function 2"""
    buff = bytearray(UART_SEND_MAX)
    # Message header
    buff[0:2] = g_uart_send_head
    # Message ID
    buff[2] = U_MSG_bobao2
    # Message footer
    buff[3:5] = g_uart_send_foot
    uart_send_impl(buff[:5])

def uart_bobao4():
    """Announcement function 4"""
    buff = bytearray(UART_SEND_MAX)
    # Message header
    buff[0:2] = g_uart_send_head
    # Message ID
    buff[2] = U_MSG_bobao4
    # Message footer
    buff[3:5] = g_uart_send_foot
    uart_send_impl(buff[:5])
    
def uart_bozhensgshu(zhengshu):
    """Announce an integer"""
    buff = bytearray(UART_SEND_MAX)
    # Message header
    buff[0:2] = g_uart_send_head
    # Message ID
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
    
def motor_control(enable):
    """Motor control"""
    if enable:
        # Motor forward
        motor_pin1.value(1)
        motor_pin2.value(0)
        print("Motor ON")
    else:
        # Motor braking
        motor_pin1.value(0)
        motor_pin2.value(0)
        print("Motor OFF")

def read_dht11():
    """Read DHT11 temperature and humidity"""
    global temperature, humidity
    try:
        dht_sensor.measure()
        temperature = dht_sensor.temperature()
        humidity = dht_sensor.humidity()
        return True
    except Exception as e:
        print("DHT11 read failed:", e)
        return False

def update_lcd():
    """Update LCD display"""
    if lcd:
        lcd.clear()
        lcd.move_to(0, 0)
        lcd.putstr("Temp(C):{}".format(temperature))
        lcd.move_to(0, 1)
        lcd.putstr("Hum(%RH):{}".format(humidity))

def handle_voice_command():
    """Handle voice commands"""
    global yuyin
    if uart.any():
        yuyin = uart.read(1)
        if yuyin:
            yuyin = yuyin[0]  # Get byte value
            print("Voice command received:", yuyin)
            
            if yuyin == 47:  # Measure and announce temperature
                if read_dht11():
                    print("Temperature:", temperature, "C")
                    time.sleep(3)
                    uart_bobao1()
                    time.sleep(2)
                    uart_bozhensgshu(temperature)
                    time.sleep(2)
                    uart_bobao2()
                    time.sleep(2)
                yuyin = 0 
                return True
                
            elif yuyin == 48:  # Measure and announce humidity
                if read_dht11():
                    print("Humidity:", humidity, "%")
                    time.sleep(3)
                    uart_bobao4()
                    time.sleep(3)
                    uart_bozhensgshu(humidity)
                    time.sleep(2)
                yuyin = 0
                return True
    return False

# Main loop
last_update_time = 0
update_interval = 2000  # Update every 2 seconds

while True:
    current_time = time.ticks_ms()
    
    # Handle voice commands
    handle_voice_command()
    
    # Periodically update temperature and humidity and refresh the display
    if time.ticks_diff(current_time, last_update_time) >= update_interval:
        if read_dht11():
            print("Temperature: {}C, Humidity: {}%".format(temperature, humidity))
            update_lcd()
            
            # Check thresholds and control the motor
            if temperature >= 28 or humidity > 70:
                motor_control(True)
            else:
                motor_control(False)
        
        last_update_time = current_time
    
    time.sleep_ms(100)  # Short delay
```

#### 19.5 Experiment Results 

Connect the wires according to the wiring diagram. Connect the ESP32 mainboard to the computer using a Micro USB data cable, and connect the external power supply. Then click the button ![](media/1305.png) to start running the example code.

![](media/AB1.png)


Once the example code starts running, the LCD1602 displays the ambient humidity and temperature measured by the XHT11 sensor in real time. When the air temperature is at least 28℃ or the air humidity is above 70%RH, the fan module turns on to cool and dehumidify the environment. When the air temperature is below 28℃ and the air humidity is at most 70%RH, the fan module turns off (the fan provides simulated cooling, so its cooling effect is limited). This enables automatic temperature and humidity control in the farm while saving energy.

Speak the wake word “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” into the microphone on the smart voice module to wake it. The speaker will then play the response “How can I help you?”;

After waking the smart voice module, say a command such as “What is the current temperature?” or “What is the temperature now?” into the microphone. It will then announce “Reading the temperature for you” + “The current temperature is” + “the temperature measured by the XHT11 temperature and humidity sensor” + “degrees”;

Say a command such as “What is the current humidity?” or “What is the humidity now?” into the microphone. It will then announce “Reading the humidity for you” + “The current humidity is” + “percent” + “the humidity measured by the XHT11 temperature and humidity sensor”.

![Img](../../media/image-19.gif)

Click ![](media/1311.png)“Stop/Start backend process” to exit the program.