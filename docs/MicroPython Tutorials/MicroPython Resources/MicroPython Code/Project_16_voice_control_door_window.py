from machine import Pin, PWM, UART
import time

# Pin definitions
RX_PIN = 27  # Voice module RX pin GPIO27
TX_PIN = 16  # Voice module TX pin GPIO16
SERVO_PIN_WINDOW = 5   # Window servo pin GPIO5
SERVO_PIN_DOOR = 13    # Door servo pin GPIO13

# Servo angle parameters (the PWM duty cycle range in MicroPython is usually 0-1023)
WINDOW_OPEN_ANGLE = 80 
WINDOW_CLOSE_ANGLE = 0
DOOR_OPEN_ANGLE = 175
DOOR_CLOSE_ANGLE = 0

# Voice command definitions
CMD_OPEN_WINDOW = 57
CMD_CLOSE_WINDOW = 58
CMD_OPEN_DOOR = 59
CMD_CLOSE_DOOR = 60

class ServoController:
    def __init__(self, pin, min_duty=25, max_duty=128, min_angle=0, max_angle=180):
        self.pwm = PWM(Pin(pin))
        self.pwm.freq(50)  # Servo frequency 50Hz
        self.min_duty = min_duty
        self.max_duty = max_duty
        self.min_angle = min_angle
        self.max_angle = max_angle
        self.current_angle = 0
        
    def angle_to_duty(self, angle):
        """Convert an angle to a PWM duty cycle"""
        angle = max(self.min_angle, min(self.max_angle, angle))
        return int(self.min_duty + (angle - self.min_angle) * 
                  (self.max_duty - self.min_duty) / (self.max_angle - self.min_angle))
    
    def write(self, angle):
        """Set the servo angle"""
        duty = self.angle_to_duty(angle)
        self.pwm.duty(duty)
        self.current_angle = angle
        time.sleep_ms(1000)  # Wait for the servo to move
    
    def detach(self):
        """Disconnect the servo (stop supplying power)"""
        self.pwm.deinit()

class VoiceControlSystem:
    def __init__(self):
        # Initialize the serial port (voice module)
        self.voice_uart = UART(2, baudrate=9600, rx=RX_PIN, tx=TX_PIN)
        
        # Initialize the servos
        self.window_servo = ServoController(SERVO_PIN_WINDOW)
        self.door_servo = ServoController(SERVO_PIN_DOOR)
        
        # State variables
        self.window_state = False  # False-closed, True-open
        self.door_state = False    # False-closed, True-open
        
        # Initialize position
        self.initialize_positions()
        
    def initialize_positions(self):
        """Initialize to the closed position"""
        print("Initializing system position...")
        self.window_servo.write(WINDOW_CLOSE_ANGLE)
        self.door_servo.write(DOOR_CLOSE_ANGLE)
        time.sleep_ms(1000)
        self.window_state = False
        self.door_state = False
        print("Initialization complete")
    
    def process_voice_command(self, command):
        """Process voice commands"""
        print("Received voice command:", command)
        
        if command == CMD_OPEN_WINDOW:
            self.control_window(True)
        elif command == CMD_CLOSE_WINDOW:
            self.control_window(False)
        elif command == CMD_OPEN_DOOR:
            self.control_door(True)
        elif command == CMD_CLOSE_DOOR:
            self.control_door(False)
        else:
            print("Unknown command, please try again")
    
    def control_window(self, open_cmd):
        """Control the window"""
        if open_cmd and not self.window_state:
            self.window_servo.write(WINDOW_OPEN_ANGLE)
            time.sleep_ms(1000)
            self.window_state = True
            print("Window opened")
        elif not open_cmd and self.window_state:
            self.window_servo.write(WINDOW_CLOSE_ANGLE)
            time.sleep_ms(1000)
            self.window_state = False
            print("Window closed")
        else:
            print("Window is already in the target state")
    
    def control_door(self, open_cmd):
        """Control the door"""
        if open_cmd and not self.door_state:
            self.door_servo.write(DOOR_OPEN_ANGLE)
            time.sleep_ms(1000)
            self.door_state = True
            print("Door opened")
        elif not open_cmd and self.door_state:
            self.door_servo.write(DOOR_CLOSE_ANGLE)
            time.sleep_ms(1000)
            self.door_state = False
            print("Door closed")
        else:
            print("Door is already in the target state")
    
    def get_system_status(self):
        """Get system status"""
        return {
            "window": "Open" if self.window_state else "Closed",
            "door": "Open" if self.door_state else "Closed"
        }
    
    def emergency_stop(self):
        """Emergency stop"""
        self.window_servo.detach()
        self.door_servo.detach()
        print("Emergency stop! Power to all servos has been cut")
    
    def run(self):
        """Main loop"""
        print("Smart voice-controlled door and window system started")
        print("Waiting for voice commands...")
        print("Available commands: 57-open window, 58-close window, 59-open door, 60-close door")
        
        while True:
            # Check for data from the voice module
            if self.voice_uart.any():
                try:
                    command = self.voice_uart.read(1)
                    if command:
                        self.process_voice_command(command[0])
                except Exception as e:
                    print("Error reading voice command:", e)
            
            time.sleep_ms(100)

# Extended functionality class
class EnhancedVoiceControlSystem(VoiceControlSystem):
    def __init__(self):
        super().__init__()
        self.manual_control_enabled = True
        
    def manual_control(self, device, action):
        """Manual control interface"""
        if not self.manual_control_enabled:
            print("Manual control is disabled")
            return
            
        if device == "window":
            self.control_window(action == "open")
        elif device == "door":
            self.control_door(action == "open")
        else:
            print("Unknown device")
    
    def set_servo_calibration(self, device, min_duty=None, max_duty=None):
        """Calibrate servo parameters"""
        servo = self.window_servo if device == "window" else self.door_servo
        
        if min_duty is not None:
            servo.min_duty = min_duty
        if max_duty is not None:
            servo.max_duty = max_duty
            
        print(f"{device} servo calibration complete: min_duty={servo.min_duty}, max_duty={servo.max_duty}")

# Create and run the system
if __name__ == "__main__":
    try:
        system = VoiceControlSystem()
        system.run()
    except KeyboardInterrupt:
        print("System stopped")
    except Exception as e:
        print("System error:", e)