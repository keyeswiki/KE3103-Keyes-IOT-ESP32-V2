### Lesson 20: Voice-Controlled Smart Home System

#### 20.1 Project Introduction

After completing the previous series of voice-control projects, can we use the smart voice module to control more sensor modules in a smart home? Of course. In this project, the ESP32 board controls additional sensor modules, while the smart voice module provides real-time voice announcements of smart-home temperature, humidity, rainfall, and other data. It can also control the LED light for illumination, the SK6812, door opening and closing, window opening and closing, the motor module, and music playback.

#### 20.2 Components

|![](media/esp32.png)|![](media/xht11.png)|![](media/yellow-led2.png)|![](media/SK6812RGB.png)|
|-|-|-|-|
|ESP32 Plus board *1|XHT11 sensor *1|Yellow LED module *1|SK6812 RGB LED module *1|
|![](media/buzzer.png)|![](media/motor.png)|![](media/servo.png)|![](media/stem.png)|
|Passive buzzer *1|130 motor module *1|180-degree servo *2|Raindrop sensor *1|
|![](media/SU-03T-1.png)|![](media/4p.png)|![](media/fan2.png)|![](media/lcd2.png)|
|Smart voice module *1|4P cable *3|Fan blade *1|I2C LCD1602 module * 1|
|![](media/3p.png)| ![](media/usb.png)| | |
|3P cable *5|USB cable *1 | | |

#### 20.3 Module Wiring Diagram

⚠️ **Important: The smart home is already assembled, so you do not need to disassemble and reassemble all the sensors and modules or reconnect their wires. Because there are many sensors and modules, the wiring diagram would be too complex to clearly show their pin connections. The table instead lists the corresponding ESP32 board pins for each sensor and module, which also makes it easier to write the code!**

|Sensor/module name|Sensor/module pins|Corresponding ESP32 Plus board connections|
|-|-|-|
|Passive buzzer|G/V/S|G/V/io25|
|Yellow LED module|G/V/S|G/V/io12|
|130 motor module|GND/VCC/IN+/IN-|G/V/io19/io18|
|Servo 1 for door control|Brown wire/Red wire/Orange wire|G/V/io13|
|Servo 2 for window control|Brown wire/Red wire/Orange wire|G/V/io5|
|XHT11 module|G/V/S|G/V/io17|
|SK6812 RGB LED module|G/V/S|G/V/io26|
|LCD1602 display module|GND/VCC/SDA/SCL|GND/V/SDA/SCL|
|Raindrop sensor module|G/V/S|G/V/io34|
|Smart voice module|G/V/TXD/RXD|G/V/io16/io27|

#### 20.4 Experimental Code

