/*  
 * Project: SK6812
 * Description: SK6812 emits multiple light colors
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
 #include <avr/power.h> // Requires 16 MHz Adafruit Trinket
#endif
// Which Arduino pin is connected to the NeoPixels?
//If using a Trinket or Gemma, we recommend changing this to 1:
#define LED_PIN    26
// How many NeoPixels are connected to the Arduino?
#define LED_COUNT 4
// Declare our NeoPixel strip object:
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  // These lines are specifically for the Adafruit Trinket 5V 16 MHz.
  // For any other board, this section can be removed (no effect):
#if defined(__AVR_ATtiny85__) && (F_CPU == 16000000)
  clock_prescale_set(clock_div_1);
#endif
  // End Trinket-specific code

  strip.begin();           // Initialize the NeoPixel strip object (REQUIRED)
  strip.show();            // Turn off all pixels as soon as possible
  strip.setBrightness(50); // Set brightness to 1/5 (max = 255)
}


// Loop() function — runs repeatedly as long as the board is powered on ---------------

void loop() {
  // Fill the strip with different colors...
  colorWipe(strip.Color(255,   0,   0), 50); // Red
  colorWipe(strip.Color(  0, 255,   0), 50); // Green
  colorWipe(strip.Color(  0,   0, 255), 50); // Blue

  // Create a theater-chase effect in different colors...
  theaterChase(strip.Color(127, 127, 127), 50); // White, half brightness
  theaterChase(strip.Color(127,   0,   0), 50); // Red, half brightness
  theaterChase(strip.Color( 0,   0, 127), 50); // Blue, half brightness

  rainbow(10);             // Flowing rainbow cycle along the entire strip
  theaterChaseRainbow(50); // Rainbow-enhanced theater chase
}


// Some animation effects we created ourselves -----------------

// Fill the strip pixel by pixel with a color. The strip is not cleared first; everything is overwritten pixel by pixel.
//Pass in color (as a 'packed' 32-bit value, which you can get by calling strip.Color(red, green, blue) as shown in the loop() function above,
//The delay between pixels (in milliseconds).
void colorWipe(uint32_t color, int wait) {
  for(int i=0; i<strip.numPixels(); i++) { // For each pixel in the strip...
    strip.setPixelColor(i, color);         //  Set the pixel color (RAM)
    strip.show();                          //  Update the strip to match
    delay(wait);                           //  Pause briefly
  }
}

// Theater-style chase lights. Pass in a color (a 32-bit value, such as strip.Color(r,g,b) mentioned above),
//The delay between frames (in milliseconds).
void theaterChase(uint32_t color, int wait) {
  for(int a=0; a<10; a++) {  // Repeat 10 times...
    for(int b=0; b<3; b++) { //  ‘b’ counts from 0 to 2...
      strip.clear();         //  Set all pixels in RAM to 0 (off)
      // ‘c’ counts from ‘b’ in steps of 3...
      for(int c=b; c<strip.numPixels(); c += 3) {
        strip.setPixelColor(c, color); // Set pixel c to color
      }
      strip.show(); // Update the strip with the new contents
      delay(wait);  // Pause briefly
    }
  }
}

// Rainbow cycles along the entire strip. Pass in the delay between frames (in milliseconds).
void rainbow(int wait) {
//The hue of the first pixel runs through 5 complete cycles of the color wheel.
//The color wheel has a range of 65536, but it wraps around, so we count only from 0 to 5*65536.
//Adding 256 to firstPixelHue each time means we will make 5*65536/256 = 1280 passes through this outer loop:
  for(long firstPixelHue = 0; firstPixelHue < 5*65536; firstPixelHue += 256) {
    for(int i=0; i<strip.numPixels(); i++) { // For each pixel in the strip...
      // Offset the pixel hue by an amount that makes one complete rotation of the color wheel (range 65536) span the length of the strip (strip. numpixels() steps):
      int pixelHue = firstPixelHue + (i * 65536L / strip.numPixels());
      // strip.ColorHSV() can accept 1 or 3 arguments: hue (0 to 65535), optionally followed by saturation and value (brightness) (each 0 to 255).
      // Here we use only the single-argument hue variable.
      // The result is passed through strip.gamma32() to provide more 'true-to-life' colors before assigning each pixel:
      strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
    }
    strip.show(); // Update the strip with the new contents
    delay(wait);  // Pause briefly
  }
}

// Rainbow-enhanced theater chase. Pass in the delay between frames (in milliseconds).
void theaterChaseRainbow(int wait) {
  int firstPixelHue = 0;     // The first pixel starts as red (hue 0)
  for(int a=0; a<30; a++) {  // Repeat 30 times...
    for(int b=0; b<3; b++) { //  ‘b’ counts from 0 to 2...
      strip.clear();         //  Set all pixels in RAM to 0 (off)
      // “c” counts from “b” in increments of 3 to the end of the strip…
      for(int c=b; c<strip.numPixels(); c += 3) {
        // The hue of pixel ‘c’ is offset by an amount,
        // that makes the color wheel rotate once (range 65536) along the length of the strip (strip. numpixels() steps):
        int hue   = firstPixelHue + c * 65536L / strip.numPixels();
        uint32_t color = strip.gamma32(strip.ColorHSV(hue)); // hue -> RGB
        strip.setPixelColor(c, color); // Set pixel c to color
      }
      strip.show();                // Update the strip with the new contents
      delay(wait);                 // Pause briefly
      firstPixelHue += 65536 / 90; // One full color-wheel cycle over 90 frames
    }
  }
}
