# Author: www.keyes-robot.com

from machine import Pin, PWM, ADC, I2C, UART
import time
import math

# Define pin constants
LED_PIN = 12
STEAM_PIN = 34
MOTOR_PIN1 = 19
MOTOR_PIN2 = 18
DHT11_PIN = 17
RX_PIN = 27
TX_PIN = 16
SERVO_PIN1 = 5
SERVO_PIN2 = 13
SK6812RGB_PIN = 26
RGB_COUNT = 4

# Initialize hardware
led = PWM(Pin(LED_PIN))  # Use PWM to control LED brightness
#led.freq(1000)

steam_sensor = ADC(Pin(STEAM_PIN))
steam_sensor.atten(ADC.ATTN_11DB)

motor1 = PWM(Pin(MOTOR_PIN1))
motor2 = PWM(Pin(MOTOR_PIN2))
motor1.freq(1000)
motor2.freq(1000)

# DHT11 sensor - simplified implementation; the dht library must be installed for actual use
dht_pin = Pin(DHT11_PIN, Pin.IN)

# Initialize servo
servo1 = PWM(Pin(SERVO_PIN1))
servo2 = PWM(Pin(SERVO_PIN2))
servo1.freq(50)
servo2.freq(50)

# Initialize NeoPixel
from neopixel import NeoPixel
strip = NeoPixel(Pin(SK6812RGB_PIN), RGB_COUNT)

# Initialize UART
uart = UART(2, baudrate=9600, rx=RX_PIN, tx=TX_PIN)

# Initialize LCD - simplified implementation
try:
    from lcd_api import LcdApi
    from i2c_lcd import I2cLcd
    I2C_ADDR = 0x27
    i2c = I2C(0, sda=Pin(21), scl=Pin(22))
    lcd = I2cLcd(i2c, I2C_ADDR, 2, 16)
    lcd_available = True
except:
    print("LCD initialization failed")
    lcd_available = False

# State variables
window_state = False
door_state = False 

# LED brightness levels (PWM duty cycle)
LED_OFF = 0
LED_DIM = 128      # about 50/255
LED_MEDIUM = 384   # about 150/255  
LED_BRIGHT = 1023  # maximum PWM value

# Servo angle parameters
WINDOW_OPEN_ANGLE = 80
WINDOW_CLOSE_ANGLE = 0
DOOR_OPEN_ANGLE = 170
DOOR_CLOSE_ANGLE = 0

# Global variables
cmd = 0
analog_value = 0
value1 = 0
temperature = 25  # default value
humidity = 50     # default value

# Function to convert servo angle to PWM duty cycle
def angle_to_duty(angle):
    # For a 50 Hz servo, 0.5 ms-2.5 ms pulses correspond to 0-180 degrees
    # ESP32 PWM resolution of 0-1023 corresponds to a 0-20 ms period
    min_duty = 25   # 0.5ms / 20ms * 1023 ≈ 25
    max_duty = 128  # 2.5ms / 20ms * 1023 ≈ 128
    return int(min_duty + (angle / 180) * (max_duty - min_duty))

# Window control functions
def open_window():
    global window_state
    if not window_state:
        servo1.duty(angle_to_duty(WINDOW_OPEN_ANGLE))
        window_state = True
        time.sleep(1)
        print("Window opened")
    else:
        print("Window is already open")

def close_window():
    global window_state
    if window_state:
        servo1.duty(angle_to_duty(WINDOW_CLOSE_ANGLE))
        window_state = False
        time.sleep(1)
        print("Window closed")
    else:
        print("Window is already closed")

# Door control functions
def open_door():
    global door_state
    if not door_state:
        servo2.duty(angle_to_duty(DOOR_OPEN_ANGLE))
        door_state = True
        time.sleep(1)
        print("Door opened")
    else:
        print("Door is already open")

def close_door():
    global door_state
    if door_state:
        servo2.duty(angle_to_duty(DOOR_CLOSE_ANGLE))
        door_state = False
        time.sleep(1)
        print("Door closed")
    else:
        print("Door is already closed")

# NeoPixel control functions
def color_wipe(color, wait):
    for i in range(len(strip)):
        strip[i] = color
        strip.write()
        time.sleep_ms(wait)

