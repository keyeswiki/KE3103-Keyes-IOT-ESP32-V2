#include"musicESP32.h"
#include"array.h"

///////////////////////////////////////Tetris/////////////////////////////////
//Number of beats; change this to make the song slower or faster
int tempo=144; 
// sizeof gives the number of bytes; each int value consists of two bytes (16 bits)
//Each note has two values (pitch and duration), so each note uses four bytes
int notes=sizeof(melody)/sizeof(melody[0])/2;    //The number of notes is 99
//Calculate the total duration of the notes (60 seconds/beat)*4 beats  //A quarter note lasts 144, meaning a tempo of 144 beats per minute
int wholenote = (60000 * 4) / tempo;
int divider = 0, noteDuration = 0;
///////////////////////////////////////End of Tetris/////////////////////////////////

////////////////////////////////////Ode_to_Joy/////////////////////////////////////
int length=sizeof(tune)/sizeof(tune[0]);
//////////////////////////////////Ode_to_Joy end///////////////////////////////////

////////////////////////////////////Christmas song///////////////////////////////////////////
//Define the buzzer pin and note-duration variable
int length_christmas = sizeof(tune_christmas)/sizeof(tune_christmas[0]);
//////////////////////////////////Christmas song end/////////////////////////////////////////

music::music(char pin)
{
  buzzer_pin = pin;
}

void music::birthday(void)
{
  tone(buzzer_pin,294,250,0);
  tone(buzzer_pin,440,250,0);
  tone(buzzer_pin,392,250,0);
  tone(buzzer_pin,532,250,0);
  tone(buzzer_pin,494,250,0);
  tone(buzzer_pin,392,250,0);
  tone(buzzer_pin,440,250,0);
  tone(buzzer_pin,392,250,0);
  tone(buzzer_pin,587,250,0);
  tone(buzzer_pin,532,250,0);
  tone(buzzer_pin,392,250,0);
  tone(buzzer_pin,784,250,0);
  tone(buzzer_pin,659,250,0);
  tone(buzzer_pin,532,250,0);
  tone(buzzer_pin,494,250,0);
  tone(buzzer_pin,440,250,0);
  tone(buzzer_pin,698,250,0);
  tone(buzzer_pin,659,250,0);
  tone(buzzer_pin,532,250,0);
  tone(buzzer_pin,587,250,0);
  tone(buzzer_pin,532,500,0);
  noTone(buzzer_pin,0);
}

/////////////////////////////////////////////
void music::star_war_tone(void)
{
  //Play first section
  firstSection();
 
  //Play second section
  secondSection();
 
  //Variant 1
  beep(NOTE_F4, 250);  
  beep(NOTE_GS4, 500);  
  beep(NOTE_F4, 350);  
  beep(NOTE_A4, 125);
  beep(NOTE_C5, 500);
  beep(NOTE_A4, 375);  
  beep(NOTE_C5, 125);
  beep(NOTE_E5, 650);
 
  delay(500);
 
  //Repeat second section
  secondSection();
 
  //Variant 2
  beep(NOTE_F4, 250);  
  beep(NOTE_GS4, 500);  
  beep(NOTE_F4, 375);  
  beep(NOTE_C5, 125);
  beep(NOTE_A4, 500);  
  beep(NOTE_F4, 375);
  beep(NOTE_C5, 125);
  beep(NOTE_A4, 650);  
 
  delay(650);
}
/////////////////////////////////////////////
void music::firstSection(void)
{
  beep(NOTE_A4, 500);
  beep(NOTE_A4, 500);    
  beep(NOTE_A4, 500);
  beep(NOTE_F4, 350);
  beep(NOTE_C5, 150);
  beep(NOTE_A4, 500);
  beep(NOTE_F4, 350);
  beep(NOTE_C5, 150);
  beep(NOTE_A4, 650);
 
  delay(500);
 
  beep(NOTE_E5, 500);
  beep(NOTE_E5, 500);
  beep(NOTE_E5, 500);  
  beep(NOTE_F5, 350);
  beep(NOTE_C5, 150);
  beep(NOTE_GS4, 500);
  beep(NOTE_F4, 350);
  beep(NOTE_C5, 150);
  beep(NOTE_A4, 650);
 
  delay(500);
}
/////////////////////////////////////////////
void music::secondSection(void)
{
  beep(NOTE_A5, 500);
  beep(NOTE_A4, 300);
  beep(NOTE_A4, 150);
  beep(NOTE_A5, 500);
  beep(NOTE_GS5, 325);
  beep(NOTE_G5, 175);
  beep(NOTE_FS5, 125);
  beep(NOTE_F5, 125);    
  beep(NOTE_FS5, 250);
 
  delay(325);
 
  beep(NOTE_AE4, 250);
  beep(NOTE_DS5, 500);
  beep(NOTE_D5, 325);  
  beep(NOTE_CS5, 175);  
  beep(NOTE_C5, 125);  
  beep(NOTE_AS4, 125);  
  beep(NOTE_C5, 250);  
 
  delay(350);
}
/////////////////////////////////////////////
void music::beep(int note, int duration)
{
  //Play tone on buzzerPin
  tone(buzzer_pin, note, duration,0);
 
  //Play different LED depending on value of 'counter'

  delay(duration);

 
  //Stop tone on buzzerPin
  noTone(buzzer_pin,0);
 
  delay(50);
}

