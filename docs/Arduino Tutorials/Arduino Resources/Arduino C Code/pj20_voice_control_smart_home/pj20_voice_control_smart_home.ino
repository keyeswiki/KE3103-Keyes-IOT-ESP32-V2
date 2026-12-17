/*
 * Filename: Voice-Control-Smart-Home
 * Function: Combine a smart voice control module and all sensors to simulate voice-controlled smart home functionality
 * Compile IDE: ARDUINO 2.3.6
 * Author: https://www.keyesrobot.cn/
*/

// Import libraries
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
bool windowState = false;   // Window state: false-closed, true-open
bool doorState = false;     // Door state: false-closed, true-open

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

// Maximum length of serial transmission message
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

// Serial transmission function implementation
void _uart_send_impl(unsigned char* buff, int len) {
  // TODO: Call the project's actual serial transmission function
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

// Playback function 1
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

// Playback function 2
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
// Playback function 3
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

// Playback function 4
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
    strip.setBrightness(50); // Set brightness (maximum 255)
    //Configure LEDC channel
   ledcAttachChannel(BuzzerPin, 1000, 8, 4);
}

void loop(){
     //Get temperature and humidity data
   int chk = DHT11.read(DHT11PIN); 
   Temperature = DHT11.temperature;
   Humidity = DHT11.humidity;
    AnalogValue = analogRead(SteamPin); // Get the analog value from the raindrop sensor
    Value1 = round((AnalogValue / 4096.0) * 100); //Convert the sensor's analog value to a percentage and assign it to Value1
   lcd.setCursor(1, 0);
   lcd.print("Voice Control");
    // Display humidity information at the corresponding LCD position
   lcd.setCursor(3, 1);
   lcd.print("Smart Home");
    if (mySerial.available() > 0) { // Receive peripheral data (command parameter) from the voice control module
      yuyin = mySerial.read(); // Assign the received peripheral data (command parameter) to yuyin
      Serial.println(yuyin);  // Print the received peripheral data (command parameter) to the serial port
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
      if (yuyin == 7) { // Received peripheral data (command parameter) is 7: increase fan speed to 200
       analogWrite(MotorPin1, 200);
       analogWrite(MotorPin2, 0);
    }
      if (yuyin == 8) { // Received peripheral data (command parameter) is 8: decrease fan speed to 100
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
      if (yuyin == 13) { // Received data is 13: turn on the red SK6812RGB light 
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
      if (yuyin == 36) { // Received data is 36: turn on the color lights with an enhanced rainbow chase effect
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
     strip.show();                  // Update the strip
     delay(wait);                   // Pause
  }
}

// Enhanced rainbow theater-chase effect. Pass the delay between frames (in milliseconds).
void theaterChaseRainbow(int wait) {
  int firstPixelHue = 0;     // The first pixel starts red (hue 0)
  for(int a=0; a<30; a++) {  // Repeat 30 times...
    for(int b=0; b<3; b++) { // ‘b’ counts from 0 to 2...
      strip.clear();         // Set all pixels in RAM to 0 (off)
      // “c” counts from “b” to the end of the strip in increments of 3…
      for(int c=b; c<strip.numPixels(); c += 3) {
        // The hue of pixel ‘c’ is offset by a certain amount,
        // so that the color wheel completes one full rotation (range 65536) along the length of the strip (strip.numpixels() steps):
        int hue   = firstPixelHue + c * 65536L / strip.numPixels();
        uint32_t color = strip.gamma32(strip.ColorHSV(hue)); // hue -> RGB
        strip.setPixelColor(c, color); // Set pixel c to color
      }
      strip.show();                // Update the strip with the new contents
      delay(wait);                 // Pause briefly
      firstPixelHue += 65536 / 90; // The color wheel cycle spans 90 frames
    }
  }
}
