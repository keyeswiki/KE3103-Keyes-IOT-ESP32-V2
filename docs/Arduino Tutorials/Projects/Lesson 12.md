### Lesson 12: Open the Door with an RFID Card

#### 12.1 Project Introduction

Many residential communities now use card access to open doors, which is very convenient. In this lesson, we will learn how to use an RFID-MFRC522 module and an RFID card (key fob/white card) to control a door.

#### 12.2 Module Information

**(1) Component Overview**

**RFID:** RFID (Radio Frequency Identification) is a wireless communication technology. A complete RFID system generally consists of a transponder and a reader. We usually use a tag as the transponder. Each tag has a unique code and is attached to an object to identify it. The reader is a device used to read (or write) information on tags.

Products derived from RFID technology can be divided into three categories: passive RFID products, active RFID products, and semi-active RFID products. Passive RFID products were the earliest, most mature, and most widely used products on the market. They are found everywhere in our daily lives, such as transit cards, meal cards, bank cards, and hotel access cards. These are all examples of short-range contactless identification. The main operating frequencies of passive RFID products are 125KHZ (low frequency), 13.56MHZ (high frequency), 433MHZ (ultra-high frequency), and 915MHZ (ultra-high frequency). Active and semi-active RFID products operate at higher frequencies.

The RFID module we use is a passive RFID product operating at 13.56MHz.

**RFID-MFRC522 Card Reader Module:** The MFRC522 is a highly integrated reader/writer IC for 13.56MHz contactless communication. The MFRC522's internal transmitter can drive a reader/writer antenna designed to communicate with ISO/IEC 14443A/MIFARE cards and transponders without requiring additional active circuitry. The receiver module provides a robust and efficient implementation for demodulating and decoding signals from ISO/IEC 14443 A/MIFARE-compatible cards and transponders. The digital module handles complete ISO/IEC 14443A framing and error detection (parity and CRC).

This RFID module uses the MFRC522 as its controller chip and uses an I2C (Inter－Integrated Circuit) interface.

**(2) Specifications:**

Operating voltage: DC 3.3V-5V

Operating current: 13—100mA/DC 5V

Idle current: 10-13mA/DC 5V

Sleep current: \<80uA

Peak current: \<100mA

Operating frequency: 13.56MHz

Maximum power: 0.5W

Supported card types: mifare1 S50, mifare1 S70, mifare UltraLight, mifare Pro, mifare Desfire

Operating ambient temperature: -20—80℃
Storage ambient temperature: -40—85℃
Ambient relative humidity: 5%—95%

Data transmission rate: up to 10Mbit/s

#### 12.3 Experimental Components

|![](media/esp32.png)|![](media/RFID-MFRC522.png)|![](media/servo.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus board *1|RFID-MFRC522 card reader module *1|180-degree servo *1|3P cable *1|
|![](media/lcd1.png)|![](media/button.png)|![](media/white-card.jpeg)|![](media/4p.png)|
|I2C LCD1602 module *1|button *1|white card *1|4P cable *1| 
|![](media/4p1.png)|![](media/usb.png)|![Img](./media/blue-card.png)|  |
|4-pin black-red-blue-green female-to-female jumper wire *1|USB cable *1|key fob *1|  |

#### 12.4 Module Wiring Diagram

RFID-RC522 card reader module, button 1 at position ⑦ (left side) of the wooden house, and the control pins for the door servo and I2C 1602 LCD module:

|Button 1 at position ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Door servo (orange/yellow wire pin)|io13|
|RFID-MFRC522 card reader module (SDA pin)|SDA|
|RFID-MFRC522 card reader module (SCL pin)|SCL|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home has already been assembled. You do not need to disassemble and reassemble or rewire the RFID-RC522 module, button, servo, and I2C 1602 LCD module. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt12.png)

#### 12.5 Experiment Code

