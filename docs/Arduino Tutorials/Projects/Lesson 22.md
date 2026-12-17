### Lesson 22: Controlling a Smart Home with a Mobile App

#### 22.1 Project Introduction

Most people have a mobile phone, and most IoT products are controlled using one. This makes them convenient to use: open the mobile app and tap once to start various devices.

An IoT smart home connects the smart-home system to the home Wi-Fi network. The phone used to control it must also connect to the same Wi-Fi network. Alternatively, the phone can create a hotspot and the smart home can connect to it. After the connection succeeds, the LCD1602 displays the IP address. Enter that IP address in the mobile app to communicate with the system and control the smart-home functions.

#### 22.2 Downloading and Installing the APP

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> If you have already downloaded and installed the APP, you can skip this step.**

**Step 1:** Enter the official website URL, www.keyes-robot.com, in the search box of your phone/tablet browser.

![](media/wyx1.png)

**Step 2:** Find “**Resource Center**” and click it.

![](media/wyx2.png)

**Step 3:** Find the “**APP Download**” option on the page and click it.

![](media/wyx3.png)

**Step 4:** On the “**APP Download**” page, find “**keyes IoT home**”.

![](media/wyx4.png)

**Step 5:** Select the appropriate APP for your phone/tablet operating system and download and install it. The options are as follows:

![](media/wyx7.png)

**Android**

a\. Click the "**Click to Download**" button to download the corresponding "**keyes IoT home.apk**" file.

![](media/wyx5.png)

b\. Follow the installation instructions to install it.

![](media/waxy11.jpg)

![](media/wxyx11.jpg)

c\. After downloading and installing, click ![](media/IoT-home.jpeg) to open the app. The following screen appears.

![](media/IOT-home1.png)

Select WIFI.

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)


**Apple**

a\. Click the "**Go to APP Store**" button to open the APP Store ![](media/APP-Store.png)


![](media/wyx6.png)


b\. Search for **keyes IoT home** in the APP Store, select **keyes IoT home**, then click ![](media/xiazai.png) Get to download and install the APP.

![](media/WASQ11.png)

c\. After downloading and installing, click ![](media/IoT-home.jpeg) to open the app. The following screen appears.

![](media/IOT-home1.png)

Select WIFI

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)

#### 22.3 APP Instructions

The following table lists the control character and function corresponding to each button in the mobile APP:

|Button:![](media/WIFI-mode.png)|Function: Select WIFI mode| |
|-|-|-|
|Button:![](media/connect.png)|Function: Connect| |
|Button:![](media/led1.png)|Control character: Tap once to send “a”; tap again to send “A”.|Function: Tap once to turn on the LED; tap again to turn it off.|
|Button:![](media/window.png)|Control character: Tap once to send “b”; tap again to send “B”.|Function: Tap once to open the window; tap again to close it.|
|Button:![](media/music.png)|Control character: Tap once to send “c”.|Function: Tap once to play a song.|
|Button:![](media/whistle.png)|Control character: Tap once to send “d”.|Function: Tap once to make the buzzer beep once.|
|Button:![](media/door.png)|Control character: Tap once to send “e”; tap again to send “E”.|Function: Tap once to open the door; tap again to close it.|
|Button:![](media/fan.png)|Control character: Tap once to send “f”; tap again to send “F”.|Function: Tap once to turn on the fan; tap again to turn it off.|
|Button:![](media/raindrop.png)| |Function: The display area shows the raindrop reading.|
|Button:![](media/humful-gas.png)| |Function: The display area shows the hazardous gas status, safe or dangerous.|
|Button:![](media/anybody.png)| |Function: The display area shows the human detection status, someone or no one.|
|Button:![](media/temper.png)| |Function: The display area shows the temperature value |
|Button:![](media/humidy.png)| |Function: The display area shows the humidity value |
|Button:![](media/sfx1.png)|Control character: Tap once to send “o”; tap again to send “O”.|Function: Tap once to turn on RGB light mode 1 (ambient lighting); tap again to turn off the RGB light.|
|Button:![](media/sfx2.png)|Control character: Tap once to send “p”; tap again to send “P”.|Function: Tap once to turn on RGB light mode 2 (chasing lights); tap again to turn off the RGB light.|
|Button:![](media/rgb.png)|Control character: Tap once to send “g”; tap again to send “G”, and so on.|Function: Tap once to turn on the red RGB light; tap again to turn off the RGB light, and so on.|

