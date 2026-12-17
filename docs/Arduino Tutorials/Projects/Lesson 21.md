### Lesson 21 WiFi + Webpage Control

#### 21.1 Project Overview

The Internet of Things (IoT) connects hardware devices to a network. The most convenient way to connect is via WiFi. The ESP32 Plus mainboard has a built-in WiFi module, so connecting our smart home to a network is relatively simple.

We will connect the smart home to a local area network, such as your home WiFi or a hotspot enabled on your phone. Once connected, it will be assigned an address that can be used for communication. We will print the assigned address in the Serial Monitor.

This project covers ESP32 WiFi configuration, webpage setup, and code for implementing remote monitoring and control of the LED and fan through a WiFi webpage.

#### 21.2 Reference Information

Station mode: When the ESP32 is set to Station mode, it acts as a WiFi client. It can connect to a router and communicate with other devices on the router's network over WiFi. As shown below, the PC and router are already connected. For the ESP32 to communicate with the PC, the PC and router need to be connected.

![](media/station.jpeg)

#### 21.3 Components

|![](media/esp32.png)|![](media/motor.png)|![](media/yellow-led2.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|130 motor module *1|Yellow LED module *1|3P cable *1|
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

⚠️ **Important: The smart home has already been assembled. You do not need to disassemble and reassemble or rewire the yellow LED, I2C 1602 LCD module, and 130 motor module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt14.png)

#### 21.5 Experiment Code 1: Connecting the Smart Home to WiFi

⚠️ <span style="color: rgb(255, 76, 65);">**Reminder:**</span> After opening the code file, update the WiFi name and password for the network the ESP32 board will connect to. Replace `ChinaNet-2.4G-0DF0` and `ChinaNet@233` with your own Wi-Fi name and WiFi password, respectively. Update the WiFi name and password before uploading the code; otherwise, your ESP32 board will not be able to connect to the network.

```c
const char* ssid = "ChinaNet-2.4G-0DF0";  // Enter your own WiFi name
const char* password = "ChinaNet@233"; // Enter your own WiFi password
```

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> Make sure the WiFi name and password in the code match the network used by your computer, phone/tablet, ESP32 board, and router. They must all be on the same local area network (WiFi).**

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz frequency band; otherwise, the ESP32 cannot connect. 5 GHz WiFi networks are not supported.**.

```c
/*  
 * Project: wifi_test
 * Description: Connect the smart home to WiFi and print the IP address to the Serial Monitor
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <Arduino.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <WiFiClient.h>

// Network configuration
const char* ssid = "ChinaNet-2.4G-0DF0";  // Enter your own WiFi name
const char* password = "ChinaNet@233";  // Enter your own WiFi password
WiFiServer server(80);

// Global variables
String requestPath = "/";  // Store the HTTP request path

void setup() {
  Serial.begin(115200);
  
  // Connect to WiFi
  Serial.println("\nConnecting to WiFi...");
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  // Network information
  Serial.println("\nWiFi connected");
  printNetworkInfo();
  
  // Start the server and mDNS
  server.begin();
  if (!MDNS.begin("esp32")) {
    Serial.println("Error setting up MDNS responder!");
  }
  MDNS.addService("http", "tcp", 80);
  Serial.println("HTTP server started");
}

void loop() {
  WiFiClient client = server.available();
  
  if (!client) {
    return;
  }
  
  // Wait for client data
  while (client.connected() && !client.available()) {
    delay(1);
  }
  
  // Read the HTTP request
  String request = client.readStringUntil('\r');
  parseHttpRequest(request);
  
  // Handle the request
  String response;
  if (requestPath == "/") {
    response = buildHomepageResponse();
    Serial.println("Serving homepage");
  } else {
    response = buildNotFoundResponse();
    Serial.println("Unknown request: " + requestPath);
  }
  
  // Send the HTTP response
  client.println(response);
  client.stop();
  
  // Short delay between requests
  delay(100);
}

// Helper Functions
void printNetworkInfo() {
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void parseHttpRequest(String req) {
  int addr_start = req.indexOf(' ');
  int addr_end = req.indexOf(' ', addr_start + 1);
  
  if (addr_start == -1 || addr_end == -1) {
    Serial.print("Invalid request: ");
    Serial.println(req);
    requestPath = "/404";
    return;
  }
  
  requestPath = req.substring(addr_start + 1, addr_end);
  Serial.println("Requested path: " + requestPath);
}

String buildHomepageResponse() {
  IPAddress ip = WiFi.localIP();
  String ipStr = String(ip[0]) + '.' + ip[1] + '.' + ip[2] + '.' + ip[3];
  
  String html = "HTTP/1.1 200 OK\r\n";
  html += "Content-Type: text/html\r\n";
  html += "Connection: close\r\n";
  html += "\r\n";
  html += "<!DOCTYPE HTML>\n";
  html += "<html><head><title>ESP32 Web Server</title></head>\n";
  html += "<body><h1>Hello from ESP32</h1>\n";
  html += "<p>IP Address: " + ipStr + "</p>\n";
  html += "</body></html>\n";
  
  return html;
}

String buildNotFoundResponse() {
  String html = "HTTP/1.1 404 Not Found\r\n";
  html += "Content-Type: text/html\r\n";
  html += "Connection: close\r\n";
  html += "\r\n";
  html += "<!DOCTYPE HTML>\n";
  html += "<html><head><title>404 Not Found</title></head>\n";
  html += "<body><h1>404</h1><p>Page not found</p></body></html>\n";
  
  return html;
}
```

