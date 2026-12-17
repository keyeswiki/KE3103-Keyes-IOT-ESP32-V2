### Lesson 11: Temperature and Humidity Meter

#### 11.1 Project Introduction

![](media/xht11-1.png)

The XHT11 temperature and humidity sensor (fully compatible with the DHT11) is a combined temperature and humidity sensor with a calibrated digital signal output. Its accuracy is ±5%RH for humidity and ±2℃ for temperature; its ranges are 5-95%RH for humidity and -20~60℃ for temperature. The XHT11 uses dedicated digital module acquisition and temperature and humidity sensing technologies to ensure high reliability and excellent long-term stability. The XHT11 contains a resistive humidity-sensing element and an NTC temperature-sensing element, making it well suited to temperature and humidity measurements where high accuracy and real-time performance are not required.

The XHT11 has three pins: V, G, and S. Pin S is the data output pin and uses serial communication.

#### 11.2 Module Information

![](media/dht11-schematic-diagram.png)

|Operating voltage:|3.3V-5V（DC）|
|-|-|
|Maximum operating current:|50mA|
|Maximum power:|0.25W|
|Control interface:|Digital bidirectional single-wire bus|
|Temperature range:|0-50℃（±2℃）|
|Humidity range:|20-90%RH（±5%RH）|
|Operating temperature:|-25℃~+60℃|

**Single-wire bus format definition for the XHT11 temperature and humidity sensor:**

|Name|Single-wire bus format definition|
|-|-|
|Start signal|The microprocessor pulls the data bus (SDA) low for at least 18ms (no more than 30ms) to notify the sensor to prepare the data.|
|Response signal|The sensor pulls the data bus (SDA) low for 83µs, then high for 87µs to respond to the host's start signal.|
|Humidity|The high byte contains the integer part of the humidity value, and the low byte contains its fractional part.|
|Temperature|The high byte contains the integer part of the temperature value, and the low byte contains its fractional part. If Bit8 of the low byte is 1, the temperature is negative; otherwise, it is positive.|
|Checksum|Checksum = humidity high byte + humidity low byte + temperature high byte + temperature low byte|

**XHT11 temperature and humidity sensor data timing diagram:**

After the user host (MCU) sends a start signal, the XHT11
switches from low-power mode to high-speed mode. After the host's start signal ends, the XHT11
sends a response signal, outputs 40 bits of data, and triggers a measurement. The signal transmission is shown in the figure.

![](media/dht11-diagram.png)

#### 11.3 Experiment Components

|![](media/esp32.png)|![](media/xht11.png)|![](media/3p.png)|
|-|-|-|
|ESP32 Plus mainboard *1|XHT11 sensor *1|3P cable *1|
|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)|
|I2C LCD1602 module *1|4P cable *1|USB cable *1|

#### 11.4 Module Wiring Diagram

Control pins for the XHT11 temperature and humidity sensor and I2C 1602 LCD module:

|XHT11 temperature and humidity sensor (S pin)|io17|
|-|-|
|I2C 1602 LCD module (SDA pin)|SDA|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home setup has already been assembled. You do not need to take apart and reassemble or rewire the XHT11 temperature and humidity sensor and I2C 1602 LCD module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt11.png)

#### 11.5 Experiment Code

```c
/*  
 * Project: xht11 lcd
 * Description: Display XHT11 temperature and humidity on the LCD
 * IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C mylcd(0x27,16,2);
#include <dht11.h>

// Define pin constants
const int DHT11PIN = 17; // Temperature and humidity sensor pin
dht11 DHT11; // Initialize dht11

void setup() {
  Serial.begin(9600);//Start the serial monitor and set the baud rate to 9600
  mylcd.init();
  mylcd.backlight();
  mylcd.clear();
}

void loop() {
   //Define two temperature and humidity values
   int Temperature;
   int Humidity;
   //Get the data
   int chk = DHT11.read(DHT11PIN); 
   Temperature = DHT11.temperature;
   Humidity = DHT11.humidity;
   // Display the temperature at the corresponding position on the LCD
   mylcd.setCursor(0, 0);
   mylcd.print("Temp:");
   mylcd.setCursor(5, 0);
   mylcd.print(Temperature); 
   mylcd.setCursor(8, 0);
   mylcd.print("C");
   // Display the humidity at the corresponding position on the LCD
   mylcd.setCursor(0, 1);
   mylcd.print("Hum:");
   mylcd.setCursor(5, 1);
   mylcd.print(Humidity);
   mylcd.setCursor(8, 1);
   mylcd.print("%RH");
   delay(500);
}
```

#### 11.6 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully and the device is powered on, the LCD1602 displays the temperature as T = \*\* ℃ (the code uses C to represent ℃ because using ℃ directly in the code can cause garbled characters) and the humidity as H = \*\* %RH. Breathe a few times toward the temperature and humidity sensor, and you will see the readings rise.

![Img](../../media/image-11.gif)