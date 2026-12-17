### Lesson 7: Ambient Light

#### 7.1 Project Introduction

The smart home's ambient light consists of four SK6812 RGB LEDs. RGB LEDs are simple light-emitting modules whose colors can be adjusted to create different lighting effects. They are widely used for decorative lighting and event setups in buildings, bridges, roads, gardens, courtyards, floors, and other settings, as well as for creating festive atmospheres during Christmas, Halloween, Valentine's Day, Easter, National Day, and other holidays. In this experiment, we will create various lighting effects.

#### 7.2 Module Information

**SK6812RGB:** As shown in the schematic, these four RGB LEDs are connected in series. When the voltage and current are sufficient, hundreds of RGB LEDs can be connected and controlled individually using a single signal wire, with each LED displaying any color. Each RGB LED is an independent pixel, and each pixel is composed of the three primary colors R, G, and B. It supports 256 brightness levels and can display 16,777,216 colors for full-color output. Each pixel also contains an intelligent digital interface, a data latch, and signal-shaping and amplification drive circuitry. The built-in signal-shaping circuit effectively ensures consistent color across the pixels.

The data protocol uses single-wire, return-to-zero communication. After a pixel is powered on and reset, its S terminal receives data sent by the controller. The first 24 bits of data are extracted by the first pixel and sent to its internal data latch. The 6812RGB communication protocol and driver have already been encapsulated at a low level, so we can use them simply by calling the function interface. The LEDs are easy to use and offer low-voltage operation, energy efficiency, high brightness, a wide viewing angle, good consistency, ultra-low power consumption, and a long service life.

![](media/rgb1.png)

#### 7.3 Components

|![](media/esp32.png)|![](media/button.png)|![](media/SK6812RGB.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus mainboard *1|button *2|SK6812RGB light *1|3P cable *3|USB cable *1|

#### 7.4 Module Wiring Diagram

Button 1 at position ⑦ (left side) of the wooden house, button 2 at position ⑨ (right side), and the control pin of the SK6812RGB light module:

|SK6812RGB light (S pin)|io26|
|-|-|
|Button 1 at position ⑦ (left side) of the wooden house (S pin)|io4|
|Button 2 at position ⑨ (right side) of the wooden house (S pin)|io32|

⚠️ **Important: The smart home is already assembled. You do not need to remove and reassemble or reconnect the LED module. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt7.png)

#### 7.5 SK6812 Control Experiment Code 1 

Control the SK6812 to display various lighting effects

