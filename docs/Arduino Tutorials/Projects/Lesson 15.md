### Lesson 15: A Voice-Controlled World of Lights

#### 15.1 Project Introduction

In the previous tutorials, you learned about the working principles and applications of the SK6812 module, smart voice module, and passive buzzer.

In this project, the smart voice module controls the SK6812 RGB LED module and passive buzzer, enabling voice control of colorful lights and buzzer sounds, as well as music playback.


#### 15.2 Experimental Components

|![](media/esp32.png)|![](media/SU-03T-1.png)|![](media/SK6812RGB.png)|![](media/4p.png)|
|-|-|-|-|
|ESP32 Plus board *1|Smart voice module *1|SK6812 RGB LED *1|4P cable *1 |
|![](media/buzzer.png)|![](media/3p.png)|![](media/usb.png)| |
|Passive buzzer module *1|3P cable *2|USB cable *1| |

#### 15.3 Module Wiring Diagram

Control pins for the smart voice module, passive buzzer, and SK6812 RGB LED module:

|SK6812 RGB LED (S pin)|io26|
|-|-|
|Passive buzzer (S pin)|io25|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|

⚠️ **Important: The smart home setup is already assembled. You do not need to disassemble and reassemble or rewire the smart voice module, passive buzzer, and SK6812 RGB LED module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt17.png)

#### 15.4 Experiment Code

```c++
/*
 * Project: voice_control_sk6812_buzzer
 * Description: Use the smart voice module to control the SK6812 and buzzer, creating a voice-controlled world of colorful lights
 * Compile IDE：ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/

// Include the required libraries
#include <SoftwareSerial.h>
#include <BuzzerESP32.h> 
#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
 #include <avr/power.h> // Required for 16 MHz Adafruit Trinket
#endif

// Define pin constants
const int RX_PIN = 27;   // GPIO27 is the RX pin
const int TX_PIN = 16;   // GPIO16 is the TX pin
const int LED_PIN = 26;  // NeoPixel data pin
const int LED_COUNT = 4; // Number of NeoPixels

BuzzerESP32 buzzer(25); // Initialize the buzzer on GPIO25

Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

SoftwareSerial mySerial(RX_PIN, TX_PIN); // Define software serial pins (RX, TX)

void setup() {
  Serial.begin(9600); // Hardware serial (communicates with the computer)
  mySerial.begin(9600); // Software serial (communicates with peripherals)

  #if defined(__AVR_ATtiny85__) && (F_CPU == 16000000)
    clock_prescale_set(clock_div_1);
  #endif

  strip.begin();           // Initialize the NeoPixel strip
  strip.show();            // Turn off all pixels
  strip.setBrightness(50); // Set brightness (maximum 255)
}

void loop() { 
  if (mySerial.available()) { // Receive data from the voice control module
    int yuyin = mySerial.read(); // Assign the received peripheral data to a variable   
    switch(yuyin) { // Check the value
      case 11: birthday(); break;  // Received value 11: play music
      case 12: buzzer.playTone(0, 0); break;  // Received value 12: turn off the buzzer
      case 13: colorWipe(strip.Color(255, 0, 0), 50); break;  // Received value 13: turn on the red light   
      case 14: colorWipe(strip.Color(0, 0, 0), 50); break;   // Received value 14: turn off the red light
      case 15: colorWipe(strip.Color(0, 255, 0), 50); break; // Received value 15: turn on the green light
      case 16: colorWipe(strip.Color(0, 0, 0), 50); break;   // Received value 16: turn off the green light
      case 17: colorWipe(strip.Color(0, 0, 255), 50); break; // Received value 17: turn on the blue light
      case 18: colorWipe(strip.Color(0, 0, 0), 50); break;   // Received value 18: turn off the blue light
      case 36: theaterChaseRainbow(50); break; // Received value 36: turn on the colorful lights with an enhanced rainbow theater chase effect
      case 37: colorWipe(strip.Color(0, 0, 0), 50); break;   // Received value 37: turn off the colorful lights
      case 38: buzzer.playTone(784, 250);  break;   // Received value 37: turn on the buzzer
      case 39: buzzer.playTone(0, 0); break;   // Received value 37: turn off the buzzer
    }
    mySerial.println(yuyin);
    Serial.println(yuyin);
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

// Rainbow-enhanced theater chase. Pass the delay between frames (in milliseconds).
void theaterChaseRainbow(int wait) {
  int firstPixelHue = 0;     // The first pixel starts red (hue 0)
  for(int a=0; a<30; a++) {  // Repeat 30 times...
    for(int b=0; b<3; b++) { // ‘b’ counts from 0 to 2...
      strip.clear();         // Set all pixels in RAM to 0 (off)
      // “c” counts from “b” to the end of the strip in increments of 3…
      for(int c=b; c<strip.numPixels(); c += 3) {
        // The hue of pixel ‘c’ is offset by a certain amount,
        // making the color wheel rotate once along the length of the strip (strip. numpixels（） steps; range 65536):
        int hue = firstPixelHue + c * 65536L / strip.numPixels();
        uint32_t color = strip.gamma32(strip.ColorHSV(hue)); // hue -> RGB
        strip.setPixelColor(c, color); // Set pixel c to color
      }
      strip.show();                // Update the strip with the new contents
      delay(wait);                 // Pause briefly
      firstPixelHue += 65536 / 90; // One color wheel cycle spans 90 frames
    }
  }
}

void birthday() {
  // Play the birthday melody - parameters are (frequency, duration)
  buzzer.playTone(294, 250);  // D4
  buzzer.playTone(440, 250);  // A4
  buzzer.playTone(392, 250);  // G4
  buzzer.playTone(532, 250);  // C5  
  buzzer.playTone(494, 250);  // B4
  buzzer.playTone(392, 250);  // G4
  buzzer.playTone(440, 250);  // A4
  buzzer.playTone(392, 250);  // G4
  buzzer.playTone(587, 250);  // D5
  buzzer.playTone(532, 250);  // C5  
  buzzer.playTone(392, 250);  // G4
  buzzer.playTone(784, 250);  // G5
  buzzer.playTone(659, 250);  // E5
  buzzer.playTone(532, 250);  // C5  
  buzzer.playTone(494, 250);  // B4
  buzzer.playTone(440, 250);  // A4
  buzzer.playTone(698, 250);  // F5
  buzzer.playTone(659, 250);  // E5
  buzzer.playTone(532, 250);  // C5  
  buzzer.playTone(587, 250);  // D5
  buzzer.playTone(532, 500);  // C5   - long duration
  buzzer.playTone(0, 0);      // Turn off the buzzer
}
```