def theater_chase_rainbow(wait):
    for a in range(10):  # Reduce the number of iterations to speed up response
        for b in range(3):
            # Clear all pixels
            for i in range(len(strip)):
                strip[i] = (0, 0, 0)
            
            # Set the color of every third pixel
            for c in range(b, len(strip), 3):
                hue = (a * 65536 // 30 + c * 65536 // len(strip)) % 65536
                rgb = hsv_to_rgb(hue)
                strip[c] = rgb
            
            strip.write()
            time.sleep_ms(wait)

def hsv_to_rgb(hue):
    """Convert an HSV color to RGB"""
    hue = hue % 65536
    h = hue / 65536.0
    
    if h < 1/3:  # red to green
        r = int(255 * (1 - h * 3))
        g = int(255 * (h * 3))
        b = 0
    elif h < 2/3:  # green to blue
        r = 0
        g = int(255 * (2 - h * 3))
        b = int(255 * (h * 3 - 1))
    else:  # blue to red
        r = int(255 * (h * 3 - 2))
        g = 0
        b = int(255 * (3 - h * 3))
    
    return (r, g, b)

# Simplified DHT11 read function
def read_dht11():
    global temperature, humidity
    try:
        # Actual DHT11 read code should go here
        # Since there is no dht library, use simulated data
        temperature = 20 + (time.time() % 10)  # Simulate temperature changes
        humidity = 40 + (time.time() % 20)     # Simulate humidity changes
        return True
    except:
        return False

# Voice announcement function
def uart_bobao1():
    uart.write(b'\xaa\x55\x03\x55\xaa')  # U_MSG_bobao1 = 3

def uart_bobao2():
    uart.write(b'\xaa\x55\x04\x55\xaa')  # U_MSG_bobao2 = 4

def uart_bobao3():
    uart.write(b'\xaa\x55\x05\x55\xaa')  # U_MSG_bobao3 = 5

def uart_bobao4():
    uart.write(b'\xaa\x55\x06\x55\xaa')  # U_MSG_bobao4 = 6

def uart_bozhensgshu(value):
    """Announce an integer value"""
    data = bytearray(b'\xaa\x55\x01')  # U_MSG_bozhensgshu = 1
    # Add a 4-byte integer value (little-endian)
    data.extend(value.to_bytes(4, 'little'))
    data.extend(b'\x55\xaa')
    uart.write(data)

# LCD display function
def update_lcd():
    if lcd_available:
        lcd.clear()
        lcd.move_to(2, 0)
        lcd.putstr("Voice Control")
        lcd.move_to(3, 1)
        lcd.putstr("Smart Home")

# Process voice commands
def handle_voice_command(cmd):   
    # LED control
    if cmd == 1:
        led.duty(LED_MEDIUM)
    elif cmd == 2:
        led.duty(LED_OFF)
    elif cmd == 3:
        led.duty(LED_BRIGHT)
    elif cmd == 4:
        led.duty(LED_DIM)
    
    # Fan control
    elif cmd == 5:
        motor1.duty(400)  # about 40% power
        motor2.duty(0)
    elif cmd == 6:
        motor1.duty(0)
        motor2.duty(0)
    elif cmd == 7:
        motor1.duty(800)  # about 80% power
        motor2.duty(0)
    elif cmd == 8:
        motor1.duty(400)
        motor2.duty(0)
    
    # RGB light control
    elif cmd == 13:
        color_wipe((255, 0, 0), 50)  # red
    elif cmd == 14:
        color_wipe((0, 0, 0), 50)    # off
    elif cmd == 15:
        color_wipe((0, 255, 0), 50)  # green
    elif cmd == 16:
        color_wipe((0, 0, 0), 50)
    elif cmd == 17:
        color_wipe((0, 0, 255), 50)  # blue
    elif cmd == 18:
        color_wipe((0, 0, 0), 50)
    elif cmd == 36:
        theater_chase_rainbow(50)  # rainbow colors
    elif cmd == 37:
        color_wipe((0, 0, 0), 50)
    
    # Door and window control
    elif cmd == 57:
        open_window()
    elif cmd == 58:
        close_window()
    elif cmd == 59:
        open_door()
    elif cmd == 60:
        close_door()
    
    # Voice announcement
    elif cmd == 47:
        cmd = 0
        time.sleep(2)
        uart_bobao1()
        time.sleep(2)
        uart_bozhensgshu(temperature)
        time.sleep(2)
        uart_bobao2()
        time.sleep(2)
    
    elif cmd == 48:
        cmd = 0
        time.sleep(2)
        uart_bobao4()
        time.sleep(2)
        uart_bozhensgshu(humidity)
        time.sleep(2)
    
    elif cmd == 49:
        cmd = 0
        time.sleep(3)
        uart_bobao3()
        time.sleep(3)
        uart_bozhensgshu(value1)
        time.sleep(2)

# Main loop
def main_loop():
    global cmd, analog_value, value1
    
    # Initialization
    close_window()
    close_door()
    color_wipe((0, 0, 0), 50)
    update_lcd()
    
    while True:
        # Read sensor data
        read_dht11()
        analog_value = steam_sensor.read()
        value1 = round((analog_value / 4095.0) * 100)
        
        # Process UART commands
        if uart.any():
            data = uart.read(1)
            if data:
                cmd = data[0] 
                print("Executing command:", cmd)
                handle_voice_command(cmd)

# Start the main loop
if __name__ == "__main__":
    try:
        main_loop()
    except KeyboardInterrupt:
        # Clean up resources
        led.duty(0)
        motor1.duty(0)
        motor2.duty(0)
        color_wipe((0, 0, 0), 50)
        print("Program stopped")