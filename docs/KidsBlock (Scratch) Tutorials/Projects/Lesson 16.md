### Lesson 16 Voice-Controlled Door and Window System

#### 16.1 Project Introduction

Voice-controlled doors and windows are part of a modern home control system based on intelligent voice recognition technology. Voice commands can be used to open and close doors and windows, providing users with a more convenient and intelligent living experience.

Voice-controlled door and window systems represent an important direction in the development of smart homes. By combining traditional door and window controls with advanced voice recognition technology, they not only make life more convenient for users but also lay the foundation for a truly intelligent home ecosystem. As artificial intelligence continues to advance, voice-controlled doors and windows will continue to improve in safety, intelligence, and user experience, becoming a standard feature of future smart buildings.

#### 16.2 Experimental Components

|![](media/esp32.png)|![](media/servo.png)|![](media/SU-03T-1.png)|
|-|-|-|
|ESP32 Plus mainboard *1|180-degree servo *2|Smart voice module *1|
|![](media/4p.png) |![](media/usb.png)|  |
|4P cable *1|USB cable *1|   |

#### 16.3 Module Wiring Diagram

Control pins for the raindrop sensor, window servo, and door servo:

|Window servo (orange-yellow wire pin)|io5|
|-|-|
|Door servo (orange-yellow wire pin)|io13|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|

⚠️ **Important: The smart home has already been assembled. There is no need to remove and reassemble or reconnect the smart voice module and servos. The wiring diagram is provided here again to make it easier for you to write the code!**

![](media/pjt21.png)


#### 16.4 Experiment Code 

Use the smart voice module to control the doors and windows in the smart home.

![](media/pjtx23.png)

#### 16.5 Experimental Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button![](media/upload.png) to upload the code. After the code uploads successfully, you can use the smart voice module to control the doors and windows.

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it up. The speaker will play the response “How can I help you?”; you can then view the command parameters corresponding to the voice commands received by the smart voice module in the Serial Monitor window.

After waking the smart voice module, say “Open the window” or “Open the window” into the microphone. The serial output will show the command parameter “57”, and the speaker will play the corresponding response “The window has been opened for you”; 

Say “Close the window” or “Shut the window” into the microphone. The serial output will show the command parameter “58”, and the speaker will play the corresponding response “The window has been closed for you”; 

Say “Open the door” or “Open the door” into the microphone. The serial output will show the command parameter “59”, and the speaker will play the corresponding response “The door has been opened for you”; 

Say “Close the door” or “Shut the door” into the microphone. The serial output will show the command parameter “60”, and the speaker will play the corresponding response “The door has been closed for you”.

![Img](../../media/image-16.gif)
