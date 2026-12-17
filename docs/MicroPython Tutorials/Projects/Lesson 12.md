### Lesson 12: Open the Door with an RFID Card

#### 12.1 Project Introduction

Many residential communities now use card access systems, which are very convenient. In this lesson, we will learn how to use the RFID-MFRC522 module and an RFID card (key fob/white card) to control a door.

#### 12.2 Module Information

**(1) Component Knowledge**

**RFID:** RFID (Radio Frequency Identification) is a wireless communication technology. A complete RFID system generally consists of a transponder and a reader. We usually use tags as transponders. Each tag has a unique code attached to an object to identify it. A reader is a device used to read (or write) tag information.

Products derived from RFID technology can be divided into three categories: passive RFID products, active RFID products, and semi-active RFID products. Passive RFID products were the earliest, most mature, and most widely used products on the market. They are everywhere in our daily lives, such as bus cards, meal cards, bank cards, and hotel access cards. These are all used for short-range contactless identification. The main operating frequencies of passive RFID products are: 125KHZ (low frequency), 13.56MHZ (high frequency), 433MHZ (ultra-high frequency), and 915MHZ (ultra-high frequency). Active and semi-active RFID products operate at higher frequencies.

The RFID module we use is a passive RFID product operating at 13.56MHz.

**RFID-MFRC522 Card Reader Module:** The MFRC522 is a highly integrated reader/writer IC for 13.56MHz contactless communication. Its internal transmitter can drive a reader/writer antenna designed to communicate with ISO/IEC 14443A/MIFARE cards and transponders, without requiring additional active circuitry. The receiver module provides a robust and efficient implementation for demodulating and decoding signals from ISO/IEC 14443 A/MIFARE-compatible cards and transponders. The digital module handles complete ISO/IEC 14443A framing and error detection (parity and CRC).

This RFID module uses the MFRC522 as its controller chip and uses an I2C (Inter－Integrated Circuit) interface.

**(2) Specifications:**

Operating voltage: DC 3.3V-5V

Operating current: 13—100mA/DC 5V

Idle current: 10-13mA/DC 5V

Sleep current: \<80uA

Peak current: \<100mA

Operating frequency: 13.56MHz

Maximum power: 0.5W

Supported card types: mifare1 S50、mifare1 S70、mifare UltraLight、mifare Pro、mifare Desfire

Operating ambient temperature: -20—80℃ (Celsius)  
Storage ambient temperature: -40—85℃ (Celsius)  
Ambient relative humidity: 5%—95% relative humidity

Data transfer rate: up to 10Mbit/s

#### 12.3 Components

|![](media/esp32.png)|![](media/RFID-MFRC522.png)|![](media/servo.png)|![](media/3p.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|RFID-MFRC522 card reader module *1|180-degree servo *1|3P cable *1|
|![](media/lcd1.png)|![](media/button.png)|![](media/white-card.jpeg)|![](media/4p.png)|
|I2C LCD1602 module *1|Button *1|White card *1|4P cable *1| 
|![](media/4p1.png)|![](media/usb.png)|![Img](./media/blue-card.png)|  |
|4pin black/red/blue/green female-to-female jumper wires *1|USB cable *1|Key fob *1|  |

#### 12.4 Module Wiring Diagram

Control pins for the RFID-RC522 card reader module, button 1 at position ⑦ (left side) of the wooden house, door servo, and I2C 1602 LCD module:

|Button 1 at position ⑦ (left side) of the wooden house (S pin)|io4|
|-|-|
|Door servo (orange-yellow wire pin)|io13|
|RFID-MFRC522 card reader module (SDA pin)|SDA|
|RFID-MFRC522 card reader module (SCL pin)|SCL|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home setup has already been assembled. You do not need to disassemble and reassemble or reconnect the RFID-RC522 module, button, servo, and I2C 1602 LCD module. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt12.png)

#### 12.5 Experiment Code

Open the “Thonny” software, click “This PC” → “D:” → “MicroPython Materials” → “MicroPython_Code”. Then double-click “Project_12_rc522_RFID_door.py” with the left mouse button.

⚠️ <span style="color: rgb(255, 76, 65);">Important:</span> The white card value and blue key fob value may differ for different RFID-RC522 white cards and blue key fobs. Therefore, when you bring your own white card near the sensing area of the RFID-MFRC522 card reader module, read the corresponding white card value (Card UID) in the Shell window and replace the value in the code (⚠️ <span style="color: rgb(255, 76, 65);">**Reminder: First upload the sample code to the ESP32 mainboard. Bring the white card near the sensing area of the RFID-MFRC522 card reader module to read its value. The corresponding white card value will be displayed in the Shell window; replace the value in the code with that Card UID.**</span>).

![](media/card-value2.png)

```python
# Author : www.keyes-robot.com

from machine import Pin, PWM,I2C, Pin
import time
from mfrc522_i2c import mfrc522

pwm = PWM(Pin(13))  
pwm.freq(50)
button1 = Pin(4, Pin.IN, Pin.PULL_UP)
#i2c config
addr = 0x28
scl = 22
sda = 21
    
rc522 = mfrc522(scl, sda, addr)
rc522.PCD_Init()
rc522.ShowReaderDetails()  # Display detailed information about the PCD - MFRC522 card reader

data = 0
#Close the door
pwm.duty(25)  
time.sleep(1)

while True:
    if rc522.PICC_IsNewCardPresent():
        #print("Is new card present!")
        if rc522.PICC_ReadCardSerial() == True:
            print("Card UID:")
            #print(rc522.uid.uidByte[0 : rc522.uid.size])
            for i in rc522.uid.uidByte[0 : rc522.uid.size]:
                data = data + i
        print(data)
        if(data == 656):
            pwm.duty(120) 
            time.sleep(1)
            print("open") 
        else:
            print("error")
        data = 0
    btnVal1 = button1.value()
    if(btnVal1 == 0):
        pwm.duty(25)
        time.sleep(1)
        print("close")
    time.sleep(1)
```

#### 12.6 Experiment Results

Connect the wires according to the wiring diagram. Connect the ESP32 mainboard to the computer with a Micro USB data cable for power, and connect the external power supply. Then click the button ![](media/1305.png) to start running the sample code.

![](media/AB1.png)

After the sample code starts running, you will see the following: Bring the supplied white card close to (or touch) the sensing area of the RFID-MFRC522 card reader module, and the door will rotate open. The Shell window will display “open”. Press and hold button 1 at position ⑦ (left side) of the wooden house (for about 1s), and the door will rotate closed. The Shell window will display ”close”. Bring the other blue key fob close to (or touch) the sensing area of the RFID-MFRC522 card reader module, and the Shell window will display “error”.


![Img](../../media/image-12.gif)

Click ![](media/1311.png)“Stop/Start backend process” to exit the program.