#### 21.6 Experiment Results 1

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click ![](media/cou0.png) to upload the example code to the ESP32 board. After the code uploads successfully, power on the board, open the Serial Monitor, and set the baud rate to 115200.

⚠️ <span style="color: rgb(255, 76, 65);">**Note: The phone/tablet must be connected to the same WiFi as the smart home, or the phone/tablet can enable a hotspot and the smart home can connect to that hotspot. In either case, the WiFi name and password in the example code must match those used by the phone/tablet and smart home.** </span>

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz frequency band; otherwise, the ESP32 cannot connect. 5 GHz WiFi networks are not supported.**.

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> The phone or tablet must be connected to the same WiFi as the ESP32 board; otherwise, you will not be able to access the control page. Also, the ESP32 board consumes a lot of power when using WiFi, so it needs an external DC power supply (with sufficient voltage; new batteries are recommended) to meet its power requirements. If the power supply is insufficient, the ESP32 board will keep resetting, and the code will not run properly.**

If the WiFi connection succeeds, the Serial Monitor will print the assigned IP address. (If no IP address appears, press the reset button on the ESP32 board to restart it and reconnect to WiFi.) The IP address varies between networks (WiFi).

![](media/wifi-value.png)

Enter the ESP32 IP address printed in the Serial Monitor window into the browser on your phone/tablet. Open the ESP32 IP address in the browser to access it. In this example, enter your own **ESP32 IP address** in the browser (**192.168.31.132 is used here as an example; replace the IP address 192.168.31.132 with your own ESP32 IP address**).

![](media/WEDazx0.png)

Then, the browser will display the contents of string S sent by `client.println(s);` in the code.

![](media/wifi1.png)

#### 21.7 Experiment Code 2: Controlling the Smart Home in a Browser

In the previous experiment, we learned how the browser communicates with the smart home: simply by accessing its address. Although there is only one address, you can add strings to the address and access different strings to control different smart home functions.

We have an LCD display, which can show the IP address for convenience.

⚠️ <span style="color: rgb(255, 76, 65);">**Reminder:**</span> After opening the code file, update the WiFi name and password for the network the ESP32 board will connect to. Replace `ChinaNet-2.4G-0DF0` and `ChinaNet@233` with your own Wi-Fi name and WiFi password, respectively. Update the WiFi name and password before uploading the code; otherwise, your ESP32 board will not be able to connect to the network.

```c
const char* ssid = "ChinaNet-2.4G-0DF0";  // Enter your own WiFi name
const char* password = "ChinaNet@233"; // Enter your own WiFi password
```

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> Make sure the WiFi name and password in the code match the network used by your computer, phone/tablet, ESP32 board, and router. They must all be on the same local area network (WiFi).**

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz frequency band; otherwise, the ESP32 cannot connect. 5 GHz WiFi networks are not supported.**.