⚠️ <span style="color: rgb(255, 76, 65);">Important:</span> The UID values of the white RFID card and blue key fob may differ from one card/fob to another. Therefore, when you bring your own white card close to the sensing area of the RFID-MFRC522 card reader module, read its UID (Card UID) in the Serial Monitor and replace the value in the code with that UID (⚠️ <span style="color: rgb(255, 76, 65);">**Reminder: First upload the example code to the ESP32 board and open the Serial Monitor. Set the baud rate to 115200, then bring the white card close to the sensing area of the RFID-MFRC522 card reader module to read its UID. Replace the value in the code with that UID (Card UID).**</span>).

![](media/card-value.png)

```c
/*  
 * Project: RFID door
 * Description: RFID-controlled door
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C mylcd(0x27,16,2);
#include <ESP32Servo.h>
Servo myservo;
#include <Wire.h>
#include "MFRC522_I2C.h"
// The IIC pins default to ESP32 GPIO21 and GPIO22
// 0x28 is the I2C address of SDA. If it does not match, check the address with the I2C device.
MFRC522 mfrc522(0x28);   // Create MFRC522.
#define servoPin  13
#define btnPin 4
boolean btnFlag = 0;

String password = "";

void setup() {
  Serial.begin(115200);           // Initialize serial communication with the PC
  mylcd.init();
  mylcd.backlight();
  Wire.begin();                   // Initialize I2C
  mfrc522.PCD_Init();             // Initialize MFRC522
  ShowReaderDetails();            // Display PCD - MFRC522 reader details
  Serial.println(F("Scan PICC to see UID, type, and data blocks..."));

  myservo.attach(servoPin);   // Attach the servo on pin 13 to the servo object
  myservo.write(0);
  delay(1000);
  mylcd.setCursor(0, 0);
  mylcd.print("Card");
}

void loop() {
  // 
  if ( ! mfrc522.PICC_IsNewCardPresent() || ! mfrc522.PICC_ReadCardSerial() ) {
    delay(50);
    password = "";
    if(btnFlag == 1)
    {
      boolean btnVal = digitalRead(btnPin);
      if(btnVal == 0)  // If the close-door button is pressed (active-low)
      {
        mylcd.setCursor(0, 0);
        mylcd.print("close");
        myservo.write(0);
        delay(1000);
        btnFlag = 0;
      }
    }
    return;
  }
  
  // Select a door card. The UID and SAK are in mfrc522.uid.
  
  // Save the UID
  Serial.print(F(" Card UID: "));
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
    //Serial.print(mfrc522.uid.uidByte[i], HEX);
    Serial.print(mfrc522.uid.uidByte[i]);
    password = password + String(mfrc522.uid.uidByte[i]);
    delay(100);
  }
  if(password == "17121741227")  // Correct card number; open the door
  {
    mylcd.setCursor(0, 0);
    mylcd.clear();
    mylcd.print("open");
    myservo.write(180);
    delay(1000);
    password = "";
    btnFlag = 1;
  }
  else   // Incorrect card number; display an error
  {
    password = "";
    mylcd.setCursor(0, 0);
    mylcd.print("error");
  }
  //Serial.println(password);
}

void ShowReaderDetails() {
  //  Get MFRC522 software
  byte v = mfrc522.PCD_ReadRegister(mfrc522.VersionReg);
  Serial.print(F("MFRC522 Software Version: 0x"));
  Serial.print(v, HEX);
  if (v == 0x91)
    Serial.print(F(" = v1.0"));
  else if (v == 0x92)
    Serial.print(F(" = v2.0"));
  else
    Serial.print(F(" (unknown)"));
  Serial.println("");
  // Returning 0x00 or 0xFF may indicate that communication failed
  if ((v == 0x00) || (v == 0xFF)) {
    Serial.println(F("WARNING: Communication failure, is the MFRC522 properly connected?"));
  }
}
```

#### 12.6 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 board. After the example code uploads successfully, power on the board and set the Serial Monitor baud rate to 115200. Then bring the provided white card close to (or touch) the sensing area of the RFID-MFRC522 card reader module. The door will rotate open, and the LCD1602 will display “open”. Then press button 1 at position ⑦ (left side) of the wooden house once. The door will rotate closed, and the LCD1602 will display “close”. Bring the other blue key fob close to (or touch) the sensing area of the RFID-MFRC522 card reader module. The LCD1602 will display “error”.

![Img](../../media/image-12.gif)