```c++
/*
 * File name : Voice-Control-Smart-Home
 * Function   : Combines the smart voice control module with all sensors to simulate voice control of a smart home
 * IDE        : ARDUINO 2.3.6
 * Author     : https://www.keyesrobot.cn/
*/

// Import library files
#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h> 
#include <dht11.h> 
#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
 #include <avr/power.h> // Requires 16 MHz Adafruit Trinket
#endif

// Define pin constants
const int LED_PIN = 12;  // Define the LED pin
const int SteamPin = 34;   // Define the raindrop sensor pin
const int BuzzerPin = 25; // Define the passive buzzer pin
const int MotorPin1 = 19; // (IN+)
const int MotorPin2 = 18; // (IN-)
const int DHT11PIN = 17; // Temperature and humidity sensor pin
const int RX_PIN = 27; // GPIO27 is the RX pin
const int TX_PIN = 16; // GPIO5 is the TX pin
const int servoPin1 = 5;  // Define the window servo pin
const int servoPin2 = 13; // Define the door servo pin
const int SK6812RGB_PIN = 26;  // NeoPixel data pin
const int RGB_COUNT = 4; // Number of NeoPixels
Servo windowServo;  // Window servo
Servo doorServo;    // Door servo

SoftwareSerial mySerial(RX_PIN, TX_PIN); // Define software serial pins (RX, TX)
Adafruit_NeoPixel strip(RGB_COUNT, SK6812RGB_PIN, NEO_GRB + NEO_KHZ800);
LiquidCrystal_I2C lcd(0x27, 16, 2); // Define the LCD address and dimensions
dht11 DHT11; // Initialize dht11

// Servo angle parameters
int windowOpenAngle = 100;   // Window open angle
int windowCloseAngle = 0;   // Window closed angle
int doorOpenAngle = 180;     // Door open angle
int doorCloseAngle = 0;     // Door closed angle

// State variables
bool windowState = false;   // Window state: false = closed, true = open
bool doorState = false;     // Door state: false = closed, true = open

// LED brightness levels
const int LED_OFF = 0;
const int LED_DIM = 50;
const int LED_MEDIUM = 150;
const int LED_BRIGHT = 255;

// Define variables
volatile int yuyin;
volatile double AnalogValue;
volatile int Value1;
volatile int Temperature;
volatile int Humidity;

// Maximum length of serial messages
#define UART_SEND_MAX      32
#define UART_MSG_HEAD_LEN  2
#define UART_MSG_FOOT_LEN  2

// Serial message ID
#define U_MSG_bozhensgshu      1
#define U_MSG_boxiaoshu      2
#define U_MSG_bobao1      3
#define U_MSG_bobao2      4
#define U_MSG_bobao3      5
#define U_MSG_bobao4      6
#define U_MSG_bobao5      7
#define U_MSG_bobao6      8
#define U_MSG_bobao7      9
#define U_MSG_bobao8      10
#define U_MSG_bobao9      11
#define U_MSG_bobao10      12
#define U_MSG_bobao11      13
#define U_MSG_bobao12      14
#define U_MSG_bobao13      15
#define U_MSG_bobao14      16
#define U_MSG_bobao15      17
#define U_MSG_bobao16      18
#define U_MSG_bobao17      19
#define U_MSG_bobao18      20

// Serial message parameter types
typedef union {
  double d_double;
  int d_int;
  unsigned char d_ucs[8];
  char d_char;
  unsigned char d_uchar;
  unsigned long d_long;
  short d_short;
  float d_float;}uart_param_t;

// Implement the serial send function
void _uart_send_impl(unsigned char* buff, int len) {
  // TODO: Call the serial send function used by the actual project
  for(int i=0;i<len;i++){
    mySerial.write (*buff++);
  }
}

// Serial communication message terminator
const unsigned char g_uart_send_foot[] = {
  0x55, 0xaa
};

// Convert a 16-bit integer to a 32-bit integer
void _int16_to_int32(uart_param_t* param) {
  if (sizeof(int) >= 4)
    return;
  unsigned long value = param->d_long;
  unsigned long sign = (value >> 15) & 1;
  unsigned long v = value;
  if (sign)
    v = 0xFFFF0000 | value;
  uart_param_t p;  p.d_long = v;
  param->d_ucs[0] = p.d_ucs[0];
  param->d_ucs[1] = p.d_ucs[1];
  param->d_ucs[2] = p.d_ucs[2];
  param->d_ucs[3] = p.d_ucs[3];
}

// Convert a float to a double
void _float_to_double(uart_param_t* param) {
  if (sizeof(int) >= 4)
    return;
  unsigned long value = param->d_long;
  unsigned long sign = value >> 31;
  unsigned long M = value & 0x007FFFFF;
  unsigned long e =  ((value >> 23 ) & 0xFF) - 127 + 1023;
  uart_param_t p0, p1;
  p1.d_long = ((sign & 1) << 31) | ((e & 0x7FF) << 20) | (M >> 3);
  param->d_ucs[0] = p0.d_ucs[0];
  param->d_ucs[1] = p0.d_ucs[1];
  param->d_ucs[2] = p0.d_ucs[2];
  param->d_ucs[3] = p0.d_ucs[3];
  param->d_ucs[4] = p1.d_ucs[0];
  param->d_ucs[5] = p1.d_ucs[1];
  param->d_ucs[6] = p1.d_ucs[2];
  param->d_ucs[7] = p1.d_ucs[3];
}

// Serial communication message header
const unsigned char g_uart_send_head[] = {
  0xaa, 0x55
};

// Announcement function 1
void _uart_bobao1() {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bobao1;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 3] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 5);
}

// Announcement function 2
void _uart_bobao2() {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bobao2;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 3] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 5);
}
// Announcement function 3
void _uart_bobao3() {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bobao3;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 3] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 5);
}

// Announcement function 4
void _uart_bobao4() {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bobao4;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 3] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 5);
}

// Announce an integer
void _uart_bozhensgshu(int zhengshu) {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bozhensgshu;
    param.d_int = zhengshu;
    _int16_to_int32(&param);
    buff[3] = param.d_ucs[0];
    buff[4] = param.d_ucs[1];
    buff[5] = 0;
    buff[6] = 0;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 7] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 9);
}

void setup(){
   Serial.begin(9600); // Hardware serial (communicates with the computer)
   mySerial.begin(9600); // Software serial (communicates with peripherals) 
   yuyin = 0;  // Set the initial value of yuyin to 0 
   AnalogValue = 0; // Set the initial value of AnalogValue to 0
   Value1 = 0; // Set the initial value of Value1 to 0
   Temperature = 0; // Set the initial value of Temperature to 0
   Humidity = 0; // Set the initial value of Humidity to 0
   Wire.begin(21,22); // Define the LCD communication pins
   lcd.init(); // Initialize the LCD
   lcd.backlight(); // Turn on the LCD backlight
   lcd.display(); // Turn on the LCD display
   lcd.clear(); // Clear the LCD
   pinMode(SteamPin, INPUT); // Set the raindrop sensor pin to input mode
   pinMode(BuzzerPin, OUTPUT); // Set the buzzer pin to output mode
   pinMode(MotorPin1,OUTPUT); // Set the MotorPin1(IN+) pin to output mode
   pinMode(MotorPin2,OUTPUT); // Set the MotorPin2(IN-) pin to output mode
   pinMode(LED_PIN, OUTPUT); // Set the LED pin to output mode  
   windowServo.attach(servoPin1); // Initialize the window servo
   doorServo.attach(servoPin2);   // Initialize the door servo
   windowServo.write(windowCloseAngle); // Initial window position: closed
   doorServo.write(doorCloseAngle);  // Initial door position: closed
   #if defined(__AVR_ATtiny85__) && (F_CPU == 16000000)
      clock_prescale_set(clock_div_1);
   #endif
    strip.begin();           // Initialize the NeoPixel strip
    strip.show();            // Turn off all pixels
    strip.setBrightness(50); // Set the brightness (maximum 255)
    //Configure LEDC channel
   ledcAttachChannel(BuzzerPin, 1000, 8, 4);
}

void loop(){
     //Get temperature and humidity data
   int chk = DHT11.read(DHT11PIN); 
   Temperature = DHT11.temperature;
   Humidity = DHT11.humidity;
    AnalogValue = analogRead(SteamPin); // Read the analog value from the raindrop sensor
    Value1 = round((AnalogValue / 4096.0) * 100); //Convert the sensor's analog value to a percentage and assign it to Value1
   lcd.setCursor(1, 0);
   lcd.print("Voice Control");
    // Display humidity-related information at the corresponding LCD position
   lcd.setCursor(3, 1);
   lcd.print("Smart Home");
    if (mySerial.available() > 0) { // Receive peripheral data (command parameter) from the voice control module
      yuyin = mySerial.read(); // Assign the received peripheral data (command parameter)
      Serial.println(yuyin);  // Print the received peripheral data (command parameter) to the serial monitor
      if (yuyin == 1) { // Received peripheral data (command parameter) is 1: turn on the LED at brightness 150
       analogWrite(LED_PIN, LED_MEDIUM);
    }
      if (yuyin == 2) { // Received data is 2: turn off the light
       analogWrite(LED_PIN, LED_OFF);
    }
      if (yuyin == 3) { // Received data is 3: set the light to maximum brightness
       analogWrite(LED_PIN, LED_BRIGHT); 
    } 
      if (yuyin == 4) { // Received data is 4: dim the light
       analogWrite(LED_PIN, LED_DIM); 
    }
      if (yuyin == 5) { // Received peripheral data (command parameter) is 5: turn on the fan at speed 100
       analogWrite(MotorPin1, 100);
       analogWrite(MotorPin2, 0);
    }
      if (yuyin == 7) { // Received peripheral data (command parameter) is 7: increase the fan speed to 200
       analogWrite(MotorPin1, 200);
       analogWrite(MotorPin2, 0);
    }
      if (yuyin == 8) { // Received peripheral data (command parameter) is 8: decrease the fan speed to 100
       analogWrite(MotorPin1, 100);
       analogWrite(MotorPin2, 0);
    }
      if (yuyin == 6) { // Received peripheral data (command parameter) is 6: turn off the fan
       analogWrite(MotorPin1, 0);
       analogWrite(MotorPin2, 0);
    }
      if (yuyin == 11) { // Received peripheral data (command parameter) is 11: play music
       ledcWriteTone(BuzzerPin, 262);
       delay(200);
       ledcWriteTone(BuzzerPin, 294);
       delay(200);
       ledcWriteTone(BuzzerPin, 330);
       delay(200);
       ledcWriteTone(BuzzerPin, 349);
       delay(200);
       ledcWriteTone(BuzzerPin, 392);
       delay(200);
       ledcWriteTone(BuzzerPin, 440);
       delay(200);
       ledcWriteTone(BuzzerPin, 494);
       delay(200);
       ledcWriteTone(BuzzerPin, 0);
       delay(200);
    }
      if (yuyin == 12) { // Received peripheral data (command parameter) is 12: stop the music
       ledcWriteTone(BuzzerPin, 0);
    }
      if (yuyin == 13) { // Received data is 13: turn on the red SK6812 RGB light 
       colorWipe(strip.Color(255, 0, 0), 50);  
    }
      if (yuyin == 14) { // Received data is 14: turn off the red light
       colorWipe(strip.Color(0, 0, 0), 50);    
    }
      if (yuyin == 15) { // Received data is 15: turn on the green light
       colorWipe(strip.Color(0, 255, 0), 50);  
    } 
      if (yuyin == 16) { // Received data is 16: turn off the green light
       colorWipe(strip.Color(0, 0, 0), 50);  
    }
      if (yuyin == 17) { // Received data is 17: turn on the blue light
       colorWipe(strip.Color(0, 0, 255), 50); 
    }
      if (yuyin == 18) { // Received data is 18: turn off the blue light
       colorWipe(strip.Color(0, 0, 0), 50);   
    }
      if (yuyin == 36) { // Received data is 36: turn on the color lights with an enhanced rainbow-chase effect
       theaterChaseRainbow(50); 
    }
      if (yuyin == 37) { // Received data is 37: turn off the color lights
       colorWipe(strip.Color(0, 0, 0), 50);   
    }
     if (yuyin == 57) {
       openWindow();
    } 
     if (yuyin == 58) {
       closeWindow();
    } 
     if (yuyin == 59) {
       openDoor();
    } 
     if (yuyin == 60) {
       closeDoor();
    }
      if (yuyin == 47) { // Check whether the received peripheral data (command parameter) is 47; measure the temperature and announce it
        yuyin = 0;
        delay(2000);
        _uart_bobao1();
        delay(2000);
        _uart_bozhensgshu(Temperature);
        delay(2000);
        _uart_bobao2();
        delay(2000);
    }
      if (yuyin == 48) { // Check whether the received peripheral data (command parameter) is 48; measure the humidity and announce it
        yuyin = 0;
        delay(2000);
        _uart_bobao4();
        delay(2000);
        _uart_bozhensgshu(Humidity);
        delay(2000);
    }
      if (yuyin == 49) { // Check whether the received data (command parameter) is 49; measure the rainfall percentage and announce it
       yuyin = 0;
       delay(3000);
       _uart_bobao3();
       delay(3000);
       _uart_bozhensgshu(Value1);
       delay(2000);
    }
  } 
   ledcWriteTone(BuzzerPin, 0); 
}

// Open the window
void openWindow() {
  if (!windowState) {
    windowServo.write(windowOpenAngle);
    windowState = true;
     Serial.println("Window is open");
  } else {
     Serial.println("Window is already open");
  }
}

// Close the window
void closeWindow() {
  if (windowState) {
    windowServo.write(windowCloseAngle);
    windowState = false;
     Serial.println("Window is closed");
  } else {
     Serial.println("Window is already closed");
  }
}

// Open the door
void openDoor() {
  if (!doorState) {
    doorServo.write(doorOpenAngle);
    doorState = true;
     Serial.println("Door is open");
  } else {
     Serial.println("Door is already open");
  }
}

// Close the door
void closeDoor() {
  if (doorState) {
    doorServo.write(doorCloseAngle);
    doorState = false;
     Serial.println("Door is closed");
  } else {
     Serial.println("Door is already closed");
  }
}

// Fill the strip with one color
void colorWipe(uint32_t color, int wait) {
  for(int i=0; i<strip.numPixels(); i++) { 
     strip.setPixelColor(i, color); // Set the pixel color
     strip.show();                  // Update the LED strip
     delay(wait);                   // Pause
  }
}

// Enhanced rainbow theater-chase. Pass the delay between frames (in milliseconds).
void theaterChaseRainbow(int wait) {
  int firstPixelHue = 0;     // The first pixel starts red (hue 0)
  for(int a=0; a<30; a++) {  // Repeat 30 times...
    for(int b=0; b<3; b++) { // ‘b’ counts from 0 to 2...
      strip.clear();         // Set all pixels in RAM to 0 (off)
      // “c” counts from “b” to the end of the strip in increments of 3…
      for(int c=b; c<strip.numPixels(); c += 3) {
        // Offset the hue of pixel ‘c’ by a certain amount,
        // so the color wheel completes one full rotation along the strip (strip. numpixels（）steps; range 65536):
        int hue   = firstPixelHue + c * 65536L / strip.numPixels();
        uint32_t color = strip.gamma32(strip.ColorHSV(hue)); // hue -> RGB
        strip.setPixelColor(c, color); // Set the value of pixel c to color
      }
      strip.show();                // Update the strip with the new contents
      delay(wait);                 // Pause briefly
      firstPixelHue += 65536 / 90; // The color wheel completes one cycle over 90 frames
    }
  }
}
```
#### 20.5 Experimental Results

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the code. After the upload succeeds, the LCD1602 display shows “Voice Controll Smart Home”.

