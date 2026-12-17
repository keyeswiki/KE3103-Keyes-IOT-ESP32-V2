# Author : www.keyes-robot.com

from machine import UART, Pin, PWM
import time

# Define pin constants
RX_PIN = 27   # Pin GPT027 is RX
TX_PIN = 16   # Pin GPT016 is TX
LED_PIN = 12  # Define LED pin

# LED brightness levels
LED_OFF = 0
LED_DIM = 100
LED_MEDIUM = 150
LED_BRIGHT = 255

# Initialize LED PWM
led = PWM(Pin(LED_PIN))
led.freq(1000)  # Set PWM frequency to 1kHz

# Use UART2 as an alternative (if the hardware connection allows)
uart = UART(2, baudrate=9600, rx=RX_PIN, tx=TX_PIN)
 
def setup():
    print("System starting...")
    analog_write(LED_OFF)  # Turn off LED initially

def analog_write(value):
    """Set LED brightness, mapping 0-255 to 0-1023"""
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
            print(f"Executing command: {command}")

# Main program
if __name__ == "__main__":
    setup()
    while True:
        loop()
        time.sleep(0.1)  # Brief delay to reduce CPU usage