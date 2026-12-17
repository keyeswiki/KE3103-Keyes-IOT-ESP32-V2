### Lesson 21 WiFi + Webpage Control of LED and Fan

#### 21.1 Project Overview

The Internet of Things (IoT) connects hardware devices to a network. The most convenient way to connect to a network is via WiFi. The ESP32 Plus controller board has a built-in WiFi module, so connecting our smart home to a network is relatively simple.

We will connect the smart home to a local area network, such as your home WiFi or a hotspot enabled on your phone. Once connected, it will be assigned an address that can be used for communication. We will print the assigned address in the Shell window.

This project covers ESP32 WiFi configuration, webpage setup, and code writing to implement remote monitoring and control of an LED and fan through a WiFi webpage.

#### 21.2 Related Information

Station mode: When the ESP32 is set to Station mode, it acts as a WiFi client. It can connect to a router and communicate with other devices on the router's network over WiFi. As shown below, the PC is connected to the router. For the ESP32 to communicate with the PC, it must also connect to the router.

![](media/station.jpeg)

#### 21.3 Required Components

|![](media/esp32.png)|![](media/motor.png)|![](media/yellow-led2.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus board *1|130 motor module *1|Yellow LED module *1|3P cable *1|
|![](media/lcd2.png)|![](media/fan2.png)|![](media/4p.png)|![](media/usb.png)|
|I2C LCD1602 module *1|Fan blade *1|4P cable *2|USB cable *1|

#### 21.4 Module Wiring Diagram

Control pins for the yellow LED, I2C 1602 LCD module, and 130 motor module:

|Yellow LED (S pin)|io12|
|-|-|
|130 motor module (IN+ pin)|io19|
|130 motor module (IN- pin)|io18|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home has already been assembled. You do not need to take apart and reassemble or rewire the yellow LED, I2C 1602 LCD module, or 130 motor module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt14.png)

#### 21.5 WiFi Webpage Control of LED and Fan: Experiment Code

Open the “Thonny” software, then click “This PC” → “D:” → “Python materials” → “Python_code”. Double-click “Project_21_wifi_control_led_fan.py” with the left mouse button.

⚠️ <span style="color: rgb(255, 76, 65);">**Important:**</span> After opening the code file, update the WiFi name and password that the ESP32 board will use to connect. Replace `ChinaNet-2.4G-0DF0` and `ChinaNet@233` with your own Wi-Fi name and password, respectively. You must update the WiFi name and password before uploading the example code below; otherwise, your ESP32 board will not be able to connect to the network.

```python
SSID = "ChinaNet-2.4G-0DF0"  # Replace with your Wi-Fi name
PASSWORD = "ChinaNet@233"  # Replace with your Wi-Fi password
```
⚠️ **Note:** Make sure the WiFi name and password in the code match the network used by your computer, phone/tablet, ESP32 board, and router. They must all be on the same local network (WiFi).

⚠️ **Note:** WiFi must use the 2.4Ghz band; otherwise, the ESP32 cannot connect to WiFi.

