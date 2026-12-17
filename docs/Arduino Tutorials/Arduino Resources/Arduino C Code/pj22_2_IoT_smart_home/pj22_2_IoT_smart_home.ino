/*  
 * Project: IoT_smart_home
 * Description: Control a smart home with a mobile app
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <Arduino.h>
#ifdef ESP32
#include <WiFi.h>
#elif defined(ESP8266)
#include <ESP8266WiFi.h>
#endif

#include <Wire.h>
#include <Adafruit_NeoPixel.h>
#define LED_PIN   26
#define LED_COUNT 4     // Number of additional pixels
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

// Define variables for the detected values
String request;
const char* ssid = "ChinaNet-2.4G-0DF0";  // Enter your own WiFi name
const char* pwd = "ChinaNet@233";  // Enter your own WiFi password
WiFiServer server(80);  //Initialize WiFi service

#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2);

#include <dht11.h>
#define DHT11PIN 17
dht11 DHT11; // Initialize dht11

#include <BuzzerESP32.h>
#define buzzer_pin 25
BuzzerESP32 buzzer(buzzer_pin);   // GPIO25

#define waterPin 34
#define fanPin1 19
#define fanPin2 18
#define led_y 12           // Yellow LED pin definition
#define gasPin 23
#define pyroelectric 14

// Servo channels
int channel_PWM1 = 13;
int channel_PWM2 = 10;
int freq_PWM = 50; 
int resolution_PWM = 10;
const int PWM_Pin1 = 5;
const int PWM_Pin2 = 13;

String dataBuffer = "4095,0,0,32,65";

int Rainwater, gas, pir, t, h;  //Define variables
unsigned long prevTask = 0;

void setup() {
  Serial.begin(9600);
  //Connect to WiFi
  WiFi.begin(ssid, pwd);
  //Check whether connected
  Serial.println("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  delay(1000);
  //The serial monitor will display the wireless network name and IP address
  Serial.println("Connected to WiFi");
  Serial.print("WiFi NAME:");
  Serial.println(ssid);
  Serial.print("IP:");
  Serial.println(WiFi.localIP());

  //Initialize LCD
  lcd.init();
  //Turn on LCD backlight
  lcd.backlight();
  //lcd.noBacklight();
  lcd.clear();
  //Set cursor position
  lcd.setCursor(0, 0);
  //Print to LCD
  lcd.print("IP:");
  //Set cursor position
  lcd.setCursor(0, 1);
  //Print to LCD
  lcd.print(WiFi.localIP());

  pinMode(led_y, OUTPUT);
  pinMode(fanPin1, OUTPUT);
  pinMode(fanPin2, OUTPUT);
  pinMode(waterPin, INPUT);

  buzzer.setTimbre(30);    // Set timbre
  buzzer.playTone(0,0);   // Turn off buzzer

  pinMode(gasPin, INPUT);
  pinMode(pyroelectric, INPUT);

  ledcAttach(PWM_Pin1, freq_PWM, resolution_PWM);
  ledcAttachChannel(PWM_Pin1, freq_PWM, resolution_PWM, channel_PWM1);
  ledcAttach(PWM_Pin2, freq_PWM, resolution_PWM);
  ledcAttachChannel(PWM_Pin2, freq_PWM, resolution_PWM, channel_PWM2);
  ledcWrite(PWM_Pin1, 25);
  delay(1000);
  ledcWrite(PWM_Pin2, 25);
  delay(1000);
  //Start the service
  server.begin();
}

void loop() {
  //Check whether the client is connected to the network server
  //When a client connects to the server, the “server.available（）” function returns a WiFiClient object for communicating with the client.
  WiFiClient client = server.available();
  if (client) {
    Serial.println("New client connected");
    while (client.connected()) {
      //Determine whether the server has sent data
      if (client.available()) {
        request = client.readStringUntil('s');
        Serial.print("Received message: ");
        Serial.println(request);
      }
      //Get all sensor data
      getSensorsData();
      //Put all data into the “data buffer”
      dataBuffer = "";
      dataBuffer += String(Rainwater);
      dataBuffer += ",";
      dataBuffer += String(gas);
      dataBuffer += ",";
      dataBuffer += String(pir);
      dataBuffer += ",";
      dataBuffer += String(t);
      dataBuffer += ",";
      dataBuffer += String(h);
      //Send data to the server, then transmit it to the app.
      if (millis() - prevTask >= 1000) {  // Execute once per second
        prevTask = millis();
        client.print(dataBuffer);
      }

      delay(500);

      //LED
      if (request == "a") {
        digitalWrite(led_y, HIGH);
      } else if (request == "A") {
        digitalWrite(led_y, LOW);
      }

      //Window servo
      if (request == "b") {
        ledcWrite(PWM_Pin1, 80); //A 2.5ms HIGH pulse in a 20ms period is approximately 2.5/20*1024; the servo rotates to the specified angle.
        delay(1000);
      } else if (request == "B") {
        ledcWrite(PWM_Pin1, 25);  //A 0.5ms HIGH pulse in a 20ms period is approximately 0.5/20*1024; the servo rotates to the specified angle.
        delay(1000);
      }

      //Buzzer plays music
      if (request == "c") {
        birthday();
        buzzer.playTone(0,0);
      } else if (request == "C") {
        buzzer.playTone(0,0);
      }

      //Buzzer sounds
      if (request == "d") {
        buzzer.playTone(392,250);
      } else if (request == "D") {
        buzzer.playTone(0,0);
      }

      //Door servo
      if (request == "e") {
        ledcWrite(PWM_Pin2, 120);
        delay(1000);
      } else if (request == "E") {
        ledcWrite(PWM_Pin2, 25);
        delay(1000);
      }
 
      //Fan
      if (request == "f") {
        digitalWrite(fanPin2, LOW); //pwm = 0
        analogWrite(fanPin1, 100); //LEDC channel 5 is bound to the specified left motor output; PWM value is 100.
      } else if (request == "F") {
        digitalWrite(fanPin2, LOW); //pwm = 0
        analogWrite(fanPin1, 0); //LEDC channel 5 is bound to the specified left motor output; PWM value is 0.
      }

      //Turn the red light of SK6812RGB on and off
      if (request == "g") {
        colorWipe(strip.Color(255,   0,   0), 50);
      } else if (request == "G") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }
 
      //Turn the orange light of SK6812RGB on and off
      if (request == "h") {
        colorWipe(strip.Color(200,   100,   0), 50);
      } else if (request == "H") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }
 
      //Turn the yellow light of SK6812RGB on and off
      if (request == "i") {
        colorWipe(strip.Color(200,   200,   0), 50);
      } else if (request == "I") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }

      //Turn the green light of SK6812RGB on and off
      if (request == "j") {
        colorWipe(strip.Color(0,   255,   0), 50);
      } else if (request == "J") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }
 
      //Turn the cyan light of SK6812RGB on and off
      if (request == "k") {
        colorWipe(strip.Color(0,   100,   255), 50);
      } else if (request == "K") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }

      //Turn the blue light of SK6812RGB on and off
      if (request == "l") {
        colorWipe(strip.Color(0,   0,   255), 50);
      } else if (request == "L") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }
 
      //Turn the purple light of SK6812RGB on and off
      if (request == "m") {
        colorWipe(strip.Color(100,   0,   255), 50);
      } else if (request == "M") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }

      //Turn the white light of SK6812RGB on and off
      if (request == "n") {
        colorWipe(strip.Color(255,   255,   255), 50);
      } else if (request == "N") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }

      //SK6812RGB-sfx1
      if (request == "o") {
        rainbow(10);
      } else if (request == "O") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }

      //SK6812RGB-sfx2
      if (request == "p") {
        theaterChaseRainbow(50);
      } else if (request == "P") {
        colorWipe(strip.Color(0,   0,   0), 50);
      }
      request = "";
    }
    Serial.println("Client disconnected");
  }
}

void getSensorsData() { 
   //Get data
   int chk = DHT11.read(DHT11PIN); 
   t = DHT11.temperature;
   h = DHT11.humidity;
      
   //Raindrop sensor
   Rainwater = analogRead(waterPin); //Read the raindrop sensor's analog value and assign it to the Rainwater variable

   //Gas sensor
   gas = digitalRead(gasPin); //Read the gas sensor's analog value and assign it to the gas variable

   //Passive infrared sensor
   pir = digitalRead(pyroelectric); //Read the passive infrared sensor's analog value and assign it to the gas variable
}

//Convert data to percentages
String dataHandle(int data) {
  // Convert the analog value to a percentage
  int percentage = (data / 4095.0) * 100;
  // If the converted percentage is greater than 100, output 10.
  percentage = percentage > 100 ? 100 : percentage;
  // Six characters are used to store the hexadecimal string, one of which is the terminator
  char hexString[3];
  // Convert the hexadecimal value to a 6-digit hexadecimal string and prepend zeros: 0 becomes 00, 1 becomes 01…
  sprintf(hexString, "%02X", percentage);

  return hexString;
}

void birthday()
{
  buzzer.playTone(294,250);  //Parameters: frequency, delay, etc.
  buzzer.playTone(440,250);
  buzzer.playTone(392,250);
  buzzer.playTone(532,250);
  buzzer.playTone(494,250);
  buzzer.playTone(392,250);
  buzzer.playTone(440,250);
  buzzer.playTone(392,250);
  buzzer.playTone(587,250);
  buzzer.playTone(532,250);
  buzzer.playTone(392,250);
  buzzer.playTone(784,250);
  buzzer.playTone(659,250);
  buzzer.playTone(532,250);
  buzzer.playTone(494,250);
  buzzer.playTone(440,250);
  buzzer.playTone(698,250);
  buzzer.playTone(659,250);
  buzzer.playTone(532,250);
  buzzer.playTone(587,250);
  buzzer.playTone(532,500);
  buzzer.playTone(0,0);  //Off
}

void colorWipe(uint32_t color, int wait) {
  for(int i=0; i<strip.numPixels(); i++) { // For each pixel in the strip...
    strip.setPixelColor(i, color);         // Set the pixel color (RAM)
    strip.show();                          // Update the strip to match
    delay(wait);                           // Delay
  }
}

// Rainbow cycles across the entire strip. Delay between frames, in milliseconds.
void rainbow(int wait) {
  for(long firstPixelHue = 0; firstPixelHue < 5*65536; firstPixelHue += 256) {
    for(int i=0; i<strip.numPixels(); i++) { // For each pixel in the strip...
      int pixelHue = firstPixelHue + (i * 65536L / strip.numPixels());
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
    }
    strip.show(); // Update the strip contents
    delay(wait);  // Delay
  }
}

// Rainbow-enhanced Marquise-style. Delay between frames, in milliseconds
void theaterChaseRainbow(int wait) {
  int firstPixelHue = 0;     // The first pixel starts at red (hue 0).
  for(int a=0; a<30; a++) {  // Repeat 30 times...
    for(int b=0; b<3; b++) { // ‘b’ counts from 0 to 2…
      strip.clear();         // Set all pixels in RAM to 0 (off)
      // “c” starts at “b” and increments by 3…
      for(int c=b; c<strip.numPixels(); c += 3) {
        int      hue   = firstPixelHue + c * 65536L / strip.numPixels();
        uint32_t color = strip.gamma32(strip.ColorHSV(hue)); // color -> RGB
        strip.setPixelColor(c, color); // Set the value of pixel c to color
      }
      strip.show();                // Update the strip contents
      delay(wait);                 // Delay
      firstPixelHue += 65536 / 90; // One color-wheel cycle spans 90 frames
    }
  }
}
