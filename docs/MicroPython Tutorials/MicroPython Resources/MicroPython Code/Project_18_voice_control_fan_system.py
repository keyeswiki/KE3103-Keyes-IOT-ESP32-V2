# Author: www.keyes-robot.com

from machine import UART, Pin, PWM
import time

# Define pin constants
RX_PIN = 27      # Pin GPT027 is RX
TX_PIN = 16      # Pin GPT016 is TX

# The motor's two pins
INA =PWM(Pin(19,Pin.OUT),10000,0) #INA corresponds to IN+
INB =PWM(Pin(18,Pin.OUT),10000,2) #INB corresponds to IN-

# Use UART2 as an alternative (if the hardware connection allows)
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
                INA.duty(700) #Duty cycle range is 0-1023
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
            
            # Echo the received command (optional)
            uart.write(str(command).encode())
            print(f"Execute command: {command}")

# Main program
if __name__ == "__main__":
    setup()
    while True:
        loop()
        time.sleep(0.1)  # Brief delay to reduce CPU usage