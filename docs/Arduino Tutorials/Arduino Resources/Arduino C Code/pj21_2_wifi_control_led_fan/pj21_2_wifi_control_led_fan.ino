/*  
 * Project: wifi_control_led_fan
 * Description: WiFi web control of LED and fan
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
  pinMode(led_Pin, OUTPUT);  // Set GPIO12 to output mode
  pinMode(motor_Pin1, OUTPUT);  // Set GPIO18 to output mode
  pinMode(motor_Pin2, OUTPUT);  // Set GPIO19 to output mode

  Serial.println("Connecting to ");
  Serial.println(ssid);  // Print the Wi-Fi name being connected to

  // Connect to the Wi-Fi network
  WiFi.begin(ssid, password);

  // Check whether Wi-Fi connection succeeded
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");  // Print a dot every second to indicate that connection is in progress
  }
  Serial.println("");
  delay(500);
  Serial.println("WiFi connected..!");  // Wi-Fi connected successfully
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

  // Set handler functions for different URL paths
  server.on("/", handle_OnConnect);            // Root path, initialize the page
  server.on("/LED_ON", handle_LED_ON);         // Turn on the yellow LED
  server.on("/LED_OFF", handle_LED_OFF);      // Turn off the yellow LED
  server.on("/Motor_ON", handle_Motor_ON);    // Turn on the fan
  server.on("/Motor_OFF", handle_Motor_OFF);  // Turn off the fan
  server.onNotFound(handle_NotFound);         // Handle paths that are not found

  server.begin();                         // Start the web server
  Serial.println("HTTP server started");  // Print the server startup message
}

void loop() {
  server.handleClient();  // Handle client requests
  if (LED_State) {
    digitalWrite(led_Pin, HIGH);  // If the yellow LED is on, output a HIGH level to light it
    delay(1);
    digitalWrite(led_Pin, LOW);  // Otherwise, output a LOW level to turn off the yellow LED
    delay(1);
  } else {
    digitalWrite(led_Pin, LOW);  // Otherwise, output a LOW level to turn off the yellow LED
  }
  if (Motor_State) {
    // If the fan is on, turn it on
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

// Handle a path that is not found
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