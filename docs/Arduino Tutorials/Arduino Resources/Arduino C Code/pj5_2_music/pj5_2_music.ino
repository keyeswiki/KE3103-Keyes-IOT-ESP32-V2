/*  
 * Project: music
 * Description: Switch songs with a button
 * Compilation IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <musicESP32_home.h>   
music Music(25);  // Initialize the music player on GPIO25
#define btn1 4    // Button pin
int btn_count = 0; // Button press counter
boolean music_flag = 0; // Flag to trigger music playback

void setup() 
{
  Serial.begin(9600);
  pinMode(btn1, INPUT);
  // Available songs:
  // Music.tetris();
  // Music.birthday();
  // Music.Ode_to_Joy();
  // Music.christmas();
  // Music.star_war_tone();
}

void loop() 
{
  boolean btn1_val = digitalRead(btn1);
  
  if(btn1_val == 0) // Button pressed
  {
    delay(10);  // Debounce delay of 10ms
    
    if(btn1_val == 0) // Confirm the button is still pressed
    {
      boolean btn_state = 1;
      
      while(btn_state == 1) // Wait for the button to be released
      {
        boolean btn_val = digitalRead(btn1);
        
        if(btn_val == 1)  // Button released
        {
          music_flag = 1;
          btn_count++;    // Increment the button press counter
          Serial.println(btn_count);
          
          // Cycle through 1-3 count
          if(btn_count == 4)
          {
            btn_count = 1;
          }
          
          // Play different songs based on the number of presses
          switch(btn_count)
          {
            case 1: 
              if(music_flag == 1)
              {
                Music.Ode_to_Joy();
                music_flag=0;
              } 
              break;
              
            case 2: 
              if(music_flag == 1)
              {
                Music.christmas();
                music_flag=0;
              } 
              break;
              
            case 3: 
              if(music_flag == 1)
              {
                Music.tetris();
                music_flag=0;
              } 
              break;
          }
          
          btn_state = 0;  // Exit the wait loop
        }
      }
    }
  }
}