```c
/*  
 * Project: wifi_control_led_fan
 * Description: Control the LED and fan using a WiFi webpage
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <WiFi.h>       // Include the WiFi library to control the ESP32 WiFi connection
#include <WebServer.h>  // Include the WebServer library to create an HTTP server
#include <LiquidCrystal_I2C.h> // Include the LiquidCrystal_I2C library

// Initialize the LCD module
LiquidCrystal_I2C lcd(0x27, 16, 2);

/*Replace with your network credentials (enter your own WiFi name and password)*/
const char* ssid = "ChinaNet-2.4G-0DF0";  // Enter your own WiFi name
const char* password = "ChinaNet@233"; // Enter your own WiFi password

WebServer server(80);  // Create a web server object listening on port 80

uint8_t led_Pin = 12;    // Buzzer connected to GPIO12
bool LED_State = false;  // Buzzer state, initially off

uint8_t motor_Pin1 = 19;    // Motor IN+ pin connected to GPIO19
uint8_t motor_Pin2 = 18;    // Motor IN- pin connected to GPIO18
bool Motor_State = false;  // Motor state, initially off

void setup() {
  Serial.begin(9600);           // Initialize serial communication at a baud rate of 9600
  delay(100);                   // Delay for 100 milliseconds
  pinMode(led_Pin, OUTPUT);  // Set GPIO12 as an output
  pinMode(motor_Pin1, OUTPUT);  // Set GPIO18 as an output
  pinMode(motor_Pin2, OUTPUT);  // Set GPIO19 as an output

  Serial.println("Connecting to ");
  Serial.println(ssid);  // Print the WiFi name being connected to

  // Connect to the WiFi network
  WiFi.begin(ssid, password);

  // Check whether the WiFi connection succeeded
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");  // Print a dot every second to indicate that the connection is in progress
  }
  Serial.println("");
  delay(500);
  Serial.println("WiFi connected..!");  // WiFi connected successfully
  Serial.print("Got IP: ");
  Serial.println(WiFi.localIP());  // Print the assigned IP address

  // Initialize the LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IP:");
  lcd.setCursor(0, 1);
  lcd.print(WiFi.localIP());

  // Set handlers for different URL paths
  server.on("/", handle_OnConnect);            // Root path, initialize the page
  server.on("/LED_ON", handle_LED_ON);         // Turn on the yellow LED
  server.on("/LED_OFF", handle_LED_OFF);      // Turn off the yellow LED
  server.on("/Motor_ON", handle_Motor_ON);    // Turn on the fan
  server.on("/Motor_OFF", handle_Motor_OFF);  // Turn off the fan
  server.onNotFound(handle_NotFound);         // Handle paths that are not found

  server.begin();                         // Start the web server
  Serial.println("HTTP server started");  // Print a server-started message
}

void loop() {
  server.handleClient();  // Handle client requests
  if (LED_State) {
    digitalWrite(led_Pin, HIGH);  // If the yellow LED is on, output HIGH to light it
    delay(1);
    digitalWrite(led_Pin, LOW);  // Otherwise, output LOW to turn off the yellow LED
    delay(1);
  } else {
    digitalWrite(led_Pin, LOW);  // Otherwise, output LOW to turn off the yellow LED
  }
  if (Motor_State) {
    // If the fan state is on, turn on the fan
    analogWrite(motor_Pin1, 70);  
    analogWrite(motor_Pin2, 0);
  } else {
    // Otherwise, turn off the fan
    analogWrite(motor_Pin1, 0);
    analogWrite(motor_Pin2, 0); 
  }
}

// Handle a request for the root path and display the initial page
void handle_OnConnect() {
  LED_State = false;  // Turn off the buzzer initially
  Motor_State = false;   // Turn off the fan initially
  Serial.println("GPIO12 Status: OFF | GPIO18 Status: OFF | GPIO19 Status: OFF");  // Print the LED and fan states
  server.send(200, "text/html", SendHTML(LED_State, Motor_State));  // Return the initial HTML page
}

// Handle a request to turn on the yellow LED
void handle_LED_ON() {
  LED_State = true;    // Set the LED state to on
  Serial.println("GPIO12 Status: ON");   // Print the LED state
  server.send(200, "text/html", SendHTML(LED_State, Motor_State));  // Return the updated HTML page
}

// Handle a request to turn off the yellow LED
void handle_LED_OFF() {
  LED_State = LOW;     // Set the buzzer state to off
  Serial.println("GPIO12 Status: OFF");  // Print the buzzer state
  server.send(200, "text/html", SendHTML(LED_State, Motor_State));  // Return the updated HTML page
}

// Handle a request to turn on the fan
void handle_Motor_ON() {
  Motor_State = true;   // Set the fan state to on
  Serial.println("GPIO18 Status: ON | GPIO19 Status: ON");  // Print the fan state
  server.send(200, "text/html", SendHTML(LED_State, Motor_State));  // Return the updated HTML page
}

// Handle a request to turn off the fan
void handle_Motor_OFF() {
  Motor_State = false;  // Set the fan state to off
  Serial.println("GPIO18 Status: OFF | GPIO19 Status: OFF"); // Print the fan state
  server.send(200, "text/html", SendHTML(LED_State, Motor_State));  // Return the updated HTML page
}

// Handle a request for a path that was not found
void handle_NotFound() {
  server.send(404, "text/plain", "Not found");  // Return a 404 error
}

// Generate the HTML page to display the buzzer and fan states and control buttons
String SendHTML(uint8_t BuzzerState, uint8_t MotorState) {
  String ptr = "<!DOCTYPE html> <html>\n";
  ptr += "<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0, user-scalable=no\">\n";
  ptr += "<title>Buzzer-Motor Control</title>\n";
  ptr += "<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}\n";
  ptr += "body{margin-top: 50px;} h1 {color: #444444;margin: 50px auto 30px;} h3 {color: #444444;margin-bottom: 50px;}\n";
  ptr += ".button {display: block;width: 80px;background-color: #3498db;border: none;color: white;padding: 13px 30px;text-decoration: none;font-size: 25px;margin: 0px auto 35px;cursor: pointer;border-radius: 4px;}\n";
  ptr += ".button-on {background-color: #3498db;}\n";
  ptr += ".button-on:active {background-color: #2980b9;}\n";
  ptr += ".button-off {background-color: #34495e;}\n";
  ptr += ".button-off:active {background-color: #2c3e50;}\n";
  ptr += "p {font-size: 14px;color: #888;margin-bottom: 10px;}\n";
  ptr += "</style>\n";
  ptr += "</head>\n";
  ptr += "<body>\n";
  ptr += "<h1>ESP32 Web Server</h1>\n";
  ptr += "<h3>Using Station(STA) Mode</h3>\n";

  // Generate an HTML button based on the yellow LED state
  if (BuzzerState) {
    ptr += "<p>LED State: ON</p><a class=\"button button-off\" href=\"/LED_OFF\">OFF</a>\n";
  } else {
    ptr += "<p>LED State: OFF</p><a class=\"button button-on\" href=\"/LED_ON\">ON</a>\n";
  }

  // Generate an HTML button based on the fan state
  if (MotorState) {
    ptr += "<p>Motor State: ON</p><a class=\"button button-off\" href=\"/Motor_OFF\">OFF</a>\n";
  } else {
    ptr += "<p>Motor State: OFF</p><a class=\"button button-on\" href=\"/Motor_ON\">ON</a>\n";
  }

  ptr += "</body>\n";
  ptr += "</html>\n";
  return ptr;  // Return the generated HTML page
}
```

