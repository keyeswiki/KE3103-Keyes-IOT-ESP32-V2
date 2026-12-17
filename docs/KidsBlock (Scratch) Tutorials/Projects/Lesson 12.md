### Lesson 12: Swipe Card to Open the Door

#### 12.1 Project Introduction

Many residential communities now use card access to open doors, which is very convenient. In this lesson, we will learn to use the RFID-MFRC522 module and an IC card (key fob/white card) to control a door.

#### 12.2 Module Information

**(1) Component Knowledge**

**RFID:** RFID (Radio Frequency Identification) is a wireless communication technology. A complete RFID system generally consists of a transponder and a reader. We usually use tags as transponders. Each tag has a unique code attached to an object to identify it. The reader is a device used to read (or write) tag information.

Products derived from RFID technology can be divided into three categories: passive RFID, active RFID, and semi-passive RFID. Passive RFID products were the earliest, most mature, and most widely used products on the market. They can be found throughout our daily lives, such as transit cards, meal cards, bank cards, and hotel access cards. These are all used for close-range identification. The main operating frequencies of passive RFID products are: 125KHZ (low frequency), 13.56MHZ (high frequency), 433MHZ (ultra-high frequency), and 915MHZ (ultra-high frequency). Active and semi-passive RFID products operate at higher frequencies.

The RFID module we use is a passive RFID product that operates at 13.56MHz.

**RFID-MFRC522 Card Reader Module:** The MFRC522 is a highly integrated reader/writer IC for 13.56MHz contactless communication. The MFRC522's internal transmitter can drive a reader/writer antenna designed to communicate with ISO/IEC 14443A/MIFARE cards and transponders without additional active circuitry. The receiver module provides a robust and efficient implementation for demodulating and decoding signals from ISO/IEC 14443 A/MIFARE-compatible cards and transponders. The digital module manages complete ISO/IEC 14443A framing and error detection (parity and CRC) functions.

This RFID module uses the MFRC522 as its control chip and an I2C (Inter－Integrated Circuit) interface.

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
Ambient storage temperature: -40—85℃
Ambient relative humidity: 5%—95%

Data transfer rate: up to 10Mbit/s

#### 12.3 Experiment Components

|![](media/esp32.png)|![](media/RFID-MFRC522.png)|![](media/servo.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus board *1|RFID-MFRC522 card reader module *1|180-degree servo *1|3P cable *1|
|![](media/lcd1.png)|![](media/button.png)|![](media/white-card.jpeg)|![](media/4p.png)|
|I2C LCD1602 module *1|button *1|white card *1|4P cable *1|
|![](media/4p1.png)|![](media/usb.png)|![Img](./media/blue-card.png)|  |
|4pin black/red/blue/green female-to-female jumper wires *1|USB cable *1|key fob *1|  |

#### 12.4 Module Wiring Diagram

RFID-RC522 card reader module, button 1 at position ⑦ (left side) of the wooden house, and the control pins for the door servo and I2C 1602 LCD module:

|Button 1 at position ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Door servo (orange-yellow wire pin)|io13|
|RFID-MFRC522 card reader module (SDA pin)|SDA|
|RFID-MFRC522 card reader module (SCL pin)|SCL|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home has already been assembled. You do not need to disassemble and reassemble or rewire the RFID-RC522 module, button, servo, or I2C 1602 LCD module. The wiring diagram is provided again here to make it easier for you to write the code!**

![](media/pjt12.png)

#### 12.5 Experiment Code

⚠️ <span style="color: rgb(255, 76, 65);">Important:</span> The card values for white RFID-RC522 cards and blue key fobs may vary. Therefore, when you bring your own white card near the sensing area of the RFID-MFRC522 card reader module, read its corresponding white card value (Card UID) in the Serial Monitor window and replace the value in the program with it (⚠️ <span style="color: rgb(255, 76, 65);">**Reminder: First upload the example code to the ESP32 board and open the Serial Monitor. Set the baud rate to 9600, then bring the white card near the sensing area of the RFID-MFRC522 card reader module to read its value. Replace the value in the program with the corresponding white card value (Card UID).**</span>).

![](media/C11.png)


![](media/pjtx18.png)

#### 12.6 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and appropriate serial port (COMxx), then click the button ![](media/upload.png) to upload the example code to the ESP32 board. After the example code has been uploaded successfully, power on the board and bring the provided white card near (or touch it to) the sensing area of the RFID-MFRC522 card reader module. The door will rotate open, and the LCD1602 will display ”open”. Press and hold (for about 1s) button 1 at position ⑦ (left side) of the wooden house to close the door; the LCD1602 will display ”close”. Bring another blue key fob near (or touch it to) the sensing area of the RFID-MFRC522 card reader module, and the LCD1602 will display “error”.

![Img](../../media/image-12.gif)