![](media/OPKJ11.jpg)

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it. The speaker then replies, “How can I help you?”;

After waking the smart voice module, say a command such as “Turn on the desk lamp,” “Please turn on the light,” “Turn on the light,” “Switch on the light,” or “I'm home.” The speaker replies, “Lighting has been turned on for you,” and the LED lights up;

Say a command such as “Make it brighter” or “A little brighter.” The speaker replies, “The light has been brightened,” and the LED gets brighter;

Say a command such as “Dim it a little” or “A little dimmer.” The speaker replies, “The light has been dimmed,” and the LED gets dimmer;

Say a command such as “Turn off the desk lamp,” “Please turn off the light,” “Turn off the light,” “I'm going to bed,” “Switch off the light,” or “I'm leaving.” The speaker replies, “Lighting has been turned off for you,” and the LED turns off;

Say a command such as “Turn on the fan,” “Please turn on the fan,” or “Switch on the fan.” The speaker replies, “The fan has been turned on for you,” and the fan starts spinning;

Say a command such as “Increase the fan speed” or “A little faster.” The speaker replies, “Fan speed increased,” and the fan spins faster;

Say a command such as “Decrease the fan speed” or “A little slower.” The speaker replies, “Fan speed decreased,” and the fan spins more slowly;

Say a command such as “Turn off the fan,” “Please turn off the fan,” “Switch off the fan,” or “Shut off the fan.” The speaker replies, “The fan has been turned off for you,” and the fan stops;

