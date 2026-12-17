### Lesson 12: Open the Door with an RFID Card

#### 12.1 Project Overview

Many residential communities now use card access systems to open doors, which is very convenient. In this lesson, we will learn how to use an RFID-MFRC522 module and an RFID card (key fob/white card) to control a door.

#### 12.2 Module Information

**(1) Component Basics**

**RFID:** RFID (Radio Frequency Identification) is a wireless communication technology. A complete RFID system generally consists of a transponder and a reader. We usually use tags as transponders. Each tag has a unique code attached to an object to identify it. The reader is a device used to read (or write) information on tags.

Products derived from RFID technology can be divided into three categories: passive RFID, active RFID, and semi-passive RFID products. Passive RFID products were the first to enter the market and are the most mature and widely used. They are ubiquitous in daily life, including transit cards, meal cards, bank cards, and hotel access cards. These are all used for short-range contactless identification. The main operating frequencies of passive RFID products are 125KHZ (low frequency), 13.56MHZ (high frequency), 433MHZ (ultra-high frequency), and 915MHZ (ultra-high frequency). Active and semi-passive RFID products operate at higher frequencies.

The RFID module we use is a passive RFID product operating at 13.56MHz.

**RFID-MFRC522 Card Reader Module:** The MFRC522 is a highly integrated reader/writer IC for 13.56MHz contactless communication. Its internal transmitter can drive a reader/writer antenna designed to communicate with ISO/IEC 14443A/MIFARE cards and transponders without additional active circuitry. The receiver module provides a robust and efficient implementation for demodulating and decoding signals from ISO/IEC 14443 A/MIFARE-compatible cards and transponders. The digital module handles complete ISO/IEC 14443A framing and error detection (parity and CRC) functions.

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

Operating ambient temperature: -20—80℃ (Celsius)  
Storage ambient temperature: -40—85℃ (Celsius)  
Ambient relative humidity: 5%—95% RH

Data transfer rate: up to 10Mbit/s

#### 12.3 Experiment Components

|![](media/esp32.png)|![](media/RFID-MFRC522.png)|![](media/servo.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|RFID-MFRC522 card reader module *1|180-degree servo *1|3P cable *1|
|![](media/lcd1.png)|![](media/button.png)|![](media/white-card.jpeg)|![](media/4p.png)|
|I2C LCD1602 module *1|Button *1|White card *1|4P cable *1| 
|![](media/4p1.png)|![](media/usb.png)|![Img](./media/blue-card.png)|  |
|4-pin black-red-blue-green female-to-female jumper wires *1|USB cable *1|Key fob *1|  |

#### 12.4 Module Wiring Diagram

RFID-RC522 card reader module, button 1 at position ⑦ on the wooden house (left side), and the control pins for the door servo and I2C 1602 LCD module:

|Button 1 at position ⑦ on the wooden house (left side) (S pin)|io4|
|-|-|
|Door servo (orange-yellow wire pin)|io13|
|RFID-MFRC522 card reader module (SDA pin)|SDA|
|RFID-MFRC522 card reader module (SCL pin)|SCL|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home setup has already been assembled. You do not need to disassemble and reassemble or rewire the RFID-RC522 module, button, servo, or I2C 1602 LCD module. The wiring diagram is provided again here to make it easier for you to write the code!**

![](media/pjt12.png)

#### 12.5 Experiment Code

⚠️ <span style="color: rgb(255, 76, 65);">Important:</span> The UID values of white RFID-RC522 cards and blue key fobs may differ from one card or key fob to another. Therefore, when you bring your own white card close to the sensing area of the RFID-MFRC522 card reader module, read its corresponding white card value (Card UID) in the Serial Monitor and replace the value in the program with it (⚠️ <span style="color: rgb(255, 76, 65);">**Reminder: First upload the example code to the ESP32 controller board and open the Serial Monitor. Set the baud rate to 9600, then bring the white card close to the sensing area of the RFID-MFRC522 card reader module to read its value. Replace the value in the program with the corresponding white card value (Card UID).**</span>).

![](media/card-value1.png)


![](media/pjty18.png)

#### 12.6 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button ![](media/upload2.png) to upload the example code to the ESP32 controller board. After the example code uploads successfully, power on the board and bring the provided white card close to (or touch) the sensing area of the RFID-MFRC522 card reader module. The door will rotate open, and the LCD1602 will display ”open”. Press and hold (for about 1s) button 1 at position ⑦ on the wooden house (left side); the door will rotate closed, and the LCD1602 will display ”close”. Bring another blue key fob close to (or touch) the sensing area of the RFID-MFRC522 card reader module, and the LCD1602 will display “error”.

![Img](../../media/image-12.gif)