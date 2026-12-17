### Lesson 17: Voice-Enabled Rain Detection System

***Caution: Spilling water on other sensors can cause a short circuit and equipment failure. Spilling water on batteries can cause them to overheat or explode. Exercise extreme caution when using the equipment, especially when it is used by young children; they must be supervised by a parent or guardian. To ensure safe operation, follow the applicable usage guidelines and safety standards.***

#### 17.1 Project Introduction

This tutorial explains how to build a rain detection system using a raindrop sensor, buzzer, I2C LCD1602 module, smart voice module, and ESP32. When the sensor detects rain, the ESP32 can trigger various actions, such as sending a notification, activating a sprinkler, or turning on the buzzer. This system can be used to monitor rainfall in gardens or agricultural settings, or to detect leaks in roofs or buildings. The raindrop sensor can be easily connected to an ESP32 development board to create a simple and effective rain detection system.

When the raindrop sensor detects rain, it sends a signal to the ESP32 development board, which can trigger various actions. For example, a buzzer can sound an alarm to alert users that it is raining, and the current rainfall percentage can be displayed on the I2C LCD1602 module. You can also speak a command such as “What is the current rainfall?” to the smart voice module. After receiving the corresponding command, the module can announce the current rainfall percentage. This feature is especially useful for outdoor gardening or agriculture, enabling users to take the necessary precautions to avoid overwatering plants.

In addition, a rain detection system using a raindrop sensor and ESP32 can detect leaks in roofs or buildings, helping prevent damage caused by water intrusion. Overall, the raindrop sensor is a versatile and effective tool for detecting the presence of water in a variety of applications.

#### 17.2 Components

|![](media/esp32.png)|![](media/SU-03T-1.png)|![](media/stem.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|Smart voice module *1|Raindrop sensor *1|3P cable *2|
|![](media/lcd2.png)|![](media/buzzer.png)|![](media/4p.png)|![](media/usb.png)|
|I2C LCD1602 module *1|Passive buzzer *1|4P cable *2|USB cable *1|


#### 17.3 Module Wiring Diagram

Control pins for the smart voice module, passive buzzer, I2C LCD1602 module, and raindrop sensor:

|Raindrop sensor (S pin)|io26|
|-|-|
|Passive buzzer (S pin)|io25|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home device has already been assembled. You do not need to disassemble and reassemble it or reconnect the raindrop sensor, passive buzzer, I2C LCD1602 module, and smart voice module. The wiring diagram is provided again here to help you write the code!**

![](media/pjt18.png)

#### 17.4 Experiment Code

**Note: You can set the condition thresholds in the code according to your actual situation.**

```c++
/*
 * Project: rainwater-detection-system
 * Description: Simulates a rain detection system using a raindrop sensor, smart voice control module, LCD1602 module, and passive buzzer
 * IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/

// Import the required library files
#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Define pin constants
const int RX_PIN = 27; // GPIO27 is the RX pin
const int TX_PIN = 16; // GPIO16 is the TX pin
const int SteamPin = 34;   // Define the raindrop sensor pin
const int BuzzerPin = 25; // Define the passive buzzer pin

SoftwareSerial mySerial(RX_PIN, TX_PIN); // Define software serial pins (RX, TX)

LiquidCrystal_I2C lcd(0x27, 16, 2); // Define the LCD address, rows, and columns

// Define variables
volatile int yuyin;
volatile double AnalogValue;
volatile int Value;

// Maximum length of serial messages
#define UART_SEND_MAX      32
#define UART_MSG_HEAD_LEN  2
#define UART_MSG_FOOT_LEN  2

// Serial message number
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

// Serial message parameter type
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
  // TODO: Call the actual serial send function for the project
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

// Convert a floating-point number to a double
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
   mySerial.begin(9600); // Software serial (communication with peripherals)
   Serial.begin(9600); // Hardware serial (communication with the computer)
   yuyin = 0; // Set the initial value of variable yuyin to 0
   AnalogValue = 0; // Set the initial value of variable AnalogValue to 0
   Value = 0; // Set the initial value of variable Value to 0
   Wire.begin(21,22); // Define the LCD communication pins
   lcd.init(); // Initialize the LCD
   lcd.backlight(); // Turn on the LCD backlight
   lcd.display(); // Turn on the LCD display
   lcd.clear(); // Clear the LCD
   pinMode(SteamPin, INPUT); // Set the raindrop sensor pin to input mode
   pinMode(BuzzerPin, OUTPUT); // Set the buzzer pin to output mode
}

void loop(){
   AnalogValue = analogRead(SteamPin); // Read the analog value from the raindrop sensor
   Value = round((AnalogValue / 4096.0) * 100); // Convert the sensor's analog value to a percentage and assign it to Value
   // Display information about the current rainfall percentage at the corresponding LCD position   
   lcd.setCursor(0, 0);
   lcd.print(String("RainWater(%):") + String(Value));
   lcd.setCursor(0, 1);
   lcd.print("");
    if (mySerial.available() > 0) { // Receive peripheral data (command parameter) from the voice control module
      yuyin = mySerial.read(); // Assign the received peripheral data (command parameter) to yuyin 
      Serial.println(yuyin); // Print the received peripheral data (command parameter) to the serial monitor 
      if (yuyin == 49) { // Check whether the received data (command parameter) is 49; if so, read and announce the rainfall percentage
       yuyin = 0;
       delay(3000);
       _uart_bobao3();
       delay(3000);
       _uart_bozhensgshu(Value);
       delay(2000);
     }
   }
    if (Value >= 10 && Value < 40) { // Check whether the rainfall percentage is at least 10 and less than 40; if so, sound buzzer alarm 1
      // Repeat 3 times
     for (int i = 0; i < 3; i++) {
        tone(BuzzerPin,200); // Sound a tone at frequency 200 on the buzzer
       delay(100);
        noTone(BuzzerPin); // Stop the buzzer
       delay(100);
     } 
    } else if (Value >= 40 && Value <= 90) { // Check whether the rainfall percentage is at least 40 and at most 90; if so, sound buzzer alarm 2
     for (int i = 0; i < 3; i++) {
       tone(BuzzerPin,400); 
       delay(100);
       noTone(BuzzerPin);
       delay(100);
     }
    } else if (Value > 90) { // Check whether the rainfall percentage is greater than 90; if so, sound buzzer alarm 3
     for (int i = 0; i < 3; i++) {
       tone(BuzzerPin,600);
       delay(100);
       noTone(BuzzerPin);
       delay(100);
     }
   }
   noTone(BuzzerPin);
   delay(500);
    lcd.clear(); // Clear the LCD display
}
```

#### 17.5 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the code. After the upload succeeds, the I2C LCD1602 module displays information about the current rainfall percentage (touch the sensing area of the raindrop sensor with a damp finger). The higher the rainfall percentage detected by the raindrop sensor, the louder the buzzer alarm.

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake the module. The speaker will then play the response “How can I help you?”;

After waking the smart voice module, speak into the microphone and say a command such as “What is the current rainfall?” or “How much rain is there now?” The module will then announce: “Reading the current rainfall for you” + “The current rainfall is [percentage] percent” + the rainfall percentage calculated from the raindrop sensor's analog value.

![Img](../../media/image-17.gif)