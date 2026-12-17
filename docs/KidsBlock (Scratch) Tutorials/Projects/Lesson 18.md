### Lesson 18: Voice-Controlled Fan System

#### 18.1 Project Introduction

Summer is here, and fans have become little “lifesavers” at home and in shopping malls. But does manually adjusting the fan speed every time feel like a hassle? Imagine being able to simply speak and have the fan respond—that would be so convenient! Voice-controlled fans are a real blessing for the lazy! No need to use your hands; just give a voice command to easily switch the fan on or off, adjust its speed, and more.

Imagine coming home and calling out a command such as “Turn on the fan” to feel a cool breeze right away. If the airflow feels too weak, say something like “Turn the fan up” to make the breeze stronger. If the airflow feels too strong, say something like “Turn the fan down” to make the breeze gentler. When you need to go out, say something like “Turn off the fan” and it will stop immediately.

This convenience can greatly improve quality of life, especially for people with limited mobility and shopping mall owners.


The voice-controlled fan system combines a smart voice module and a motor module to adjust the temperature at home using voice commands.

#### 18.2 Components

|![](media/esp32.png)|![](media/SU-03T-1.png)|![](media/motor.png)|
|-|-|-|
|ESP32 Plus mainboard *1|Smart voice module *1|130 motor module *1|
|![](media/fan2.png)|![](media/4p.png)|![](media/usb.png)|
|Fan blade *1|4P cable *2|USB cable *1|

#### 18.3 Wiring Diagram

Control pins for the smart voice module and 130 motor module:

|130 motor module (IN+ pin)|io19|
|-|-|
|130 motor module (IN- pin)|io18|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|


⚠️ **Important: The smart farm has already been assembled. You do not need to remove and reassemble or rewire the motor module and smart voice module. The wiring diagram is included here again to make it easier for you to write the code!**

![](media/pjt19.png)

#### 18.4 Experimental Code

![](media/pjtx25.png)


#### 18.5 Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully, power on the board.

Speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it up. The speaker will play the response “How can I help you?”;

After waking the smart voice module, say a command such as “Turn on the fan,” “Please turn on the fan,” or “Fan on” into the microphone. The speaker will play the corresponding response “I’ve turned on the fan for you,” and the fan will start spinning;

Say a command such as “Turn the fan up” or “Higher” into the microphone. The speaker will play the corresponding response “Fan speed increased,” and the fan will spin faster;

Say a command such as “Turn the fan down” or “Lower” into the microphone. The speaker will play the corresponding response “Fan speed decreased,” and the fan will spin more slowly;

Say a command such as “Turn off the fan,” “Please turn off the fan,” “Fan off,” or “Switch off the fan” into the microphone. The speaker will play the corresponding response “I’ve turned off the fan for you,” and the fan will stop spinning.

![Img](../../media/image-18.gif)

