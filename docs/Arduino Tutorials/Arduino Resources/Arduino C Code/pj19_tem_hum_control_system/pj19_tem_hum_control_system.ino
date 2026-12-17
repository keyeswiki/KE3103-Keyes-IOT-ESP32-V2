/*
 * Project: temperature-humidity-control-system
 * Description: Simulates a farm temperature- and humidity-control fan system using an XTH11 temperature and humidity sensor, a voice control module, and a motor module
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/

// Import related libraries
#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <dht11.h>

// Define pin constants
const int RX_PIN = 27; // GPIO27 is the RX pin
const int TX_PIN = 16; // GPIO16 is the TX pin
const int DHT11PIN = 17; // XHT11 temperature and humidity sensor pin
const int MotorPin1 = 19; // (IN+)
const int MotorPin2 = 18; // (IN-)

// Define variables
volatile int yuyin;
volatile int Temperature;
volatile int Humidity;

LiquidCrystal_I2C lcd(0x27,16,2); // Define the LCD address and dimensions

SoftwareSerial mySerial(RX_PIN, TX_PIN); // Define the software serial pins (RX, TX)

dht11 DHT11; // Initialize dht11

// Maximum length of serial messages to send
#define UART_SEND_MAX      32
#define UART_MSG_HEAD_LEN  2
#define UART_MSG_FOOT_LEN  2

// Serial message number to send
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
  // TODO: Call the project's actual serial send function
  for(int i=0;i<len;i++){
    mySerial.write (*buff++);
  }
}

// Serial communication message tail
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

void setup(){
   mySerial.begin(9600); // Software serial (for communication with peripherals)
   Serial.begin(9600); // Hardware serial (for communication with the computer)
   pinMode(MotorPin1,OUTPUT); // Set the IN+ pin as an output
   pinMode(MotorPin2,OUTPUT); // Set the IN- pin as an output
   yuyin = 0; // Set the initial value of yuyin to 0
   Temperature = 0; // Set the initial value of Temperature to 0
   Humidity = 0; // Set the initial value of Humidity to 0
   Wire.begin(21,22); // Initialize the LCD communication pins
   lcd.init(); // Initialize the LCD
   lcd.backlight(); // Turn on the LCD backlight
   lcd.display(); // Turn on the LCD display
   lcd.clear(); // Clear the LCD
}

void loop(){
    // Read temperature and humidity data
   int chk = DHT11.read(DHT11PIN); 
   Temperature = DHT11.temperature;
   Humidity = DHT11.humidity;
    // Display temperature information at the corresponding position on the LCD
   lcd.setCursor(0, 0);
   lcd.print(String("Temp(C):") + String(Temperature));
    // Display humidity information at the corresponding position on the LCD
   lcd.setCursor(0, 1);
   lcd.print(String("Hum(%RH):") + String(Humidity));

    if (mySerial.available() > 0) { // Receive peripheral data (command parameters) from the voice control module
      yuyin = mySerial.read(); // Assign the received peripheral data (command parameters) to yuyin 
      Serial.println(yuyin); // Print the received peripheral data (command parameters) to the serial port 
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
   }
    if (Temperature >= 28 || Humidity > 70) { // Check whether the temperature is at least 48 or the humidity is above 70
      // Rotate the fan
     analogWrite(MotorPin1, 70);
     analogWrite(MotorPin2, 0);
    } else { // Otherwise, stop the fan 
     delay(3000);
     analogWrite(MotorPin1, 0);
     analogWrite(MotorPin2, 0);
     delay(200);
   }
   delay(500);
    lcd.clear(); // Clear the LCD display
}