#### 15.5 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the code. After the upload succeeds, use the smart voice module to control the passive buzzer and SK6812 RGB LED.

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake the module. The speaker will then play the response, “How can I help you?”;

After waking the smart voice module, say a command such as “Play music” into the microphone. The speaker will respond, “I’ll play music for you,” while the buzzer plays music;

Say a command such as “Stop music” into the microphone. The speaker will respond, “I’ve stopped the music for you,” while the buzzer stops playing;

Say a command such as “Turn on the red light” into the microphone. The speaker will respond, “I’ve turned on the red light for you,” and the SK6812 LED will light up red;

Say a command such as “Turn off the red light” into the microphone. The speaker will respond, “I’ve turned off the red light for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the green light” into the microphone. The speaker will respond, “I’ve turned on the green light for you,” and the SK6812 LED will light up green;

Say a command such as “Turn off the green light” into the microphone. The speaker will respond, “I’ve turned off the green light for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the blue light” into the microphone. The speaker will respond, “I’ve turned on the blue light for you,” and the SK6812 LED will light up blue;

Say a command such as “Turn off the blue light” into the microphone. The speaker will respond, “I’ve turned off the blue light for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the colorful lights” into the microphone. The speaker will respond, “I’ve turned on the colorful lights for you,” and the SK6812 LED will light up in multiple colors;

Say a command such as “Turn off the colorful lights” into the microphone. The speaker will respond, “I’ve turned off the colorful lights for you,” and the SK6812 LED will turn off;

Say a command such as “Turn on the buzzer” or “Start buzzing” into the microphone. The speaker will respond, “The buzzer is on,” and the buzzer will start buzzing;

Say a command such as “Turn off the buzzer” or “Stop buzzing” into the microphone. The speaker will respond, “The buzzer is off,” and the buzzer will stop buzzing.

![Img](../../media/image-15.gif)