```c
/*  
 * Project: SK6812
 * Description: SK6812 displays multiple light colors
 * IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
  #include <avr/power.h> // Required for 16 MHz Adafruit Trinket
#endif
// Which Arduino pin is connected to the NeoPixels?
// If using a Trinket or Gemma, we recommend changing this to 1:
#define LED_PIN    26
// How many NeoPixels are connected to the Arduino?
#define LED_COUNT 4
// Declare our NeoPixel strip object:
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  // These lines are specifically for Adafruit Trinket 5V 16 MHz.
  // For any other board, this section can be removed (it has no effect):
#if defined(__AVR_ATtiny85__) && (F_CPU == 16000000)
  clock_prescale_set(clock_div_1);
#endif
  // End of Trinket-specific code

  strip.begin();           // Initialize the NeoPixel strip object (REQUIRED)
  strip.show();            // Turn off all pixels as soon as possible
  strip.setBrightness(50); // Set brightness to 1/5 (max = 255)
}


// Loop() function — repeats as long as the board is powered on ---------------

void loop() {
  // Fill the length of the strip with different colors...
  colorWipe(strip.Color(255,   0,   0), 50); // Red
  colorWipe(strip.Color(  0, 255,   0), 50); // Green
  colorWipe(strip.Color(  0,   0, 255), 50); // Blue

  // Create a theater marquee effect in different colors...
  theaterChase(strip.Color(127, 127, 127), 50); // White, half brightness
  theaterChase(strip.Color(127,   0,   0), 50); // Red, half brightness
  theaterChase(strip.Color( 0,   0, 127), 50); // Blue, half brightness

  rainbow(10);             // Cycle a flowing rainbow along the entire strip
  theaterChaseRainbow(50); // Rainbow-enhanced theater chase
}


// Some animation effects we created -----------------

// Fill the strip pixels one at a time with a color. The strip is not cleared first; each pixel is overwritten.
// Pass in color (as a 'packed' 32-bit value, which you can get by calling strip.Color(red, green, blue), as shown in the loop() function above),
// and the delay between pixels (in milliseconds).
void colorWipe(uint32_t color, int wait) {
  for(int i=0; i<strip.numPixels(); i++) { // For each pixel in the strip...
    strip.setPixelColor(i, color);         //  Set the pixel color (RAM)
    strip.show();                          //  Update the strip to match
    delay(wait);                           //  Pause briefly
  }
}

// Theater-style chase lights. Pass in a color (a 32-bit value, such as strip.Color(r,g,b) mentioned above),
// and the delay between frames (in milliseconds).
void theaterChase(uint32_t color, int wait) {
  for(int a=0; a<10; a++) {  // Repeat 10 times...
    for(int b=0; b<3; b++) { //  'b' counts from 0 to 2...
      strip.clear();         //  Set all pixels in RAM to 0 (off)
      // 'c' counts from 'b' to the end in steps of 3...
      for(int c=b; c<strip.numPixels(); c += 3) {
        strip.setPixelColor(c, color); // Set pixel c to color
      }
      strip.show(); // Update the strip with the new contents
      delay(wait);  // Pause briefly
    }
  }
}

// Cycle a rainbow along the entire strip. Pass in the delay between frames (in milliseconds).
void rainbow(int wait) {
// The hue of the first pixel runs through five complete cycles of the color wheel.
// The color wheel has a range of 65536, but we can wrap it, so we count only from 0 to 5*65536.
// Adding 256 to firstPixelHue each time means 5*65536/256 = 1280 iterations of this outer loop:
  for(long firstPixelHue = 0; firstPixelHue < 5*65536; firstPixelHue += 256) {
    for(int i=0; i<strip.numPixels(); i++) { // For each pixel in the strip...
      // Offset each pixel's hue so that one full rotation of the color wheel (range 65536) runs along the length of the strip (strip. numpixels() steps):
      int pixelHue = firstPixelHue + (i * 65536L / strip.numPixels());
      // strip.ColorHSV() accepts either 1 or 3 arguments: hue (0 to 65535), with optional saturation and value (brightness) arguments (each 0 to 255).
      // Here we use only the single-argument hue variable.
      // Pass the result through strip.gamma32() to provide more 'realistic' colors before assigning them to each pixel:
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
    }
    strip.show(); // Update the strip with the new contents
    delay(wait);  // Pause briefly
  }
}

// Rainbow-enhanced theater marquee. Pass in the delay between frames (in milliseconds).
void theaterChaseRainbow(int wait) {
  int firstPixelHue = 0;     // The first pixel starts red (hue 0)
  for(int a=0; a<30; a++) {  // Repeat 30 times...
    for(int b=0; b<3; b++) { //  'b' counts from 0 to 2...
      strip.clear();         //  Set all pixels in RAM to 0 (off)
      // 'c' counts from 'b' to the end of the strip in steps of 3...
      for(int c=b; c<strip.numPixels(); c += 3) {
        // Offset the hue of pixel 'c' by a certain amount,
        // so the color wheel (range 65536) makes one full rotation along the length of the strip (strip. numpixels() steps):
        int hue   = firstPixelHue + c * 65536L / strip.numPixels();
        uint32_t color = strip.gamma32(strip.ColorHSV(hue)); // hue -> RGB
        strip.setPixelColor(c, color); // Set pixel c to color
      }
      strip.show();                // Update the strip with the new contents
      delay(wait);                 // Pause briefly
      firstPixelHue += 65536 / 90; // One color wheel cycle spans 90 frames
    }
  }
}
```

#### 7.6 Experiment Results 1

Connect the wires according to the wiring diagram, connect the external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully, the smart home's ambient light displays various colors and lighting effects.

