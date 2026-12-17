/*  
 * Project: btn_6812
 * Description: Button controls SK6812; pressing the button switches the light color
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#define btn1 4    // Button 1 pin
#define btn2 32    // Button 2 pin

#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
 #include <avr/power.h> // Requires 16 MHz Adafruit Trinket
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

  strip.begin();           // Initialize NeoPixel strip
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

  // Change LED color according to button count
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

// Fill the strip with one color
void colorWipe(uint32_t color, int wait) 
{
  for(int i=0; i<strip.numPixels(); i++) 
  { 
    strip.setPixelColor(i, color); // Set pixel color
    strip.show();                  // Update strip
    delay(wait);                   // Pause
  }
}