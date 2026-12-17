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
// I2C pins default to GPIO21 and GPIO22 on the ESP32
// 0x28 is the I2C address for SDA. If it doesn't match, check the address with your I2C device.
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
      if(btnVal == 0)  // If the door-close button is pressed (active-low)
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
  if(password == "17121741227")  // Card number is correct; open the door
  {
    mylcd.setCursor(0, 0);
    mylcd.clear();
    mylcd.print("open");
    myservo.write(180);
    delay(1000);
    password = "";
    btnFlag = 1;
  }
  else   // Card number is incorrect; display an error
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
  // Returning 0x00 or 0xFF may indicate a communication signal transmission failure
  if ((v == 0x00) || (v == 0xFF)) {
    Serial.println(F("WARNING: Communication failure, is the MFRC522 properly connected?"));
  }
}
