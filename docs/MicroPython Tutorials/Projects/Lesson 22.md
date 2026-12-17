### Lesson 22: Smart Home Control via WiFi + Webpage

#### 22.1 Project Introduction

Most people have a smartphone, and most IoT products are now controlled by phone. They are very convenient to use: open the app and tap once to start various devices.

This tutorial explains in detail how to use an ESP32 development board to build a smart home system controlled through a WiFi webpage. The system includes sensor modules such as an XHT11 temperature and humidity sensor, a PIR motion sensor, an MQ2 gas sensor, a raindrop sensor relay, a yellow LED module, a 130 motor (fan) module, door and window servos, and an SK6812 RGB light module.

The tutorial covers ESP32 WiFi configuration, webpage setup, and code development for remote monitoring and control. You will learn how to connect the ESP32 to a WiFi web server and read data such as temperature and humidity, rainfall, combustible gas leaks, and human presence by publishing and subscribing to messages. You will also learn to control the LED, fan, door servo, window servo, and SK6812 RGB light as needed. Whether you are new to IoT or an experienced developer, this tutorial will help you master the development of a WiFi-based remote monitoring and control system with the ESP32 and add smart home management features to your project.

#### 22.2 Components

|![](media/esp32.png)|![](media/xht11.png)|![](media/yellow-led2.png)|![](media/SK6812RGB.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|XHT11 sensor *1|Yellow LED module *1|SK6812 RGB light module *1|
|![](media/pir.png)|![](media/motor.png)|![](media/servo.png)|![](media/stem.png)|
|PIR motion sensor *1|130 motor module *1|180-degree servo *2|Raindrop sensor module *1|
|![](media/gas.png)|![](media/fan2.png)|![](media/lcd2.png)|![](media/usb.png)|
|MQ2 sensor *1|Fan blade *1|I2C LCD1602 module * 1|USB cable *1|
|![](media/4p.png)|![](media/3p.png)| | |
|4P cable *3|3P cable *5| | |

#### 22.3 Module Wiring Diagram 

⚠️ **Important: The smart home system is already assembled. You do not need to disassemble and reassemble or rewire all the sensors/modules. The wiring diagram is provided here again for your convenience when writing the code!**

|Sensor Module|Sensor Module Pins|Corresponding ESP32 Plus Mainboard Connections|
|-|-|-|
|PIR motion sensor module|G/V/S|G/V/io14|
|Yellow LED module|G/V/S|G/V/io12|
|Motor module|GND/VCC/IN+/IN-|G/V/io19/io18|
|Servo 1 for door control|Brown wire/Red wire/Orange wire|G/V/io13|
|Servo 2 for window control|Brown wire/Red wire/Orange wire|G/V/io5|
|MQ-2 gas sensor module|GND/VCC/D|G/V/io23|
|XHT11 module|G/V/S|G/V/io17|
|SK6812 RGB light module|G/V/S|G/V/io26|
|LCD1602 display module|GND/VCC/SDA/SCL|GND/V/SDA/SCL|
|Raindrop sensor module|G/V/S|G/V/io34|

#### 22.4 Program Flowchart

![](media/project22.png) 

#### 22.5 Experiment Code for Smart Home Control via WiFi Webpage 

Open the “Thonny” software, then click “This PC” → “D:” → “Python Materials” → “Python_Code”. Double-click “Project22.2_wifi_control_smart_home.py” with the left mouse button.

⚠️ <span style="color: rgb(255, 76, 65);">**Important:**</span> After opening the code file, change the WiFi name and password that the ESP32 development board will connect to. Replace `ChinaNet-2.4G-0DF0` and `ChinaNet@233` with your own Wi-Fi name and password, respectively. You must update the WiFi name and password before uploading the code; otherwise, your ESP32 development board will not be able to connect to the network.

```python
SSID = "ChinaNet-2.4G-0DF0"   # Replace with your Wi-Fi name
PASSWORD = "ChinaNet@233"   # Replace with your Wi-Fi password 
```

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> Make sure the WiFi name and password in the code match the network used by your computer, phone/tablet, ESP32 development board, and router. They must all be on the same local area network (WiFi).**

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz band; otherwise, the ESP32 cannot connect. The ESP32 does not support 5 GHz WiFi.**.

```python
# Author : www.keyes-robot.com

from machine import Pin, ADC, PWM, I2C
from time import sleep_ms, ticks_ms  
from i2c_lcd import I2cLcd   
import network
import socket 
import time
import json
from neopixel import NeoPixel
import dht

# WiFi configuration, used to connect to Wi-Fi
SSID = "ChinaNet-2.4G-0DF0"   # Replace with your Wi-Fi name
PASSWORD = "ChinaNet@233"   # Replace with your Wi-Fi password  

# Define sensor module pins
LED_PIN = 26
LED_COUNT = 4
WATER_PIN = 34
FAN_PIN1 = 19
FAN_PIN2 = 18
LED_Y_PIN = 12
GAS_PIN = 23
PYROELECTRIC_PIN = 14
DHT11_PIN = 17
SERVO_PIN1 = 5
SERVO_PIN2 = 13 

# Initialize devices
led_y = Pin(LED_Y_PIN, Pin.OUT)
fan_pin1 = Pin(FAN_PIN1, Pin.OUT)
fan_pin2 = Pin(FAN_PIN2, Pin.OUT)
water_sensor = ADC(Pin(WATER_PIN))
water_sensor.atten(ADC.ATTN_11DB)
gas_sensor = Pin(GAS_PIN, Pin.IN)
pir_sensor = Pin(PYROELECTRIC_PIN, Pin.IN)
dht_sensor = dht.DHT11(Pin(DHT11_PIN))

# Servo control class (debug version)
class DebugServo:
    def __init__(self, pin, name="Servo", open_duty=115, close_duty=25):
        self.name = name
        self.pin = pin
        self.servo = PWM(Pin(pin))
        self.servo.freq(50)  # Must be 50 Hz
        self.open_duty = open_duty
        self.close_duty = close_duty
        self.current_duty = close_duty
        self.is_open = False
        
        # Test PWM output
        print(f"=== {self.name} Initialization ===")
        print(f"Pin: {pin}, Open: {open_duty}, Close: {close_duty}")
        
        # Initialize to the closed position
        self.servo.duty(close_duty)
        print(f"{self.name} initialized to CLOSE position (duty: {close_duty})")
        sleep_ms(1000)
    
    def open(self):
        """Open the servo"""
        print(f"🎯 {self.name} OPENING to duty: {self.open_duty}")
        try:
            self.servo.duty(self.open_duty)
            self.current_duty = self.open_duty
            self.is_open = True
            sleep_ms(800)  # Allow enough time for the servo to move
            print(f"✅ {self.name} OPENED successfully")
            return True
        except Exception as e:
            print(f"❌ {self.name} OPEN failed: {e}")
            return False
    
    def close(self):
        """Close the servo"""
        print(f"🎯 {self.name} CLOSING to duty: {self.close_duty}")
        try:
            self.servo.duty(self.close_duty)
            self.current_duty = self.close_duty
            self.is_open = False
            sleep_ms(800)  # Allow enough time for the servo to move
            print(f"✅ {self.name} CLOSED successfully")
            return True
        except Exception as e:
            print(f"❌ {self.name} CLOSE failed: {e}")
            return False
    
    def get_status(self):
        """Get status"""
        return f"{self.name}: {'OPEN' if self.is_open else 'CLOSED'} (duty: {self.current_duty})"

# Initialize servos - try different duty cycle values
print("=== INITIALIZING SERVOS ===")
servo1 = DebugServo(SERVO_PIN1, "Window Servo", open_duty=80, close_duty=25)
servo2 = DebugServo(SERVO_PIN2, "Door Servo", open_duty=115, close_duty=25)

# Test servos
print("=== TESTING SERVOS ===")
servo1.close()
servo2.close()
sleep_ms(1000)

# Initialize NeoPixel
strip = NeoPixel(Pin(LED_PIN), LED_COUNT)

# Initialize LCD
DEFAULT_I2C_ADDR = 0x27
i2c = I2C(scl=Pin(22), sda=Pin(21), freq=400000) 
lcd = I2cLcd(i2c, DEFAULT_I2C_ADDR, 2, 16)

# Sensor data variables
rainwater = 0
gas = 0
pir = 0
temperature = 0
humidity = 0

# Connect to WiFi and get the IP address
def connect_wifi():
    wlan = network.WLAN(network.STA_IF)
    wlan.active(True)
    wlan.connect(SSID, PASSWORD)
    
    print("Connecting to WiFi...", end="")
    while not wlan.isconnected():
        print(".", end="")
        time.sleep(1)
    
    print("\nConnected to WiFi")
    print("WiFi NAME:", SSID)
    print("IP:", wlan.ifconfig()[0])
    return wlan.ifconfig()[0]

# Read sensor data
def get_sensors_data():
    global rainwater, gas, pir, temperature, humidity
    
    try:
        dht_sensor.measure()
        temperature = dht_sensor.temperature()
        humidity = dht_sensor.humidity()
    except:
        temperature = 0
        humidity = 0
    
    rainwater = water_sensor.read()
    gas = gas_sensor.value()
    pir = pir_sensor.value()
    
# SK6812 RGB light-related functions
def color_wipe(color, wait):
    for i in range(LED_COUNT):
        strip[i] = color
        strip.write()
        time.sleep_ms(wait)

def rainbow(wait):
    for j in range(256):
        for i in range(LED_COUNT):
            strip[i] = wheel((i + j) & 255)
        strip.write()
        time.sleep_ms(wait)
        
def wheel(pos):
    if pos < 85:
        return (pos * 3, 255 - pos * 3, 0)
    elif pos < 170:
        pos -= 85
        return (255 - pos * 3, 0, pos * 3)
    else:
        pos -= 170 
        return (0, pos * 3, 255 - pos * 3)
    
def theater_chase_rainbow(wait):
    first_pixel_hue = 0
    for a in range(30):
        for b in range(3):
            strip.fill((0, 0, 0))
            for c in range(b, len(strip), 3):
                hue = first_pixel_hue + c * 65536 // len(strip)
                rgb = hsv_to_rgb(hue / 65536.0, 1.0, 1.0)
                strip[c] = (int(rgb[0]), int(rgb[1]), int(rgb[2]))
            strip.write()
            time.sleep_ms(wait)
            first_pixel_hue += 65536 // 90

def hsv_to_rgb(h, s, v):
    if s == 0.0:
        return (v * 255, v * 255, v * 255)
    i = int(h * 6.0)
    f = (h * 6.0) - i
    p = v * (1.0 - s)
    q = v * (1.0 - s * f)
    t = v * (1.0 - s * (1.0 - f))
    i = i % 6
    if i == 0:
        return (v * 255, t * 255, p * 255)
    if i == 1:
        return (q * 255, v * 255, p * 255)
    if i == 2:
        return (p * 255, v * 255, t * 255)
    if i == 3:
        return (p * 255, q * 255, v * 255)
    if i == 4:
        return (t * 255, p * 255, v * 255)
    if i == 5:
        return (v * 255, p * 255, q * 255)

# Send the HTML page and sensor data, and handle control requests
def handle_request(client, request):
    get_sensors_data()
    
    if "GET / " in request:
        # Send the HTML page
        html = create_html_page()
        client.send(html)
    
    elif "GET /data" in request:
        # Send sensor data
        data = f"{rainwater},{gas},{pir},{temperature},{humidity}"
        client.send(f"HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n{data}")
    
    elif "GET /control" in request:       
        response = "OK"
        
        # Handle control requests - add detailed debugging
        if "?cmd=e" in request:
            print("\n" + "="*50)
            print("🚪 DOOR OPEN COMMAND RECEIVED")
            servo2.open()  # Open the door 
            print(f"Door status: {servo2.get_status()}")
            
        elif "?cmd=E" in request:
            print("\n" + "="*50)
            print("🚪 DOOR CLOSE COMMAND RECEIVED")
            servo2.close()  # Close the door 
            print(f"Door status: {servo2.get_status()}")
            
        elif "?cmd=a" in request:
            led_y.on()   # Turn on the yellow LED 
            print("Yellow LED ON")
            
        elif "?cmd=A" in request:
            led_y.off()  # Turn off the yellow LED
            print("Yellow LED OFF")
            
        elif "?cmd=b" in request:
            print("\n" + "="*50)
            print("🪟 WINDOW OPEN COMMAND RECEIVED")
            servo1.open()  # Open the window
            print(f"Window status: {servo1.get_status()}")
            
        elif "?cmd=B" in request:
            print("\n" + "="*50)
            print("🪟 WINDOW CLOSE COMMAND RECEIVED")
            servo1.close()  # Close the window
            print(f"Window status: {servo1.get_status()}")
            
        elif "?cmd=f" in request:
            fan_pin2.off() 
            fan_pin1.on()  # Turn on the fan
            print("Fan ON")
            
        elif "?cmd=F" in request:
            fan_pin2.off()
            fan_pin1.off()  # Turn off the fan
            print("Fan OFF")
        
        # RGB LED control
        elif "?cmd=g" in request:
            color_wipe((255, 0, 0), 50)  # Set RGB to red
            print("Red on")
        elif "?cmd=G" in request:
            color_wipe((0, 0, 0), 50)   # Turn off RGB
            print("RGB off")
        elif "?cmd=h" in request:
            color_wipe((200, 100, 0), 50)  # Set RGB to orange
            print("Orange on")
        elif "?cmd=H" in request:
            color_wipe((0, 0, 0), 50)
            print("RGB off")
        elif "?cmd=i" in request:
            color_wipe((200, 200, 0), 50)  # Set RGB to yellow
            print("Yellow on")
        elif "?cmd=I" in request:
            color_wipe((0, 0, 0), 50)
            print("RGB off")
        elif "?cmd=j" in request:
            color_wipe((0, 255, 0), 50)  # Set RGB to green
            print("Green on")
        elif "?cmd=J" in request:
            color_wipe((0, 0, 0), 50)
            print("RGB off")
        elif "?cmd=k" in request:
            color_wipe((0, 100, 255), 50)  # Set RGB to cyan
            print("Green-blue on")
        elif "?cmd=K" in request:
            color_wipe((0, 0, 0), 50)
            print("RGB off")
        elif "?cmd=l" in request:
            color_wipe((0, 0, 255), 50)  # Set RGB to blue
            print("Blue on")
        elif "?cmd=L" in request:
            color_wipe((0, 0, 0), 50)
            print("RGB off")
        elif "?cmd=m" in request:
            color_wipe((100, 0, 255), 50)  # Set RGB to purple
            print("Purple on")
        elif "?cmd=M" in request:
            color_wipe((0, 0, 0), 50)
            print("RGB off")
        elif "?cmd=n" in request:
            color_wipe((255, 255, 255), 50)  # Set RGB to white
            print("White on")
        elif "?cmd=N" in request:
            color_wipe((0, 0, 0), 50)
            print("RGB off")
        elif "?cmd=o" in request:
            rainbow(10)   # Set RGB to rainbow colors
            print("Rainbow on")
        elif "?cmd=O" in request:
            color_wipe((0, 0, 0), 50)
            print("RGB off")
        elif "?cmd=p" in request:
            theater_chase_rainbow(50)  # Create a moving light effect with RGB
            print("Chase on")
        elif "?cmd=P" in request:
            color_wipe((0, 0, 0), 50)
            print("RGB off")
        
        client.send("HTTP/1.1 200 OK\r\n\r\nOK")

# Webpage
def create_html_page():
    html = """HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n
    <!DOCTYPE html>
    <html>
    <head>
        <title>ESP32 Smart Home</title>
        <meta charset="UTF-8">
        <meta name="viewport" content="width=device-width, initial-scale=1.0">
        <style>
            body { font-family: Arial; margin: 20px; background: #f0f0f0; }
            .container { max-width: 800px; margin: 0 auto; background: white; padding: 20px; border-radius: 10px; }
            .sensor-data { background: #e8f4fd; padding: 15px; border-radius: 5px; margin: 10px 0; }
            .control-panel { display: grid; grid-template-columns: repeat(auto-fit, minmax(150px, 1fr)); gap: 10px; margin: 20px 0; }
            .btn { padding: 10px; border: none; border-radius: 5px; cursor: pointer; font-size: 14px; }
            .btn-on { background: #4CAF50; color: white; }
            .btn-off { background: #f44336; color: white; }
            .btn-special { background: #2196F3; color: white; }
            .data-value { font-weight: bold; color: #2196F3; }
        </style>
        <script>
            function updateData() {
                fetch('/data')
                    .then(response => response.text())
                    .then(data => {
                        const values = data.split(',');
                        document.getElementById('rainwater').textContent = values[0];
                        document.getElementById('gas').textContent = values[1];
                        document.getElementById('pir').textContent = values[2];
                        document.getElementById('temp').textContent = values[3];
                        document.getElementById('humi').textContent = values[4];
                    });
            }
            
            function sendCommand(cmd) {
                console.log('Sending command:', cmd);
                fetch('/control?cmd=' + cmd)
                    .then(response => {
                        console.log('Command', cmd, 'sent successfully');
                    })
                    .catch(err => {
                        console.error('Command error:', err);
                    }); 
            }
            
            setInterval(updateData, 2000);
            window.onload = updateData;
        </script>
    </head>
    <body>
        <div class="container">
            <h1>ESP32 Smart Home Control - DEBUG MODE</h1>
            
            <div class="sensor-data"> 
                <h2>Sensor Data</h2>
                <p>Temperature: <span id="temp" class="data-value">0</span> °C</p>
                <p>Humidity: <span id="humi" class="data-value">0</span> %</p>
                <p>Rainfall: <span id="rainwater" class="data-value">0</span></p>
                <p>Human Motion Detection: <span id="pir" class="data-value">0</span></p>
                <p>Combustible Gas Detection: <span id="gas" class="data-value">0</span></p>
            </div>
            
            <div class="control-panel">
                <h3>Servo Control</h3>
                <button class="btn btn-on" onclick="sendCommand('e')">Open Door</button>
                <button class="btn btn-off" onclick="sendCommand('E')">Close Door</button>
                <button class="btn btn-on" onclick="sendCommand('b')">Open Window</button>
                <button class="btn btn-off" onclick="sendCommand('B')">Close Window</button>
                
                <h3>Other Controls</h3>
                <button class="btn btn-on" onclick="sendCommand('a')">Turn On Yellow Light</button>
                <button class="btn btn-off" onclick="sendCommand('A')">Turn Off Yellow Light</button>
                <button class="btn btn-on" onclick="sendCommand('f')">Turn On Fan</button>
                <button class="btn btn-off" onclick="sendCommand('F')">Turn Off Fan</button>
            </div>
            
            <div class="control-panel">
                <h4>RGB Light Colors</h4>
                <button class="btn" style="background:red;color:white" onclick="sendCommand('g')">Red</button>
                <button class="btn" style="background:orange;color:white" onclick="sendCommand('h')">Orange</button>
                <button class="btn" style="background:yellow;color:black" onclick="sendCommand('i')">Yellow</button>
                <button class="btn" style="background:green;color:white" onclick="sendCommand('j')">Green</button>
                <button class="btn" style="background:cyan;color:white" onclick="sendCommand('k')">Cyan</button>
                <button class="btn" style="background:blue;color:white" onclick="sendCommand('l')">Blue</button>
                <button class="btn" style="background:purple;color:white" onclick="sendCommand('m')">Purple</button>
                <button class="btn" style="background:white;color:black" onclick="sendCommand('n')">White</button>
                <button class="btn btn-special" onclick="sendCommand('o')">Rainbow</button>
                <button class="btn btn-special" onclick="sendCommand('p')">Chase</button>
                <button class="btn btn-off" onclick="sendCommand('G')">Turn Off RGB</button>
            </div>
        </div>
    </body>
    </html>
    """
    return html

def main():
    ip = connect_wifi()
    
    # Display IP on LCD
    lcd.move_to(0, 0)
    lcd.putstr('IP:')
    lcd.move_to(0, 1)
    lcd.putstr(ip) 
    
    # Create socket server
    addr = socket.getaddrinfo('0.0.0.0', 80)[0][-1]
    server = socket.socket()
    server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    server.bind(addr)
    server.listen(5)
    
    print("Server listening on", ip)
    print("Ready for commands...")
    
    while True:
        try:
            client, addr = server.accept()
            print(f"\n📱 Client connected from {addr}")
            
            request = client.recv(1024).decode()
            print(f"📨 Request: {request.split()[0]} {request.split()[1]}")
            
            handle_request(client, request)
            
            client.close()
            
        except Exception as e:
            print(f"❌ Server error: {e}")
            try:
                client.close()
            except:
                pass
            time.sleep(1)

if __name__ == "__main__":
    main()
```
#### 22.6 Experiment Results

⚠️ <span style="color: rgb(255, 76, 65);">**Note: Your phone/tablet must be connected to the same WiFi as the smart home system, or enable a hotspot on the phone/tablet and connect the smart home system to it. The WiFi name and password in the example code must match those used by the phone/tablet and smart home system.** </span>

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz band; otherwise, the ESP32 cannot connect. The ESP32 does not support 5 GHz WiFi.**.

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> Your phone or tablet must be connected to the same WiFi as the ESP32 development board; otherwise, you cannot access the control page. The ESP32 development board draws a lot of power when using WiFi, so you must connect an external DC power supply (with sufficient voltage; new batteries are recommended) to meet its power requirements. If the power supply cannot meet the requirements, the ESP32 board will keep resetting and the code will not run correctly.**

Connect the wires according to the wiring diagram. Connect the ESP32 mainboard to the computer for power using a Micro USB data cable, and connect the external power supply. Then click the button ![](media/1305.png) to start running the example code.


![](media/AB1.png)

After the example code starts running, you will see the following information printed in the Shell window. If the WiFi connection succeeds, the Shell window will also display the WiFi name and assigned IP address (if no IP address appears in the Shell window, press the reset button on the ESP32 mainboard to restart and reconnect to WiFi). The LCD1602 will also display the IP address. The IP address varies between networks (WiFi networks).

![](media/QASF12.png)

![](media/CDFxz11.jpg)

Next, enter the ESP32 IP address shown in the serial monitor or on the LCD display into the browser on your phone/tablet. Open the ESP32 IP address in the browser to access the webpage. In this example, enter your own **ESP32 IP address** in the browser (**192.168.31.131 is shown here as an example; replace 192.168.31.131 with your own ESP32 IP address**). The webpage displays data detected by the sensors (XHT11 temperature and humidity sensor, PIR motion sensor, MQ2 gas sensor, and raindrop sensor relay) and provides controls for the door and window servos and the yellow LED module.

![](media/WEDazx1.png)

After opening the webpage on the corresponding WiFi network, you will see sections for “Sensor Data,” “Servo Control,” “Other Controls,” “RGB Light Colors,” and other devices.

![](media/OLKJD12.jpg)

At the same time, the Shell window will print the following information.

![](media/QQES123.png)

Next, you can use the WiFi webpage on a phone, tablet, or other device to operate the devices on the “ESP32 Smart Home Control” webpage.

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> If no external DC power supply is connected (or its voltage is insufficient), the following may occur: the USB serial connection is lost and the program exits. Replace the batteries with new ones, connect the external power supply, and click the button ![](media/1305.png) again to restart the example code.**

![](media/QQPOL11.png)

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> An external power supply is required. Connect an external DC power supply (with sufficient voltage; new batteries are recommended) to meet the power requirements of the ESP32 mainboard, two servos, and fan module. If the power supply cannot meet their requirements, the ESP32 board will keep resetting and the code will not run correctly. The WiFi connection on the phone/tablet will also be disconnected.**

![](media/CVBGww12.jpg)

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> If you click the button ![](media/1305.png) and the Shell window displays errors such as a failed WiFi connection (as shown below), press the reset button on the ESP32 mainboard to restart and reconnect to WiFi. Make sure the WiFi name and password in the example code match those used by the phone/tablet and smart home system, then click the button ![](media/1305.png) again to run the example code.**

![](media/img35.png)

![](media/WAXSD11.png)

Click ![](media/1311.png) “Stop/Start Backend Process” to exit the program.