#### 22.4 Components for the Experiment

|![](media/esp32.png)|![](media/xht11.png)|![](media/yellow-led2.png)|![](media/SK6812RGB.png)|
|-|-|-|-|
|ESP32 Plus board *1|XHT11 sensor *1|Yellow LED module *1|SK6812 RGB LED module *1|
|![](media/buzzer.png)|![](media/motor.png)|![](media/servo.png)|![](media/stem.png)|
|Passive buzzer module *1|130 motor module *1|180-degree servo *2|Raindrop sensor module *1|
|![](media/pir.png)|![](media/gas.png)|![](media/fan2.png)|![](media/lcd2.png)|
|PIR sensor *1|MQ2 sensor *1|Fan blade *1|I2C LCD1602 module * 1|
|![](media/usb.png)|![](media/4p.png)|![](media/3p.png)| |
|USB cable *1|4P cable *3|3P cable *6| |

#### 22.5 Module Wiring Diagram 

⚠️ **Important: The smart home is already assembled. You do not need to remove and reassemble or reconnect all the sensors/modules. The wiring diagram is provided again here to make it easier for you to write the code!**

|Sensor module|Sensor module pins|Corresponding ESP32 Plus board connections|
|-|-|-|
|PIR sensor module|G/V/S|G/V/io14|
|Passive buzzer module|G/V/S|G/V/io25|
|Yellow LED module|G/V/S|G/V/io12|
|Motor module|GND/VCC/IN+/IN-|G/V/io19/io18|
|Servo 1 for door control|Brown wire/Red wire/Orange wire|G/V/io13|
|Servo 2 for window control|Brown wire/Red wire/Orange wire|G/V/io5|
|MQ-2 gas sensor module|GND/VCC/D|G/V/io23|
|XHT11 module|G/V/S|G/V/io17|
|SK6812 RGB LED module|G/V/S|G/V/io26|
|LCD1602 display module|GND/VCC/SDA/SCL|GND/V/SDA/SCL|
|Raindrop sensor module|G/V/S|G/V/io34|

#### 22.6 APP Control of LED and Fan: Experiment Code 1

Use the APP to control the smart home's LED and fan.

⚠️ <span style="color: rgb(255, 76, 65);">**Important:**</span> After opening the code file, change the WiFi name and password that the ESP32 board will connect to. Replace `ChinaNet-2.4G-0DF0` and `ChinaNet@233` with your own Wi-Fi name and password, respectively. Update the WiFi name and password before uploading the code; otherwise, your ESP32 board will not be able to connect to the network.

```c
const char* ssid = "ChinaNet-2.4G-0DF0";  //Enter your own WiFi name
const char* pwd = "ChinaNet@233"; //Enter your own WiFi password
```

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> Make sure the WiFi name and password in the code match the network used by your computer, phone/tablet, ESP32 board, and router. All devices must be on the same local network (WiFi).**

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz band; otherwise, the ESP32 cannot connect. The 5 GHz band is not supported.**.