/////////////////////////////////////////////
void music::tetris(void)    //Tetris tune
{
  //Note: this array contains twice the number of notes (notes + durations)
  for (int thisNote = 0; thisNote < notes * 2; thisNote = thisNote + 2) 
  {
    //Calculate the duration of each note
    divider = melody[thisNote + 1];
    if (divider > 0) 
    {
      noteDuration = (wholenote) / divider;
    }
    else if (divider < 0) 
    {
      //A negative value indicates a dotted note
      noteDuration = (wholenote) / abs(divider);
      noteDuration *= 1.5; //A dotted note lasts as long as a half note plus a quarter note
    }
    //We play the note for only 90% of the time; the remaining 10% is for a pause
    tone(buzzer_pin, melody[thisNote], noteDuration*0.9,0);
    //Wait for the specified duration before playing the next note.
    delay(noteDuration);
    //Stop waveform generation before the next note.
    noTone(buzzer_pin,0);
  }
}

/////////////////////////////////////////////
void music::super_mario(void)
{
  sing(1);
  sing(1);
  sing(2);  
}
/////////////////////////////////////////////
void music::sing(int s)
{
  if (s == 2) {
    Serial.println(" 'Underworld Theme'");
    int size = sizeof(underworld_melody_mario) / sizeof(int);
    Serial.println(sizeof(underworld_melody_mario));
    Serial.println(size);
    for (int thisNote = 0; thisNote < size; thisNote++) {
      int noteDuration = 1000 / underworld_tempo_mario[thisNote];
      buzz(buzzer_pin, underworld_melody_mario[thisNote], noteDuration);
      int pauseBetweenNotes = noteDuration * 1.30;
      delay(pauseBetweenNotes);

      // stop the tone playing:
      buzz(buzzer_pin, 0, noteDuration);

    }

  } else {
    Serial.println(" 'Mario Theme'");
    int size = sizeof(melody_mario) / sizeof(int);   //sizeof(int) = 2
    for (int thisNote = 0; thisNote < size; thisNote++) {
      int noteDuration = 1000 / tempo_mario[thisNote];
      buzz(buzzer_pin, melody_mario[thisNote], noteDuration);
      int pauseBetweenNotes = noteDuration * 1.30;
      delay(pauseBetweenNotes);
      buzz(buzzer_pin, 0, noteDuration);

    }
  }  
}

/////////////////////////////////////////////
/////////////////////////////////////////////
/////////////////////////////////////////////
void music::buzz(int targetPin, long frequency, long length)    
{
  long delayValue = 1000000 / frequency / 2;
  long numCycles = frequency * length / 1000;

  for (long i = 0; i < numCycles; i++) {
    digitalWrite(targetPin, HIGH);
    delayMicroseconds(delayValue);
    digitalWrite(targetPin, LOW);
    delayMicroseconds(delayValue);
  }
}

/////////////////////////////////////////////
void music::Ode_to_Joy(void)
{
  for(int x=0;x<length;x++)
  {
    tone(buzzer_pin,tune[x],300*durt[x],0);
    //delay(300*durt[x]);
  }
  noTone(buzzer_pin,0);  
}

/////////////////////////////////////////////
void music::christmas(void)
{
   //for loop to play the song
  for(int x=0;x<length_christmas;x++)
  {
    tone(buzzer_pin, tune_christmas[x],500*durt_christmas[x],0);
     //delay(500*durt_christmas[x]);         //Here, 500 controls the duration of each note to set the song's tempo
    noTone(buzzer_pin,0);
  } 
  
}