Say a command such as “Play music.” The speaker replies, “Music will be played for you,” and the buzzer plays music;

Say a command such as “Stop the music.” The speaker replies, “Music has been stopped for you,” and the buzzer stops sounding;

Say a command such as “Turn on the red light.” The speaker replies, “The red light has been turned on for you,” and the SK6812 lights up red;

Say a command such as “Turn off the red light.” The speaker replies, “The red light has been turned off for you,” and the SK6812 turns off;

Say a command such as “Turn on the blue light.” The speaker replies, “The blue light has been turned on for you,” and the SK6812 lights up blue;

Say a command such as “Turn off the blue light.” The speaker replies, “The blue light has been turned off for you,” and the SK6812 turns off;

Say a command such as “Turn on the green light.” The speaker replies, “The green light has been turned on for you,” and the SK6812 lights up green;

Say a command such as “Turn off the green light.” The speaker replies, “The green light has been turned off for you,” and the SK6812 turns off;

Say a command such as “Turn on the color lights.” The speaker replies, “The color lights have been turned on for you,” and the SK6812 lights up in multiple colors;

Say a command such as “Turn off the color lights.” The speaker replies, “The color lights have been turned off for you,” and the SK6812 turns off;

Say a command such as “Open the window” or “Open the window.” The serial monitor prints command parameter “57,” and the speaker replies, “The window has been opened for you”;

Say a command such as “Close the window” or “Shut the window.” The serial monitor prints command parameter “58,” and the speaker replies, “The window has been closed for you”;

Say a command such as “Open the door” or “Open the door.” The serial monitor prints command parameter “59,” and the speaker replies, “The door has been opened for you”;

Say a command such as “Close the door” or “Shut the door.” The serial monitor prints command parameter “60,” and the speaker replies, “The door has been closed for you”;

Say a command such as “What is the current rainfall?” or “How much rain is there now?” The system then announces, “Reading the current rainfall for you” + “The current rainfall is” + “the rainfall percentage calculated from the raindrop sensor's analog value”;

Say a command such as “What is the current temperature?” or “How warm is it now?” The system then announces, “Reading the temperature for you” + “The current temperature is” + “the temperature detected by the XHT11 temperature and humidity sensor” + “degrees”;

Say a command such as “What is the current humidity?” or “What is the humidity now?” The system then announces, “Reading the humidity for you” + “The current humidity is” + “the humidity detected by the XHT11 temperature and humidity sensor”.

![Img](../../media/image-20.gif)