```c
/*  
 * Project: app_test
 * Description: Test APP; control LED and fan with the APP
 * IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <Arduino.h>
#ifdef ESP32
#include <WiFi.h>
#elif defined(ESP8266)
#include <ESP8266WiFi.h>
#endif

#include <LiquidCrystal_I2C.h>

#define fanPin1 19 //IN+ pin
#define fanPin2 18 //IN- pin
#define led_y 12  //Define the yellow LED pin as 12

const char* ssid = "ChinaNet-2.4G-0DF0";  // Enter your own WiFi name
const char* pwd = "ChinaNet@233";  // Enter your own WiFi password

#include <Wire.h>
//Initialize the LCD address, columns, and rows
LiquidCrystal_I2C lcd(0x27, 16, 2);

WiFiServer server(80);  //Initialize the WiFi server

//Define variables for the detected values
String request;

unsigned long prevTask = 0;

void setup() {
  Serial.begin(9600);
  //Connect to WiFi
  WiFi.begin(ssid, pwd);
  //Check whether the connection succeeded
  Serial.println("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  delay(1000);
  //The Serial Monitor will display the wireless network name and IP address
  Serial.println("Connected to WiFi");
  Serial.print("WiFi NAME:");
  Serial.println(ssid);
  Serial.print("IP:");
  Serial.println(WiFi.localIP());

  //Initialize the LCD
  lcd.init();
  //Turn on the LCD backlight
  lcd.backlight();
  //lcd.noBacklight();
  lcd.clear();
  //Set the cursor position
  lcd.setCursor(0, 0);
  //Print to the LCD
  lcd.print("IP:");
  //Set the cursor position
  lcd.setCursor(0, 1);
  //Print to the LCD
  lcd.print(WiFi.localIP());

  //Set the pin modes
  pinMode(led_y, OUTPUT);
  pinMode(fanPin1, OUTPUT);
  pinMode(fanPin2, OUTPUT);
  //Start the server
  server.begin();
}

void loop() {
  //Check whether the client is connected to the web server
  //When a client connects to the server, the “server.available()” function returns a WiFiClient object for communicating with the client.
  WiFiClient client = server.available();
  if (client) {
    Serial.println("New client connected");
    while (client.connected()) {
      //Check whether the server has sent data
      if (client.available()) {
        request = client.readStringUntil('s');
        Serial.print("Received message: ");
        Serial.println(request);
      }

      //LED
      if (request == "a") {
        digitalWrite(led_y, HIGH);
      } else if (request == "A") {
        digitalWrite(led_y, LOW);
      }

      //fan
      if (request == "f") {
        digitalWrite(fanPin1, LOW); //pwm = 0
        analogWrite(fanPin2, 100); //Set the PWM output value for the left motor, bound to LEDC channel 5, to 100.
      } else if (request == "F") {
        digitalWrite(fanPin1, LOW); //pwm = 0
        analogWrite(fanPin2, 0); //Set the PWM output value for the left motor, bound to LEDC channel 5, to 0.
      }

      request = "";
    }
    Serial.println("Client disconnected");
  }
}
```

#### 22.7 Procedure and Experimental Results 1

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board (ESP32 Dev Module) and appropriate serial port (COMxx), then click ![](media/cou0.png) to upload the example code to the ESP32 controller board. After the code uploads successfully and the board is powered on, click ![](media/Serial-Port-Monitor.png) to open the Serial Monitor and set the baud rate to 9600.

⚠️ <span style="color: rgb(255, 76, 65);">**Note: The phone/tablet and smart home must connect to the same WiFi network. Alternatively, enable a hotspot on the phone/tablet and connect the smart home to it. The WiFi name and password in the example code must match those used by the phone/tablet and smart home.** </span>

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz band; otherwise, the ESP32 cannot connect. The 5 GHz band is not supported.**.

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> The phone or tablet must connect to the same WiFi network as the ESP32 board; otherwise, you will not be able to access the control page. The ESP32 board consumes a lot of power when using WiFi, so connect an external DC power supply (with sufficient voltage; a new battery is recommended) to meet its power requirements. If the power supply is inadequate, the ESP32 board will keep resetting and the code will not run properly.**

After connecting to WiFi successfully, the Serial Monitor displays the assigned IP address. (If no IP address appears, press the reset button on the ESP32 controller board to restart it and reconnect to WiFi.) The IP address varies between networks (WiFi networks).

![](media/WSA01.png)

The LCD1602 display also shows the corresponding IP address.

![](media/qxe12.jpg)

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> In this example, enter your own **ESP32 IP address** on the APP page. (**192.168.3.57 is used here as an example; change the IP address in the APP from 192.168.3.57 to your own ESP32 IP address.**)

