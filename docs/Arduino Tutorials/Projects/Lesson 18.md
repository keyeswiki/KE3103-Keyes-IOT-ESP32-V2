### Lesson 18: Voice-Controlled Fan System

#### 18.1 Project Introduction

Summer is here, and fans have become little lifesavers at home and in shopping malls. But does manually adjusting the fan speed every time feel like a bit of a hassle? Imagine moving just your lips and having the fan obey your commands—how convenient would that be! Voice-controlled fans are truly a boon for the lazy! No need to use your hands; simply give a voice command to turn the fan on or off, adjust its speed, and more.

Imagine coming home and calling out a command such as “Turn on the fan” as soon as you walk in, and immediately feeling a cool breeze on your face. If the airflow feels too weak, call out a command such as “Turn it up,” and feel the breeze grow stronger. If the airflow is too strong and you need to turn it down, call out a command such as “Turn it down,” and immediately feel the breeze weaken. When you need to go out, call out a command such as “Turn off the fan,” and the fan will stop right away.

This convenience can greatly improve quality of life, especially for people with limited mobility and shopping mall owners.


The voice-controlled fan system combines a smart voice module and a motor module to adjust the temperature in the home using voice commands.

#### 18.2 Components

|![](media/esp32.png)|![](media/SU-03T-1.png)|![](media/motor.png)|
|-|-|-|
|ESP32 Plus mainboard *1|Smart voice module *1|130 motor module *1|
|![](media/fan2.png)|![](media/4p.png)|![](media/usb.png)|
|Fan blade *1|4P cable *2|USB cable *1|

#### 18.3 Wiring Diagram

Control pins for the smart voice module and 130 motor module:

|130 motor module (IN+ pin)|io19|
|-|-|
|130 motor module (IN- pin)|io18|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|


⚠️ **Important: The smart farm has already been assembled. You do not need to remove and reassemble or reconnect the motor module and smart voice module. The wiring diagram is provided here again to make it easier for you to write the code!**

![](media/pjt19.png)

#### 18.4 Experiment Code

```c++
/*
 * Project: voice-control-fan-system
 * Description: Combines the smart voice module and motor to simulate a voice-controlled fan system for a farm
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/

// Import relevant library files
#include <SoftwareSerial.h>

// Define pin constants
const int RX_PIN = 27;  // GPIO27 pin is RX
const int TX_PIN = 16;  // GPIO16 pin is TX
const int MotorPin1 = 19; // (IN+)
const int MotorPin2 = 18; // (IN-)

SoftwareSerial mySerial(RX_PIN, TX_PIN); // Define software serial pins (RX, TX)

// Define variables
volatile int yuyin;

// Maximum length of serial transmission message
#define UART_SEND_MAX      32
#define UART_MSG_HEAD_LEN  2
#define UART_MSG_FOOT_LEN  2

// Serial transmission message number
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

// Implement the serial transmission function
void _uart_send_impl(unsigned char* buff, int len) {
  // TODO: Call the serial transmission function used by the actual project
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

void setup(){
  Serial.begin(9600); // Hardware serial (communicates with the computer)
  mySerial.begin(9600); // Software serial (communicates with peripherals)
  yuyin = 0; // Set the initial value of variable yuyin to 0
  pinMode(MotorPin1,OUTPUT); // Set the MotorPin1(IN+) pin to output mode
  pinMode(MotorPin2,OUTPUT); // Set the MotorPin2(IN-) pin to output mode
}

void loop(){
  if (mySerial.available() > 0) { // Receive peripheral data (command parameter) from the voice control module
    yuyin = mySerial.read();  // Assign the received peripheral data (command parameter)
    Serial.println(yuyin);  // Print the received peripheral data (command parameter) to the serial monitor
    if (yuyin == 5) { // Received peripheral data (command parameter) is 5: turn on the fan at speed 100
      yuyin = 0;  // Clear the recognition result
      delay(2000);
      analogWrite(MotorPin1, 100);
      analogWrite(MotorPin2, 0);
    }
    if (yuyin == 7) { // Received peripheral data (command parameter) is 7: increase fan speed to 200
      yuyin = 0;
      delay(2000);
      analogWrite(MotorPin1, 200);
      analogWrite(MotorPin2, 0);
    }
    if (yuyin == 8) { // Received peripheral data (command parameter) is 8: decrease fan speed to 100
      yuyin = 0;
      delay(2000);
      analogWrite(MotorPin1, 100);
      analogWrite(MotorPin2, 0);
    }
    if (yuyin == 6) { // Received peripheral data (command parameter) is 6: turn off the fan
      yuyin = 0;
      delay(2000);
      analogWrite(MotorPin1, 0);
      analogWrite(MotorPin2, 0);
    }
  }
}
```

#### 18.5 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button![](media/cou0.png)to upload the code.

After the code uploads successfully, speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it up. The speaker will respond, “How can I help you?”;

After waking the smart voice module, say a command such as “Turn on the fan,” “Please turn on the fan,” or “Fan on” into the microphone. The speaker will respond, “The fan has been turned on for you,” and the fan will start spinning;

Say a command such as “Turn it up” or “A little higher” into the microphone. The speaker will respond, “The fan speed has increased,” and the fan will spin faster;

Say a command such as “Turn it down” or “A little lower” into the microphone. The speaker will respond, “The fan speed has decreased,” and the fan will spin more slowly;

Say a command such as “Turn off the fan,” “Please turn off the fan,” “Fan off,” or “Switch off the fan” into the microphone. The speaker will respond, “The fan has been turned off for you,” and the fan will stop spinning.

![Img](../../media/image-18.gif)