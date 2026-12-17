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

# Serial communication protocol definition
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
    """Serial transmission implementation"""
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
        # Motor rotates forward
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
    """Process voice commands"""
    global yuyin
    if uart.any():
        yuyin = uart.read(1)
        if yuyin:
            yuyin = yuyin[0]  # Get byte value
            print("Voice command received:", yuyin)
            
            if yuyin == 47:  # Detect temperature and announce it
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
                
            elif yuyin == 48:  # Detect humidity and announce it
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
    
    # Process voice commands
    handle_voice_command()
    
    # Periodically update temperature, humidity, and display
    if time.ticks_diff(current_time, last_update_time) >= update_interval:
        if read_dht11():
            print("Temperature: {}C, humidity: {}%".format(temperature, humidity))
            update_lcd()
            
            # Check thresholds and control the motor
            if temperature >= 28 or humidity > 70:
                motor_control(True)
            else:
                motor_control(False)
        
        last_update_time = current_time
    
    time.sleep_ms(100)  # Brief delay