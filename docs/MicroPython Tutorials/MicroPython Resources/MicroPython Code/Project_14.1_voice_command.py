# Author: www.keyes-robot.com

from machine import UART, Pin, PWM
import time

# Define pin constants
RX_PIN = 27   # Pin GPT027 is RX
TX_PIN = 16   # Pin GPT016 is TX

# Use UART2 as an alternative (if the hardware connections allow)
uart = UART(2, baudrate=9600, rx=RX_PIN, tx=TX_PIN)
 
def loop():
    if uart.any():  # Check whether there is data to read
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