**1. Open the APP and select WIFI**

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)

**2. Control the LED and fan with the APP**

A. Enter the IP address in the APP (the assigned IP address shown on the LCD1602, or the IP address shown in the IDE Serial Monitor after clicking ![](media/Serial-Port-Monitor.png))

B. Click **CONNECT** to connect to the IP address.

C. A successful connection is indicated by the word Connected appearing. Watch for it.

D. After connecting to the IP address, tap LED to turn on the smart home's LED. Tap the Fan button to turn on the fan. Follow the steps shown below.

![](media/APP1.jpg) 

![Img](../../media/image-22.gif)

#### 22.8 Code Flowchart

![](media/project22.png) 

#### 22.9 IoT Smart Home: Experiment Code 2 

⚠️ <span style="color: rgb(255, 76, 65);">**Important:**</span> After opening the code file, change the WiFi name and password that the ESP32 board will connect to. Replace `ChinaNet-2.4G-0DF0` and `ChinaNet@233` with your own Wi-Fi name and password, respectively. Update the WiFi name and password before uploading the code; otherwise, your ESP32 board will not be able to connect to the network.

```c
const char* ssid = "ChinaNet-2.4G-0DF0";  //Enter your own WiFi name
const char* pwd = "ChinaNet@233"; //Enter your own WiFi password
```

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> Make sure the WiFi name and password in the code match the network used by your computer, phone/tablet, ESP32 board, and router. All devices must be on the same local network (WiFi).**

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz band; otherwise, the ESP32 cannot connect. The 5 GHz band is not supported.**.

