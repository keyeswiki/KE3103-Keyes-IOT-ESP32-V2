/*
 * Project: voice_control_sk6812_buzzer
 * Description: Use a smart voice module to control SK6812 LEDs and a buzzer, simulating a colorful smart-voice world
 * IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/

// Import the required libraries
#include <SoftwareSerial.h>
#include <BuzzerESP32.h> 
#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
 #include <avr/power.h> // Requires 16 MHz Adafruit Trinket
#endif

// Define pin constants
const int RX_PIN = 27;   // GPIO27 is RX
const int TX_PIN = 16;   // GPIO16 is TX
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
  if (mySerial.available()) { // Receive data from the voice control module peripheral
    int yuyin = mySerial.read(); // Assign the received peripheral data   
    switch(yuyin) { // Evaluate the received data
      case 11: birthday(); break;  // Received data 11: play music
      case 12: buzzer.playTone(0, 0); break;  // Received data 12: turn off the buzzer
      case 13: colorWipe(strip.Color(255, 0, 0), 50); break;  // Received data 13: turn on the red light   
      case 14: colorWipe(strip.Color(0, 0, 0), 50); break;   // Received data 14: turn off the red light
      case 15: colorWipe(strip.Color(0, 255, 0), 50); break; // Received data 15: turn on the green light
      case 16: colorWipe(strip.Color(0, 0, 0), 50); break;   // Received data 16: turn off the green light
      case 17: colorWipe(strip.Color(0, 0, 255), 50); break; // Received data 17: turn on the blue light
      case 18: colorWipe(strip.Color(0, 0, 0), 50); break;   // Received data 18: turn off the blue light
      case 36: theaterChaseRainbow(50); break; // Received data 36: turn on the rainbow lights with an enhanced rainbow chase effect
      case 37: colorWipe(strip.Color(0, 0, 0), 50); break;   // Received data 37: turn off the rainbow lights
      case 38: buzzer.playTone(784, 250);  break;   // Received data 37: turn on the buzzer
      case 39: buzzer.playTone(0, 0); break;   // Received data 37: turn off the buzzer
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

// Enhanced rainbow theater chase. Pass the delay between frames (in milliseconds).
void theaterChaseRainbow(int wait) {
  int firstPixelHue = 0;     // The first pixel starts red (hue 0)
  for(int a=0; a<30; a++) {  // Repeat 30 times...
    for(int b=0; b<3; b++) { // ‘b’ counts from 0 to 2...
      strip.clear();         // Set all pixels in RAM to 0 (off)
      // “c” counts from “b” to the end of the strip in increments of 3…
      for(int c=b; c<strip.numPixels(); c += 3) {
        // The hue of pixel ‘c’ is offset by an amount,
        // making the color wheel rotate once across the length of the strip (strip. numpixels（） steps; range 65536):
        int hue = firstPixelHue + c * 65536L / strip.numPixels();
        uint32_t color = strip.gamma32(strip.ColorHSV(hue)); // hue -> RGB
        strip.setPixelColor(c, color); // Set the value of pixel c to color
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