```python
# Author : www.keyes-robot.com

from machine import Pin, ADC, PWM, I2C
from time import sleep_ms, ticks_ms  
from i2c_lcd import I2cLcd 
import network
import socket
import time
import math

# WiFi configuration, used to connect to Wi-Fi
SSID = "ChinaNet-2.4G-0DF0"  # Replace with your Wi-Fi name
PASSWORD = "ChinaNet@233"  # Replace with your Wi-Fi password

# Pin definitions
FAN_PIN1 = 19  # Fan direction control pin
FAN_PIN2 = 18  # Fan PWM speed control pin
LED_PIN = 12   # LED PWM dimming pin

# Initialize LCD
DEFAULT_I2C_ADDR = 0x27
i2c = I2C(scl=Pin(22), sda=Pin(21), freq=400000) 
lcd = I2cLcd(i2c, DEFAULT_I2C_ADDR, 2, 16)

# Fan control helper function
class FanController:
    def __init__(self, dir_pin, pwm_pin):
        self.dir_pin = Pin(dir_pin, Pin.OUT)
        self.pwm = PWM(Pin(pwm_pin))
        self.pwm.freq(1000)  # 1kHz PWM frequency
        self.current_speed = 0
        self.is_running = False
        self.stop()
        print(f"Fan controller initialized: DIR={dir_pin}, PWM={pwm_pin}")
    
    def set_speed(self, speed_percent):
        """Set fan speed to 0-100% - precise mapping"""
        speed_percent = max(0, min(100, speed_percent))
        
        # Calculate the PWM duty cycle precisely
        duty = int(speed_percent * 10.23)  # 0-100% corresponds to 0-1023
        
        if speed_percent == 0:
            self.dir_pin.value(0)
            self.pwm.duty(0)
            self.is_running = False
        else:
            self.dir_pin.value(0)  # Set direction
            self.pwm.duty(duty)
            self.is_running = True
        
        self.current_speed = speed_percent
        
        # Precise speed description
        speed_desc = self.get_speed_description(speed_percent)
        print(f"Fan speed: {speed_percent}% - {speed_desc} (duty: {duty})")
        
        return speed_percent
    
    def get_speed_description(self, speed):
        """Get the precise speed description"""
        if speed == 0: return "Stopped"
        elif speed <= 10: return "Very low speed"
        elif speed <= 25: return "Low speed"
        elif speed <= 50: return "Medium-low speed" 
        elif speed <= 75: return "Medium-high speed"
        elif speed <= 90: return "High speed"
        else: return "Full speed"
    
    def stop(self):
        """Stop the fan"""
        self.dir_pin.value(0)
        self.pwm.duty(0)
        self.current_speed = 0
        self.is_running = False
        print("Fan stopped")
    
    def get_status(self):
        return {
            "running": self.is_running,
            "speed": self.current_speed,
            "speed_desc": self.get_speed_description(self.current_speed),
            "duty": self.pwm.duty()
        }
    
    def deinit(self):
        self.stop()
        self.pwm.deinit()

# Yellow LED control helper function
class LEDController:
    def __init__(self, pin):
        self.pwm = PWM(Pin(pin))
        self.pwm.freq(1000)  # 1kHz PWM frequency
        self.current_brightness = 0
        self.is_on = False
        self.set_brightness(0)
        print(f"LED controller initialized: PIN={pin}")
    
    def set_brightness(self, brightness_percent):
        """Set LED brightness to 0-100% - precise mapping"""
        brightness_percent = max(0, min(100, brightness_percent))
        
        # Calculate the PWM duty cycle precisely
        duty = int(brightness_percent * 10.23)  # 0-100% corresponds to 0-1023
        self.pwm.duty(duty)
        self.current_brightness = brightness_percent
        self.is_on = brightness_percent > 0
        
        # Precise brightness description
        brightness_desc = self.get_brightness_description(brightness_percent)
        print(f"LED brightness: {brightness_percent}% - {brightness_desc} (duty: {duty})")
        
        return brightness_percent
    
    def get_brightness_description(self, brightness):
        """Get the precise brightness description"""
        if brightness == 0: return "Off"
        elif brightness <= 10: return "Dim glow"
        elif brightness <= 25: return "Dim light"
        elif brightness <= 50: return "Soft light"
        elif brightness <= 75: return "Bright light"
        elif brightness <= 90: return "Strong light"
        else: return "Maximum brightness"
    
    def fade_in(self, duration_ms=2000):
        """LED fade-in effect - precise percentage changes"""
        print("LED fading in...")
        steps = 100  # More steps produce smoother changes
        delay = duration_ms // steps
        
        for i in range(steps + 1):
            brightness = int((i / steps) * 100)
            self.set_brightness(brightness)
            time.sleep_ms(delay)
    
    def fade_out(self, duration_ms=2000):
        """LED fade-out effect - precise percentage changes"""
        print("LED fading out...")
        steps = 100  # More steps produce smoother changes
        delay = duration_ms // steps
        
        for i in range(steps, -1, -1):
            brightness = int((i / steps) * 100)
            self.set_brightness(brightness)
            time.sleep_ms(delay)
    
    def breath_effect(self, cycles=3, duration_ms=3000):
        """Breathing LED effect - precise percentage changes"""
        print(f"LED breathing effect, {cycles} cycles...")
        for cycle in range(cycles):
            print(f"Breathing cycle {cycle + 1}/{cycles}")
            self.fade_in(duration_ms // 2)
            self.fade_out(duration_ms // 2)
    
    def get_status(self):
        return {
            "on": self.is_on,
            "brightness": self.current_brightness,
            "brightness_desc": self.get_brightness_description(self.current_brightness),
            "duty": self.pwm.duty()
        }
    
    def deinit(self):
        self.set_brightness(0)
        self.pwm.deinit()

# Create device instances
fan = FanController(FAN_PIN1, FAN_PIN2)
led = LEDController(LED_PIN)

# WiFi connection helper function
def connect_wifi():
    """Connect to WiFi"""
    wlan = network.WLAN(network.STA_IF)
    wlan.active(True)
    
    if not wlan.isconnected():
        print(f"Connecting to WiFi: {SSID}")
        wlan.connect(SSID, PASSWORD)
        
        timeout = 30
        while not wlan.isconnected() and timeout > 0:
            time.sleep(1)
            print('.', end='')
            timeout -= 1
    
    if wlan.isconnected():
        ip = wlan.ifconfig()[0]
        print(f"\nWiFi connected successfully!")
        print(f"SSID: {SSID}")
        print(f"IP address: {ip}")
        return ip
    else:
        print("\nWiFi connection failed!")
        return None

# Control page HTML
def create_html_page():
    """Generate the control page HTML - optimized to display precise values"""
    html = """HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n
<!DOCTYPE html>
<html>
<head>
    <title>ESP32 Precise PWM Control</title>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }
        
        body {
            font-family: 'Arial', sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
            padding: 20px;
        }
        
        .container {
            max-width: 1000px;
            margin: 0 auto;
            background: white;
            border-radius: 20px;
            box-shadow: 0 15px 30px rgba(0,0,0,0.1);
            overflow: hidden;
        }
        
        .header {
            background: linear-gradient(135deg, #4facfe 0%, #00f2fe 100%);
            color: white;
            padding: 30px;
            text-align: center;
        }
        
        .header h1 {
            font-size: 2.5em;
            margin-bottom: 10px;
        }
        
        .control-panels {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 20px;
            padding: 30px;
        }
        
        @media (max-width: 768px) {
            .control-panels {
                grid-template-columns: 1fr;
            }
        }
        
        .panel {
            background: #f8f9fa;
            border-radius: 15px;
            padding: 25px;
            box-shadow: 0 5px 15px rgba(0,0,0,0.1);
        }
        
        .panel-title {
            font-size: 1.5em;
            color: #495057;
            margin-bottom: 20px;
            text-align: center;
            display: flex;
            align-items: center;
            justify-content: center;
            gap: 10px;
        }
        
        .status-display {
            background: white;
            border-radius: 10px;
            padding: 15px;
            margin-bottom: 20px;
            text-align: center;
            border: 2px solid #e9ecef;
        }
        
        .status-value {
            font-size: 2em;
            font-weight: bold;
            color: #2196F3;
            margin: 10px 0;
        }
        
        .status-description {
            font-size: 1.1em;
            color: #28a745;
            font-weight: bold;
            margin: 5px 0;
        }
        
        .status-label {
            font-size: 0.9em;
            color: #6c757d;
        }
        
        .slider-control {
            margin: 25px 0;
        }
        
        .slider {
            width: 100%;
            height: 25px;
            margin: 20px 0;
            -webkit-appearance: none;
            border-radius: 12px;
            outline: none;
        }
        
        .fan-slider {
            background: linear-gradient(90deg, #4CAF50, #FFC107, #F44336);
        }
        
        .led-slider {
            background: linear-gradient(90deg, #000, #666, #FFF);
        }
        
        .slider::-webkit-slider-thumb {
            -webkit-appearance: none;
            width: 35px;
            height: 35px;
            background: #2196F3;
            border-radius: 50%;
            cursor: pointer;
            box-shadow: 0 2px 10px rgba(33,150,243,0.4);
            border: 3px solid white;
        }
        
        .value-display {
            font-size: 3em;
            font-weight: bold;
            text-align: center;
            margin: 20px 0;
            font-family: 'Courier New', monospace;
        }
        
        .fan-value {
            color: #2196F3;
            text-shadow: 2px 2px 4px rgba(33,150,243,0.3);
        }
        
        .led-value {
            color: #FFC107;
            text-shadow: 2px 2px 4px rgba(255,193,7,0.3);
        }
        
        .preset-buttons {
            display: grid;
            grid-template-columns: repeat(5, 1fr);
            gap: 8px;
            margin: 20px 0;
        }
        
        .effect-buttons {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 10px;
            margin: 20px 0;
        }
        
        .btn {
            padding: 12px 8px;
            border: none;
            border-radius: 8px;
            font-size: 0.9em;
            font-weight: bold;
            cursor: pointer;
            transition: all 0.3s ease;
            box-shadow: 0 4px 15px rgba(0,0,0,0.1);
        }
        
        .btn:hover {
            transform: translateY(-2px);
            box-shadow: 0 6px 20px rgba(0,0,0,0.15);
        }
        
        .btn:active {
            transform: translateY(0);
        }
        
        .btn-fan { background: #2196F3; color: white; }
        .btn-led { background: #FFC107; color: black; }
        .btn-effect { background: #9C27B0; color: white; }
        .btn-stop { background: #dc3545; color: white; }
        
        .visualization {
            text-align: center;
            margin: 20px 0;
            padding: 20px;
            background: white;
            border-radius: 10px;
        }
        
        .fan-visual {
            font-size: 4em;
            color: #2196F3;
            transition: all 0.5s ease;
        }
        
        .led-visual {
            font-size: 4em;
            transition: all 0.3s ease;
        }
        
        .fan-spinning {
            animation: spin linear infinite;
        }
        
        @keyframes spin {
            from { transform: rotate(0deg); }
            to { transform: rotate(360deg); }
        }
        
        .led-on {
            color: #FFC107;
            text-shadow: 0 0 20px #FFC107, 0 0 40px #FFC107;
        }
        
        .response-message {
            text-align: center;
            padding: 15px;
            margin: 20px 0;
            border-radius: 10px;
            font-weight: bold;
            display: none;
        }
        
        .success { background: #d4edda; color: #155724; }
        .error { background: #f8d7da; color: #721c24; }
        
        .speed-labels, .brightness-labels {
            display: flex;
            justify-content: space-between;
            margin-top: -5px;
            font-size: 0.8em;
            color: #6c757d;
            font-weight: bold;
        }
        
        .precision-info {
            text-align: center;
            font-size: 0.9em;
            color: #6c757d;
            margin-top: 10px;
            font-style: italic;
        }
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1>🎯 Precise PWM Control</h1>
            <p>Precise speed/brightness values | 0-100% linear control</p>
        </div>
        
        <div class="control-panels">
            <!-- Fan control panel -->
            <div class="panel">
                <h2 class="panel-title">🌬️ Fan Speed Control</h2>
                
                <div class="visualization">
                    <div class="fan-visual" id="fan-visual">🌀</div>
                </div>
                
                <div class="status-display">
                    <div class="status-label">Current Speed</div>
                    <div class="status-value" id="fan-current-speed">0%</div>
                    <div class="status-description" id="fan-speed-desc">Stopped</div>
                    <div class="status-label" id="fan-status-text">Fan Status</div>
                </div>
                
                <div class="slider-control">
                    <div class="value-display fan-value" id="fan-speed-display">0%</div>
                    <input type="range" min="0" max="100" value="0" class="slider fan-slider" id="fan-slider" step="1">
                    <div class="speed-labels">
                        <span>0%</span>
                        <span>25%</span>
                        <span>50%</span>
                        <span>75%</span>
                        <span>100%</span>
                    </div>
                    <div class="precision-info">Precise mapping: 0-100% linear control</div>
                </div>
                
                <div class="preset-buttons">
                    <button class="btn btn-fan" onclick="setFanSpeed(0)">0%<br>Stop</button>
                    <button class="btn btn-fan" onclick="setFanSpeed(25)">25%<br>Low speed</button>
                    <button class="btn btn-fan" onclick="setFanSpeed(50)">50%<br>Medium speed</button>
                    <button class="btn btn-fan" onclick="setFanSpeed(75)">75%<br>High speed</button>
                    <button class="btn btn-fan" onclick="setFanSpeed(100)">100%<br>Full speed</button>
                </div>
            </div>
            
            <!-- LED control panel -->
            <div class="panel">
                <h2 class="panel-title">💡 LED Brightness Control</h2>
                
                <div class="visualization">
                    <div class="led-visual" id="led-visual">💡</div>
                </div>
                
                <div class="status-display">
                    <div class="status-label">Current Brightness</div>
                    <div class="status-value" id="led-current-brightness">0%</div>
                    <div class="status-description" id="led-brightness-desc">Off</div>
                    <div class="status-label" id="led-status-text">LED Status</div>
                </div>
                
                <div class="slider-control">
                    <div class="value-display led-value" id="led-brightness-display">0%</div>
                    <input type="range" min="0" max="100" value="0" class="slider led-slider" id="led-slider" step="1">
                    <div class="brightness-labels">
                        <span>0%</span>
                        <span>25%</span>
                        <span>50%</span>
                        <span>75%</span>
                        <span>100%</span>
                    </div>
                    <div class="precision-info">Precise mapping: 0-100% linear dimming</div>
                </div>
                
                <div class="preset-buttons">
                    <button class="btn btn-led" onclick="setLEDBrightness(0)">0%<br>Off</button>
                    <button class="btn btn-led" onclick="setLEDBrightness(25)">25%<br>Dim light</button>
                    <button class="btn btn-led" onclick="setLEDBrightness(50)">50%<br>Soft light</button>
                    <button class="btn btn-led" onclick="setLEDBrightness(75)">75%<br>Bright light</button>
                    <button class="btn btn-led" onclick="setLEDBrightness(100)">100%<br>Maximum brightness</button>
                </div>
                
                <div class="effect-buttons">
                    <button class="btn btn-effect" onclick="ledFadeIn()">Fade-in effect</button>
                    <button class="btn btn-effect" onclick="ledFadeOut()">Fade-out effect</button>
                    <button class="btn btn-effect" onclick="ledBreath()">Breathing effect</button>
                    <button class="btn btn-stop" onclick="setLEDBrightness(0)">Turn all off</button>
                </div>
            </div>
        </div>
        
        <div class="response-message" id="response-message"></div>
    </div>

    <script>
        // Fan control
        const fanSlider = document.getElementById('fan-slider');
        const fanSpeedDisplay = document.getElementById('fan-speed-display');
        const fanCurrentSpeed = document.getElementById('fan-current-speed');
        const fanSpeedDesc = document.getElementById('fan-speed-desc');
        const fanStatusText = document.getElementById('fan-status-text');
        const fanVisual = document.getElementById('fan-visual');
        
        // LED control
        const ledSlider = document.getElementById('led-slider');
        const ledBrightnessDisplay = document.getElementById('led-brightness-display');
        const ledCurrentBrightness = document.getElementById('led-current-brightness');
        const ledBrightnessDesc = document.getElementById('led-brightness-desc');
        const ledStatusText = document.getElementById('led-status-text');
        const ledVisual = document.getElementById('led-visual');
        
        const responseMessage = document.getElementById('response-message');
        
        // Fan slider event - display precise values in real time
        fanSlider.addEventListener('input', function() {
            const speed = parseInt(this.value);
            fanSpeedDisplay.textContent = speed + '%';
            updateFanVisual(speed);
            updateFanDescription(speed);
        });
        
        fanSlider.addEventListener('change', function() {
            const speed = parseInt(this.value);
            setFanSpeed(speed);
        });
        
        // LED slider event - display precise values in real time
        ledSlider.addEventListener('input', function() {
            const brightness = parseInt(this.value);
            ledBrightnessDisplay.textContent = brightness + '%';
            updateLEDVisual(brightness);
            updateLEDDescription(brightness);
        });
        
        ledSlider.addEventListener('change', function() {
            const brightness = parseInt(this.value);
            setLEDBrightness(brightness);
        });
        
        // Fan control function - transmit precise values
        function setFanSpeed(speed) {
            fetch('/control?device=fan&value=' + speed)
                .then(response => response.text())
                .then(data => {
                    showMessage('Fan: ' + data, 'success');
                    fanSlider.value = speed;
                    fanSpeedDisplay.textContent = speed + '%';
                    fanCurrentSpeed.textContent = speed + '%';
                    updateFanVisual(speed);
                    updateFanDescription(speed);
                    updateFanStatus(speed);
                })
                .catch(error => {
                    showMessage('Fan control failed: ' + error, 'error');
                });
        }
        
        // LED control function - transmit precise values
        function setLEDBrightness(brightness) {
            fetch('/control?device=led&value=' + brightness)
                .then(response => response.text())
                .then(data => {
                    showMessage('LED: ' + data, 'success');
                    ledSlider.value = brightness;
                    ledBrightnessDisplay.textContent = brightness + '%';
                    ledCurrentBrightness.textContent = brightness + '%';
                    updateLEDVisual(brightness);
                    updateLEDDescription(brightness);
                    updateLEDStatus(brightness);
                })
                .catch(error => {
                    showMessage('LED control failed: ' + error, 'error');
                });
        }
        
        // LED effects function
        function ledFadeIn() {
            fetch('/control?device=led&effect=fade_in')
                .then(response => response.text())
                .then(data => {
                    showMessage('LED: ' + data, 'success');
                    setLEDBrightness(100);
                })
                .catch(error => {
                    showMessage('Effect execution failed: ' + error, 'error');
                });
        }
        
        function ledFadeOut() {
            fetch('/control?device=led&effect=fade_out')
                .then(response => response.text())
                .then(data => {
                    showMessage('LED: ' + data, 'success');
                    setLEDBrightness(0);
                })
                .catch(error => {
                    showMessage('Effect execution failed: ' + error, 'error');
                });
        }
        
        function ledBreath() {
            fetch('/control?device=led&effect=breath')
                .then(response => response.text())
                .then(data => {
                    showMessage('LED: ' + data, 'success');
                })
                .catch(error => {
                    showMessage('Breathing effect failed: ' + error, 'error');
                });
        }
        
        // Precise description update function
        function updateFanDescription(speed) {
            const descriptions = {
                0: 'Stopped',
                10: 'Very low speed',
                25: 'Low speed',
                50: 'Medium-low speed',
                75: 'Medium-high speed',
                90: 'High speed',
                100: 'Full speed'
            };
            
            let desc = 'Stopped';
            if (speed > 0 && speed <= 10) desc = 'Very low speed';
            else if (speed <= 25) desc = 'Low speed';
            else if (speed <= 50) desc = 'Medium-low speed';
            else if (speed <= 75) desc = 'Medium-high speed';
            else if (speed <= 90) desc = 'High speed';
            else if (speed > 90) desc = 'Full speed';
            
            fanSpeedDesc.textContent = desc;
        }
        
        function updateLEDDescription(brightness) {
            const descriptions = {
                0: 'Off',
                10: 'Dim glow',
                25: 'Dim light',
                50: 'Soft light',
                75: 'Bright light',
                90: 'Strong light',
                100: 'Maximum brightness'
            };
            
            let desc = 'Off';
            if (brightness > 0 && brightness <= 10) desc = 'Dim glow';
            else if (brightness <= 25) desc = 'Dim light';
            else if (brightness <= 50) desc = 'Soft light';
            else if (brightness <= 75) desc = 'Bright light';
            else if (brightness <= 90) desc = 'Strong light';
            else if (brightness > 90) desc = 'Maximum brightness';
            
            ledBrightnessDesc.textContent = desc;
        }
        
        // Visual updates
        function updateFanVisual(speed) {
            if (speed > 0) {
                fanVisual.classList.add('fan-spinning');
                // The faster the speed, the faster it rotates
                fanVisual.style.animationDuration = (2 - speed/50) + 's';
            } else {
                fanVisual.classList.remove('fan-spinning');
            }
        }
        
        function updateLEDVisual(brightness) {
            if (brightness > 0) {
                ledVisual.classList.add('led-on');
                ledVisual.style.opacity = brightness / 100;
                ledVisual.style.filter = `brightness(${100 + brightness}%) drop-shadow(0 0 ${brightness/3}px gold)`;
            } else {
                ledVisual.classList.remove('led-on');
                ledVisual.style.opacity = '0.3';
                ledVisual.style.filter = 'none';
            }
        }
        
        function updateFanStatus(speed) {
            if (speed > 0) {
                fanStatusText.textContent = 'Running';
                fanStatusText.style.color = '#28a745';
            } else {
                fanStatusText.textContent = 'Stopped';
                fanStatusText.style.color = '#dc3545';
            }
        }
        
        function updateLEDStatus(brightness) {
            if (brightness > 0) {
                ledStatusText.textContent = 'On';
                ledStatusText.style.color = '#28a745';
            } else {
                ledStatusText.textContent = 'Off';
                ledStatusText.style.color = '#dc3545';
            }
        }
        
        function showMessage(message, type) {
            responseMessage.textContent = message;
            responseMessage.className = 'response-message ' + type;
            responseMessage.style.display = 'block';
            
            setTimeout(() => {
                responseMessage.style.display = 'none';
            }, 3000);
        }
        
        // Get current status when the page loads
        window.onload = function() {
            fetch('/status')
                .then(response => response.json())
                .then(data => {
                    // Fan status
                    const fanSpeed = data.fan.speed;
                    fanSlider.value = fanSpeed;
                    fanSpeedDisplay.textContent = fanSpeed + '%';
                    fanCurrentSpeed.textContent = fanSpeed + '%';
                    updateFanVisual(fanSpeed);
                    updateFanDescription(fanSpeed);
                    updateFanStatus(fanSpeed);
                    
                    // LED status
                    const ledBrightness = data.led.brightness;
                    ledSlider.value = ledBrightness;
                    ledBrightnessDisplay.textContent = ledBrightness + '%';
                    ledCurrentBrightness.textContent = ledBrightness + '%';
                    updateLEDVisual(ledBrightness);
                    updateLEDDescription(ledBrightness);
                    updateLEDStatus(ledBrightness);
                })
                .catch(error => {
                    console.log('Failed to get status:', error);
                });
        };
    </script>
</body>
</html>
"""
    return html

def handle_control_request(device, value, effect=None):
    """Handle control requests - ensure precise value mapping"""
    try:
        if device == "fan":
            speed = int(value)
            actual_speed = fan.set_speed(speed)
            return f"Speed set to {actual_speed}% - {fan.get_speed_description(actual_speed)}"
        
        elif device == "led":
            if effect:
                if effect == "fade_in":
                    led.fade_in()
                    return "Fade-in effect complete - brightness 100%"
                elif effect == "fade_out":
                    led.fade_out()
                    return "Fade-out effect complete - brightness 0%"
                elif effect == "breath":
                    led.breath_effect()
                    return "Breathing effect complete"
            else:
                brightness = int(value)
                actual_brightness = led.set_brightness(brightness)
                return f"Brightness set to {actual_brightness}% - {led.get_brightness_description(actual_brightness)}"
        
        return "Unknown device"
    
    except ValueError:
        return "Invalid parameter value"
    except Exception as e:
        return f"Control error: {str(e)}"

def get_system_status():
    """Get system status"""
    return {
        "fan": fan.get_status(),
        "led": led.get_status()
    }

def main():
    """Main program"""
    print("Starting precise PWM control system...")
    print("Fan control: precise 0-100% mapping")
    print("LED control: precise 0-100% dimming")
    
    # Connect to WiFi
    ip = connect_wifi()
    
    # Display IP on LCD
    lcd.move_to(0, 0)
    lcd.putstr('IP:')
    lcd.move_to(0, 1)
    lcd.putstr(ip)
    
    if not ip:
        print("Unable to start; WiFi connection failed")
        return
    
    # Create server
    addr = socket.getaddrinfo('0.0.0.0', 80)[0][-1]
    server = socket.socket()
    server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    server.bind(addr)
    server.listen(5)
    
    print(f"Server started successfully. Access at: http://{ip}")
    print("Waiting for client connections...")
    
    request_count = 0
    
    while True:
        try:
            client, addr = server.accept()
            request_count += 1
            
            print(f"\nRequest #{request_count} from: {addr}")
            
            # Receive request
            request = client.recv(1024).decode('utf-8')
            if not request:
                client.close()
                continue
            
            # Parse request
            request_line = request.split('\n')[0]
            print(f"Request: {request_line}")
            
            # Handle different requests
            if "GET / " in request or "GET /index" in request:
                # Return control page
                html = create_html_page()
                client.send(html)
                print("Sending control page")
                
            elif "GET /control" in request:
                # Handle control command
                if "?device=fan&value=" in request:
                    value = request.split('?device=fan&value=')[1].split(' ')[0]
                    response = handle_control_request("fan", value)
                    client.send(f"HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n{response}")
                    print(f"Fan control: {response}")
                    
                elif "?device=led&value=" in request:
                    value = request.split('?device=led&value=')[1].split(' ')[0]
                    response = handle_control_request("led", value)
                    client.send(f"HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n{response}")
                    print(f"LED control: {response}")
                    
                elif "?device=led&effect=" in request:
                    effect = request.split('?device=led&effect=')[1].split(' ')[0]
                    response = handle_control_request("led", None, effect)
                    client.send(f"HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n{response}")
                    print(f"LED effect: {response}")
                    
                else:
                    client.send(b"HTTP/1.1 400 Bad Request\r\n\r\nInvalid request")
                    
            elif "GET /status" in request:
                # Return current status
                status = get_system_status()
                status_json = '{"fan": {"speed": %d, "running": %s, "speed_desc": "%s"}, "led": {"brightness": %d, "on": %s, "brightness_desc": "%s"}}' % (
                    status["fan"]["speed"], 
                    str(status["fan"]["running"]).lower(),
                    status["fan"]["speed_desc"],
                    status["led"]["brightness"],
                    str(status["led"]["on"]).lower(),
                    status["led"]["brightness_desc"]
                )
                client.send(f"HTTP/1.1 200 OK\r\nContent-Type: application/json\r\n\r\n{status_json}")
                print("Sending system status")
                
            else:
                # 404 Not Found
                client.send(b"HTTP/1.1 404 Not Found\r\n\r\nPage not found")
                
            client.close()
            
        except OSError as e:
            print(f"Socket error: {e}")
        except Exception as e:
            print(f"Error handling request: {e}")
            try:
                client.close()
            except:
                pass
        
        time.sleep(0.1)

# Precise control test function
def test_precision_control():
    """Test the precise control functionality"""
    print("Testing precise control...")
    
    # Test precise fan control
    print("Testing precise fan control:")
    test_speeds = [0, 10, 25, 50, 75, 90, 100, 90, 75, 50, 25, 10, 0]
    for speed in test_speeds:
        print(f"Setting fan speed: {speed}%")
        fan.set_speed(speed)
        time.sleep(1)
     
    # Test precise LED control
    print("Testing precise LED control:")
    test_brightness = [0, 10, 25, 50, 75, 90, 100, 90, 75, 50, 25, 10, 0]
    for brightness in test_brightness:
        print(f"Setting LED brightness: {brightness}%")
        led.set_brightness(brightness)
        time.sleep(0.5)
    
    # Return to the initial state
    fan.set_speed(0)
    led.set_brightness(0)
    
    print("Precise control test complete")

if __name__ == "__main__":
    # Test precise control first
    test_precision_control()
    time.sleep(2)
    
    # Run the main program
    try:
        main()
    except KeyboardInterrupt:
        print("\nProgram interrupted by user")
    except Exception as e:
        print(f"Program error: {e}")
    finally:
        # Clean up resources
        fan.deinit()
        led.deinit()
        print("Resource cleanup complete")
```