```c
/*  
 * Project: IoT_smart_home
 * Description: Control a smart home with a mobile APP
 * IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <Arduino.h>
#ifdef ESP32
#include <WiFi.h>
#elif defined(ESP8266)
#include <ESP8266WiFi.h>
#endif

#include <Wire.h>
#include <Adafruit_NeoPixel.h>
#define LED_PIN   26
#define LED_COUNT 4     // Number of additional pixels
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

//Define variables for the detected values
String request;
const char* ssid = "ChinaNet-2.4G-0DF0";  // Enter your own WiFi name
const char* pwd = "ChinaNet@233";  // Enter your own WiFi password
WiFiServer server(80);  //Initialize the WiFi server

#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);

#include <dht11.h>
#define DHT11PIN 17
dht11 DHT11; // Initialize dht11

#include <BuzzerESP32.h>
#define buzzer_pin 25
BuzzerESP32 buzzer(buzzer_pin);   // GPIO25

#define waterPin 34
#define fanPin1 19
#define fanPin2 18
#define led_y 12           // Yellow LED pin definition
#define gasPin 23
#define pyroelectric 14

// Servo channels
int channel_PWM1 = 13;
int channel_PWM2 = 10;
int freq_PWM = 50; 
int resolution_PWM = 10;
const int PWM_Pin1 = 5;
const int PWM_Pin2 = 13;

String dataBuffer = "4095,0,0,32,65";

int Rainwater, gas, pir, t, h;  //Define variables
unsigned long prevTask = 0;

void setup() {
  Serial.begin(9600);
  //Connect to WiFi
  WiFi.begin(ssid, pwd);
  //Check whether the connection succeeded
  Serial.println("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  delay(1000);
  //The Serial Monitor will display the wireless network name and IP address
  Serial.println("Connected to WiFi");
  Serial.print("WiFi NAME:");
  Serial.println(ssid);
  Serial.print("IP:");
  Serial.println(WiFi.localIP());

  //Initialize the LCD
  lcd.init();
  //Turn on the LCD backlight
  lcd.backlight();
  //lcd.noBacklight();
  lcd.clear();
  //Set the cursor position
  lcd.setCursor(0, 0);
  //Print to the LCD
  lcd.print("IP:");
  //Set the cursor position
  lcd.setCursor(0, 1);
  //Print to the LCD
  lcd.print(WiFi.localIP());

  pinMode(led_y, OUTPUT);
  pinMode(fanPin1, OUTPUT);
  pinMode(fanPin2, OUTPUT);
  pinMode(waterPin, INPUT);

  buzzer.setTimbre(30);                                  // Set timbre
  buzzer.playTone(0,0);                                  // Turn off the buzzer

  pinMode(gasPin, INPUT);
  pinMode(pyroelectric, INPUT);

  ledcAttach(PWM_Pin1, freq_PWM, resolution_PWM);
  ledcAttachChannel(PWM_Pin1, freq_PWM, resolution_PWM, channel_PWM1);
  ledcAttach(PWM_Pin2, freq_PWM, resolution_PWM);
  ledcAttachChannel(PWM_Pin2, freq_PWM, resolution_PWM, channel_PWM2);
  ledcWrite(PWM_Pin1, 25);
  delay(1000);
  ledcWrite(PWM_Pin2, 25);
  delay(1000);
  //Start the server
  server.begin();
}

void loop() {
  //Check whether the client is connected to the web server
  //When a client connects to the server, the “server.available()” function returns a WiFiClient object for communicating with the client.
  WiFiClient client = server.available();
  if (client) {
    Serial.println("New client connected");
    while (client.connected()) {
      //Check whether the server has sent data
      if (client.available()) {
        request = client.readStringUntil('s');
        Serial.print("Received message: ");
        Serial.println(request);
      }
      //Get all sensor data
      getSensorsData();
      //Put all data into the “data buffer”
      dataBuffer = "";
      dataBuffer += String(Rainwater);
      dataBuffer += ",";
      dataBuffer += String(gas);
      dataBuffer += ",";
      dataBuffer += String(pir);
      dataBuffer += ",";
      dataBuffer += String(t);
      dataBuffer += ",";
      dataBuffer += String(h);
      //Send the data to the server, which then forwards it to the app.
      if (millis() - prevTask >= 1000) {  // Execute once per second
        prevTask = millis();
        client.print(dataBuffer);
      }

      delay(500);

      //LED
      if (request == "a") {
        digitalWrite(led_y, HIGH);
      } else if (request == "A") {
        digitalWrite(led_y, LOW);
      }

      //Window servo
      if (request == "b") {
        ledcWrite(PWM_Pin1, 80); //A high pulse of about 2.5 ms in a 20 ms period (2.5/20*1024) rotates the servo to the specified angle.
        delay(1000);
      } else if (request == "B") {
        ledcWrite(PWM_Pin1, 25);  //A high pulse of about 0.5 ms in a 20 ms period (0.5/20*1024) rotates the servo to the specified angle.
        delay(1000);
      }

      //Play music on the buzzer
      if (request == "c") {
        birthday();
        buzzer.playTone(0,0);
      } else if (request == "C") {
        buzzer.playTone(0,0);
      }

      //Sound the buzzer
      if (request == "d") {
        buzzer.playTone(392,250);
      } else if (request == "D") {
        buzzer.playTone(0,0);
      }

      //Door servo
      if (request == "e") {
        ledcWrite(PWM_Pin2, 120);
        delay(1000);
      } else if (request == "E") {
        ledcWrite(PWM_Pin2, 25);
        delay(1000);
      }
 
      //Fan
      if (request == "f") {
        digitalWrite(fanPin2, LOW); //pwm = 0
        analogWrite(fanPin1, 100); //Set the PWM output value for the left motor, bound to LEDC channel 5, to 100.
      } else if (request == "F") {
        digitalWrite(fanPin2, LOW); //pwm = 0
        analogWrite(fanPin1, 0); //Set the PWM output value for the left motor, bound to LEDC channel 5, to 0.
      }

      //Turn the red LED of the SK6812 RGB on and off
      if (request == "g") {
        colorWipe(strip.Color(255,   0,   0), 50);
      } else if (request == "G") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }
 
      //Turn the orange LED of the SK6812 RGB on and off
      if (request == "h") {
        colorWipe(strip.Color(200,   100,   0), 50);
      } else if (request == "H") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }
 
      //Turn the yellow LED of the SK6812 RGB on and off
      if (request == "i") {
        colorWipe(strip.Color(200,   200,   0), 50);
      } else if (request == "I") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }

      //Turn the green LED of the SK6812 RGB on and off
      if (request == "j") {
        colorWipe(strip.Color(0,   255,   0), 50);
      } else if (request == "J") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }
 
      //Turn the cyan LED of the SK6812 RGB on and off
      if (request == "k") {
        colorWipe(strip.Color(0,   100,   255), 50);
      } else if (request == "K") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }

      //Turn the blue LED of the SK6812 RGB on and off
      if (request == "l") {
        colorWipe(strip.Color(0,   0,   255), 50);
      } else if (request == "L") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }
 
      //Turn the purple LED of the SK6812 RGB on and off
      if (request == "m") {
        colorWipe(strip.Color(100,   0,   255), 50);
      } else if (request == "M") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }

      //Turn the white LED of the SK6812 RGB on and off
      if (request == "n") {
        colorWipe(strip.Color(255,   255,   255), 50);
      } else if (request == "N") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }

      //SK6812RGB-sfx1
      if (request == "o") {
        rainbow(10);
      } else if (request == "O") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }

      //SK6812RGB-sfx2
      if (request == "p") {
        theaterChaseRainbow(50);
      } else if (request == "P") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }
      request = "";
    }
    Serial.println("Client disconnected");
  }
}

void getSensorsData() { 
   //Get the data
   int chk = DHT11.read(DHT11PIN); 
   t = DHT11.temperature;
   h = DHT11.humidity;
      
   //Raindrop sensor
   Rainwater = analogRead(waterPin); //Read the raindrop sensor's analog value and assign it to the Rainwater variable

   //Gas sensor
   gas = digitalRead(gasPin); //Read the gas sensor's analog value and assign it to the gas variable

   //PIR sensor
   pir = digitalRead(pyroelectric); //Read the PIR sensor's analog value and assign it to the gas variable
}

//Convert the data to percentages
String dataHandle(int data) {
  //Convert the analog value to a percentage
  int percentage = (data / 4095.0) * 100;
  //If the converted percentage is greater than 100, output 10.
  percentage = percentage > 100 ? 100 : percentage;
  //Six characters are used to store the hexadecimal string, with one as the terminator
  char hexString[3];
  //Convert the hexadecimal value to a 6-character hexadecimal string and add leading zeros: 0 becomes 00, 1 becomes 01…
  sprintf(hexString, "%02X", percentage);

  return hexString;
}

void birthday()
{
   buzzer.playTone(294,250);  //Parameters: frequency, delay, etc.
  buzzer.playTone(440,250);
  buzzer.playTone(392,250);
  buzzer.playTone(532,250);
  buzzer.playTone(494,250);
  buzzer.playTone(392,250);
  buzzer.playTone(440,250);
  buzzer.playTone(392,250);
  buzzer.playTone(587,250);
  buzzer.playTone(532,250);
  buzzer.playTone(392,250);
  buzzer.playTone(784,250);
  buzzer.playTone(659,250);
  buzzer.playTone(532,250);
  buzzer.playTone(494,250);
  buzzer.playTone(440,250);
  buzzer.playTone(698,250);
  buzzer.playTone(659,250);
  buzzer.playTone(532,250);
  buzzer.playTone(587,250);
  buzzer.playTone(532,500);
   buzzer.playTone(0,0);  //Off
}

void colorWipe(uint32_t color, int wait) {
   for(int i=0; i<strip.numPixels(); i++) { // For each pixel in the strip...
     strip.setPixelColor(i, color);         // Set the pixel color (RAM)
     strip.show();                          // Update the strip to match
     delay(wait);                           // Delay
  }
}

// Rainbow cycles across the entire strip. Delay between frames, in milliseconds.
void rainbow(int wait) {
  for(long firstPixelHue = 0; firstPixelHue < 5*65536; firstPixelHue += 256) {
     for(int i=0; i<strip.numPixels(); i++) { // For each pixel in the strip...
      int pixelHue = firstPixelHue + (i * 65536L / strip.numPixels());
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
    }
     strip.show(); // Update the strip
     delay(wait);  // Delay
  }
}

// Rainbow-enhanced Marquise-style. Delay between frames, in milliseconds.
void theaterChaseRainbow(int wait) {
  int firstPixelHue = 0;     // The first pixel starts red (hue 0).
  for(int a=0; a<30; a++) {  // Repeat 30 times...
    for(int b=0; b<3; b++) { // ‘b’ counts from 0 to 2…
      strip.clear();         // Set all pixels in RAM to 0 (off)
      // “c” counts from “b” in increments of 3…
      for(int c=b; c<strip.numPixels(); c += 3) {
        int      hue   = firstPixelHue + c * 65536L / strip.numPixels();
        uint32_t color = strip.gamma32(strip.ColorHSV(hue)); // color -> RGB
        strip.setPixelColor(c, color); // Set the value of pixel c to color
      }
      strip.show();                // Update the strip
      delay(wait);                 // Delay
      firstPixelHue += 65536 / 90; // The color wheel completes one cycle over 90 frames
    }
  }
}
```
#### 22.10 Procedure and Experimental Results 2

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board (ESP32 Dev Module) and appropriate serial port (COMxx), then click ![](media/cou0.png) to upload the example code to the ESP32 controller board. After the code uploads successfully and the board is powered on, click ![](media/Serial-Port-Monitor.png) to open the Serial Monitor and set the baud rate to 9600.

