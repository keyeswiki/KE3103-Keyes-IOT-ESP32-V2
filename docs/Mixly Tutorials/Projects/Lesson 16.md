### Lesson 16: Voice-Controlled Door and Window System

#### 16.1 Project Introduction

Voice-controlled doors and windows are part of a modern home control system based on intelligent speech recognition technology. Voice commands can be used to open and close doors and windows, providing users with a more convenient and intelligent living experience.

Voice-controlled door and window systems represent an important direction in the development of smart homes. By combining traditional door and window controls with advanced speech recognition technology, they not only make life more convenient for users but also lay the foundation for a truly intelligent home ecosystem. As artificial intelligence continues to advance, voice-controlled doors and windows will continue to improve in terms of safety, intelligence, and user experience, becoming standard equipment in future smart buildings.

#### 16.2 Experimental Components

|![](media/esp32.png)|![](media/servo.png)|![](media/SU-03T-1.png)|
|-|-|-|
|ESP32 Plus mainboard *1|180-degree servo *2|Smart voice module *1|
|![](media/4p.png) |![](media/usb.png)|  |
|4P cable *1|USB cable *1|   |

#### 16.3 Module Wiring Diagram

Control pins for the water drop sensor, window servo, and door servo:

|Window servo (orange-yellow wire pin)|io5|
|-|-|
|Door servo (orange-yellow wire pin)|io13|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|

⚠️ **Important: The smart home has already been assembled. You do not need to remove and reassemble or reconnect the smart voice module and servos. The wiring diagram is provided again here to help you write the code!**

![](media/pjt21.png)

#### 16.4 Experiment Code

Use the smart voice module to open and close the doors and windows in the smart home.

![](media/pjty23.png)

#### 16.5 Experimental Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button![](media/upload2.png) to upload the code. After the upload succeeds, you can control the door and window using the smart voice module.

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it. The speaker will reply, “How can I help you?” You can then view the command parameters corresponding to the voice commands received by the module in the Serial Monitor output.

After waking the smart voice module, say a command such as “Open the window” or “Open window” into the microphone. The serial output will display the command parameter “57”, and the speaker will reply, “The window has been opened for you”;

Say a command such as “Close the window” or “Shut the window” into the microphone. The serial output will display the command parameter “58”, and the speaker will reply, “The window has been closed for you”;

Say a command such as “Open the door” or “Open door” into the microphone. The serial output will display the command parameter “59”, and the speaker will reply, “The door has been opened for you”;

Say a command such as “Close the door” or “Shut the door” into the microphone. The serial output will display the command parameter “60”, and the speaker will reply, “The door has been closed for you”.

![Img](../../media/image-16.gif)