#### 21.6 Experiment Results

⚠️ <span style="color: rgb(255, 76, 65);">**Note: Your phone/tablet must be connected to the same WiFi as the smart home, or you can enable a hotspot on your phone/tablet and connect the smart home to it. The WiFi name and password in the example code must match those used by your phone/tablet and smart home.** </span>

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4Ghz band; otherwise, the ESP32 cannot connect. It does not support connecting to 5GHz WiFi.**.

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> Your phone or tablet must be connected to the same WiFi as the ESP32 board; otherwise, you will not be able to access the control page. Also, the ESP32 board consumes a lot of power when using WiFi, so an external DC power supply is required (the supply voltage must be sufficient; new batteries are recommended) to meet its power requirements. If the power supply is inadequate, the ESP32 board will keep resetting and the code will not run properly.**

Connect the wires according to the wiring diagram. Connect the ESP32 controller board to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to start running the example code.


![](media/AB1.png)

Once the example code starts running, you will see the fan and yellow LED pin information printed in the Shell window. The fan will then start, gradually speed up, and gradually slow down until it stops. The Shell window will also print information about the fan speed changes. The yellow LED will gradually brighten and then dim, while the Shell window prints information about the LED brightness changes. If the WiFi connection succeeds, the Shell window will also print the WiFi name and assigned IP address (<span style="color: rgb(255, 76, 65);">If no assigned IP address appears in the Shell window, press the reset button on the ESP32 controller board to restart it and reconnect to WiFi</span>). The LCD1602 will also display the corresponding IP address. IP addresses differ across networks (WiFi networks).

![](media/ASDCsx12.png)

![](media/CDFxz11.jpg)

Next, enter the ESP32 IP address printed in the Shell window (or shown on the LCD1602) in the browser on your phone/tablet. Open the ESP32 IP address in the browser to access the webpage. In this example, enter your own **ESP32 IP address** (**192.168.31.131 is used here as an example; replace 192.168.31.131 with your own ESP32 IP address**) in the browser to view the control webpage for the fan module and yellow LED module.

![](media/WEDazx1.png)

After opening the webpage on the WiFi network, you will see the fan, LED, and other devices displayed. The Shell window will also print messages such as “Sending control page” and “Sending system status”.

![](media/QQ32.png)

Next, you can use the WiFi webpage on a phone/tablet or other device to operate the yellow LED and fan.

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> An external power supply is required. Use an external DC power supply (with sufficient voltage; new batteries are recommended) to meet the power requirements of the ESP32 controller board and fan module. If the power supply is inadequate, the ESP32 controller board will keep resetting and the code will not run properly.**

![](media/ACVH111.jpg)

Click ![](media/1311.png)“Stop/Start backend process” to exit the program.