#### 21.8 Experiment Results 2

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click ![](media/cou0.png) to upload the example code to the ESP32 board. After the code uploads successfully, power on the board, open the Serial Monitor, and set the baud rate to 115200.

⚠️ <span style="color: rgb(255, 76, 65);">**Note: The phone/tablet must be connected to the same WiFi as the smart home, or the phone/tablet can enable a hotspot and the smart home can connect to that hotspot. In either case, the WiFi name and password in the example code must match those used by the phone/tablet and smart home.** </span>

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz frequency band; otherwise, the ESP32 cannot connect. 5 GHz WiFi networks are not supported.**.

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> The phone or tablet must be connected to the same WiFi as the ESP32 board; otherwise, you will not be able to access the control page. Also, the ESP32 board consumes a lot of power when using WiFi, so it needs an external DC power supply (with sufficient voltage; new batteries are recommended) to meet its power requirements. If the power supply is insufficient, the ESP32 board will keep resetting, and the code will not run properly.**

When the smart home connects to WiFi successfully, the Serial Monitor window will display the assigned IP address. (If no IP address appears, press the reset button on the ESP32 board to restart it and reconnect to WiFi.) The IP address varies between networks (WiFi).

![](media/WSXA10.png)

The LCD1602 display will also show the corresponding IP address.

![](media/wifi-lcd.png)

Then, enter the ESP32 IP address printed in the Serial Monitor window (or shown on the LCD1602 display) into the browser on your phone/tablet to open the ESP32 IP address and access the webpage. In this example, enter your own **ESP32 IP address** in the browser (**192.168.31.131 is used here as an example; replace the IP address 192.168.31.131 with your own ESP32 IP address**). Open the ESP32 IP address in the browser to view the control webpage for the fan and yellow LED modules.

![](media/WEDazx1.png)

⚠️ **Note: When the computer, phone/tablet, and ESP32 board are connected to the same network (WiFi), you can open this webpage on the phone/tablet. Use your own ESP32 IP address here.**

Open the corresponding IP address in the browser on your phone/tablet to control the yellow LED, fan, and other functions through the WiFi webpage.

![](media/image-21.gif)