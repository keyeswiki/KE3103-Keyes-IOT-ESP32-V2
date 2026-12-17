### Lesson 5: Playing Music

#### 5.1 Project Introduction

In this experiment, a passive buzzer plays music. The passive buzzer uses PWM (pulse-width modulation) pulses to adjust the pitch,

PWM is commonly used to adjust the brightness of LEDs, the frequency of a passive buzzer, or the rotational speed of a motor. This also makes it easy to control the speed of a motor-driven vehicle. The benefits of PWM are especially apparent when building Arduino robots.

For music, the notes must be in tune and the rhythm must be right. The duration of each note is its beat. We can set the beat using delays. For example: 1 beat = 1 second, or 1000 milliseconds; 1/2 beat = 0.5 seconds, or 500 milliseconds; 1/4 beat = 0.25 seconds, or 250 milliseconds; 1/8 beat = 0.125 seconds, or 125 milliseconds…. Try combining different pitches and beats to see how the results differ.

#### 5.2 Module Specifications

![](media/buzzer-schematic-diagram.png)

Operating voltage: 3.3-5V (DC)

Current: 50MA

Operating temperature: -10°C to +50°C

Dimensions: 31.6mmx23.7mm

Interface: 3PIN connector

Input signal: Digital signal (square wave)

#### 5.3 Component Information 

Passive buzzer: It has no built-in oscillator circuit. To control it, input square waves of different frequencies to the positive terminal and connect the negative terminal to ground. This makes the speaker amplifier component produce sounds at different frequencies.

#### 5.4 Components

|![](media/esp32.png)|![](media/buzzer.png)|![](media/button.png)|![](media/3p.png)|![](media/usb.png)|
|-|-|-|-|-|
|ESP32 Plus mainboard *1|Passive buzzer module *1|Button *1|3P cable *2|USB cable *1|

#### 5.5 Module Wiring Diagram

Control pins for button 1 and the passive buzzer at position ⑦ in the wooden house (left side):

|Button 1 at position ⑦ in the wooden house (left side) (S pin)|io4|
|-|-|
|Passive buzzer (S pin)|io25|

⚠️ **Important: The smart home is already assembled. Do not remove and reassemble or rewire the button module and passive buzzer. The wiring diagram is provided here again for your convenience when writing code!**

![](media/pjt5.png)

#### 5.6 Experiment Code 1: Playing “Happy Birthday”

```c
/*  
 * Project: buzzer
 * Description: Buzzer plays music
 * Compile IDE: ARDUINO IDE
 * Author: http//www.keyes-robot.com
*/
#include <BuzzerESP32.h>

BuzzerESP32 buzzer(25); // Initialize the buzzer on GPIO25

void setup() 
{
  buzzer.setTimbre(30); // Set the timbre (sound quality)
  birthday();          // Play the “Happy Birthday” melody
}

void loop() 
{
  // Empty loop; the melody plays only once at startup
}

void birthday() 
{
  // Play the “Happy Birthday” melody - parameters: (frequency, duration)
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

#### 5.7 Experiment Results 1

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 controller board. After the example code uploads successfully, you will hear the passive buzzer play “Happy Birthday” once.

#### 5.8 Code Flowchart

![](media/project05.png)

#### 5.9 Experiment Code 2: Music Box 

Build a music box that lets you switch songs using button 1 at position ⑦ in the wooden house (left side).

```c
/*  
 * Project: music
 * Description: Switch songs with a button
 * Compile IDE: ARDUINO IDE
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
    delay(10);  // Debounce delay: 10ms
    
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
          
          // Play a different song depending on the number of presses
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
```

#### 5.10 Experiment Results 2

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button ![](media/cou0.png) to upload the example code to the ESP32 controller board. After the example code uploads successfully, press button 1 at position ⑦ in the wooden house (left side) once to play Ode_to_Joy. After it finishes, press button 1 again to play christmas. After that finishes, press button 1 again to play tetris.

![Img](../../media/image-05.gif)
