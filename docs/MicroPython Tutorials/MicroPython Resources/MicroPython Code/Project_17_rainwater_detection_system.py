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
    print("LCD initialized successfully")
except:
    print("LCD initialization failed")

# SU-03T voice module serial initialization
uart = UART(2, baudrate=9600, rx=RX_PIN, tx=TX_PIN)

# Raindrop sensor initialization (ADC)
steam_sensor = ADC(Pin(STEAM_PIN))
steam_sensor.atten(ADC.ATTN_11DB)  # Set measurement range to 0-3.3V

# Buzzer initialization (PWM)
buzzer = PWM(Pin(BUZZER_PIN))
buzzer.duty(0)  # Off initially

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

# Message header and tail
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

def uart_bobao3():
    """Announcement function 3"""
    buff = bytearray(UART_SEND_MAX)
    # Message header
    buff[0:2] = g_uart_send_head
    # Message ID
    buff[2] = U_MSG_bobao3
    # Message tail
    buff[3:5] = g_uart_send_foot
    uart_send_impl(buff[:5])
    print("Sending announcement 3 command")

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
    # Message tail
    buff[7:9] = g_uart_send_foot
    uart_send_impl(buff[:9])
    print("Sending integer:", zhengshu)

def read_steam_sensor():
    """Read raindrop sensor value"""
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
    """Handle buzzer alerts according to rainfall amount"""
    if value >= 10 and value < 40:
        # Light rain alert - 200Hz frequency
        for i in range(3):
            play_buzzer_tone(200, 100)
            time.sleep_ms(100)
        print("Light rain alert - 200Hz frequency")
        
    elif value >= 40 and value <= 90:
        # Moderate rain alert - 400Hz frequency
        for i in range(3):
            play_buzzer_tone(400, 100)
            time.sleep_ms(100)
        print("Moderate rain alert - 400Hz frequency")
        
    elif value > 90:
        # Heavy rain alert - 600Hz frequency
        for i in range(3):
            play_buzzer_tone(600, 100)
            time.sleep_ms(100)
        print("Heavy rain alert - 600Hz frequency")

def handle_voice_command():
    """Handle voice commands"""
    global yuyin
    if uart.any():
        data = uart.read(1)
        if data:
            yuyin = data[0]  # Get byte value
            print("Voice command received:", yuyin)
            
            if yuyin == 49:  # Command 49: detect and announce rainfall amount
                if read_steam_sensor():
                    print("Current rainfall amount:", value, "%")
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
            # Print to serial
            print("Rainfall amount: {}% (raw value: {})".format(value, analog_value))
            
            # Update LCD display
            update_lcd()
            
            # Handle buzzer alerts
            handle_buzzer_alarm()
        
        last_update_time = current_time
    
    time.sleep_ms(300)  # Brief delay