![](media/image-07.gif)

#### 7.7 Button-Controlled Light Color Switching Experiment Code 2

Use the two buttons to switch the ambient light color left and right.

```c
/*  
 * Project: btn_sk6812
 * Description: Buttons control the SK6812; buttons switch light colors
 * IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#define btn1 4    // Button 1 pin
#define btn2 32    // Button 2 pin

#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
  #include <avr/power.h> // Required for 16 MHz Adafruit Trinket
#endif

#define LED_PIN    26    // NeoPixel data pin
#define LED_COUNT 4      // Number of NeoPixels
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

int btn_count = 0; // Button counter

void setup() 
{
  Serial.begin(9600);
  pinMode(btn1, INPUT);
  pinMode(btn2, INPUT);
  
  #if defined(__AVR_ATtiny85__) && (F_CPU == 16000000)
    clock_prescale_set(clock_div_1);
  #endif

  strip.begin();           // Initialize the NeoPixel strip
  strip.show();            // Turn off all pixels
  strip.setBrightness(50); // Set brightness (maximum 255)
}

void loop() 
{
  boolean btn1_val = digitalRead(btn1);
  boolean btn2_val = digitalRead(btn2);
  
  // Button 1 (decrement) handling
  if(btn1_val == 0) // Button pressed
  {
    delay(10);  // Debounce delay
    if(btn1_val == 0) // Confirm button press
    {
      boolean btn_state = 1;
      while(btn_state == 1) // Wait for button release
      {
        boolean btn_val = digitalRead(btn1);
        if(btn_val == 1)  // Button released
        {
          btn_count--;    // Decrement counter
          if(btn_count <= 0) // Minimum limit
          {
            btn_count = 0;
          }
          Serial.println(btn_count);
          btn_state = 0;  // Exit loop
        }
      }
    }
  }
    
  // Button 2 (increment) handling
  if(btn2_val == 0) // Button pressed
  {
    delay(10);  // Debounce delay
    if(btn2_val == 0) // Confirm button press
    {
      boolean btn_state2 = 1;
      while(btn_state2 == 1) // Wait for button release
      {
        boolean btn2_val = digitalRead(btn2);
        if(btn2_val == 1)  // Button released
        {
          btn_count++;    // Increment counter
          if(btn_count >= 6) // Maximum limit
          {
            btn_count = 6;
          }
          Serial.println(btn_count);
          btn_state2 = 0;  // Exit loop
        }
      }
    }
  }

  // Change the LED color according to the button count
  switch(btn_count)
  {
    case 0: colorWipe(strip.Color(0,   0,   0), 50); break;    // Off
    case 1: colorWipe(strip.Color(255,  0,   0), 50); break;   // Red
    case 2: colorWipe(strip.Color(0,   255,   0), 50); break;  // Green
    case 3: colorWipe(strip.Color(0,   0,   255), 50); break;  // Blue
    case 4: colorWipe(strip.Color(255, 255,   0), 50); break;  // Yellow
    case 5: colorWipe(strip.Color(255, 0,   255), 50); break;  // Magenta
    case 6: colorWipe(strip.Color(255, 255, 255), 50); break;  // White
  }
}

// Fill the light strip with one color
void colorWipe(uint32_t color, int wait) 
{
  for(int i=0; i<strip.numPixels(); i++) 
  { 
    strip.setPixelColor(i, color); // Set the pixel color
    strip.show();                  // Update the light strip
    delay(wait);                   // Pause
  }
}
```

#### 7.8 Experiment Results 2

Connect the wires according to the wiring diagram, connect the external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully, power on the board and press button 2 at position ⑨ (right side) of the wooden house. The SK6812RGB module will light up red, green, blue, yellow, magenta, and white in sequence. Press button 1 at position ⑦ (left side) of the wooden house to cycle the SK6812RGB module through magenta, yellow, blue, green, red, and off. Use buttons 1 at position ⑦ (left side) and 2 at position ⑨ (right side) of the wooden house to switch the ambient light color.

![Img](../../media/image-07-1.gif)