⚠️ <span style="color: rgb(255, 76, 65);">**Note: The phone/tablet and smart home must connect to the same WiFi network. Alternatively, enable a hotspot on the phone/tablet and connect the smart home to it. The WiFi name and password in the example code must match those used by the phone/tablet and smart home.** </span>

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz band; otherwise, the ESP32 cannot connect. The 5 GHz band is not supported.**.

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> The phone or tablet must connect to the same WiFi network as the ESP32 board; otherwise, you will not be able to access the control page. The ESP32 board consumes a lot of power when using WiFi, so connect an external DC power supply (with sufficient voltage; a new battery is recommended) to meet its power requirements. If the power supply is inadequate, the ESP32 board will keep resetting and the code will not run properly.**

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> An external power supply is essential. Use an external DC power supply (with sufficient voltage; a new battery is recommended) to meet the power requirements of the ESP32 controller board, the two servos, and the fan module. If their power requirements are not met, WiFi on the phone/tablet APP will disconnect.**

After connecting to WiFi successfully, the Serial Monitor displays the assigned IP address. (If no IP address appears, press the reset button on the ESP32 controller board to restart it and reconnect to WiFi.) The IP address varies between WiFi networks.

![](media/WSA01.png)

The LCD1602 display also shows the corresponding IP address.

![](media/qxe12.jpg)

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> In this example, enter your own **ESP32 IP address** on the APP page. (**192.168.3.57 is used here as an example; change the IP address in the APP from 192.168.3.57 to your own ESP32 IP address.**)

**1. Open the APP and select WIFI**

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)

**2. Control the smart home with the APP**

A. Enter the IP address in the APP (the assigned IP address shown on the LCD1602, or the IP address shown in the IDE Serial Monitor after clicking ![Img](./media/Serial-Port-Monitor.png))

B. Click **CONNECT** to connect to the IP address.

C. A successful connection is indicated by the word Connected appearing. Watch for it.

D. After connecting to the IP address, tap the corresponding buttons in the APP to control the sensor modules.

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> An external power supply is essential. Use an external DC power supply (with sufficient voltage; a new battery is recommended) to meet the power requirements of the ESP32 controller board, the two servos, and the fan module. If their power requirements are not met, the ESP32 controller board will keep resetting and the code will not run properly.**

![](media/app0.jpg)

![Img](../../media/image-22-1.gif)
