### Lesson 18: Voice-Controlled Fan System

#### 18.1 Project Introduction

Summer is here, and fans have become little “lifesavers” at home and in shopping malls. But does manually adjusting the fan speed every time feel like a bit of a hassle? Imagine being able to simply speak and have the fan obey—that would be so convenient! Voice-controlled fans are truly a boon for the lazy! No need to lift a finger; just give a spoken command to easily turn the fan on or off, adjust its speed, and more.

Imagine coming home and calling out a command such as “Turn on the fan” as soon as you walk in, and immediately feeling a cool breeze. If the airflow feels too weak, say a command such as “Increase the fan speed,” and the breeze gets stronger. If the airflow is too strong and you want to reduce the speed, say a command such as “Decrease the fan speed,” and the breeze quickly gets gentler. When you need to go out, say a command such as “Turn off the fan,” and it stops right away.

This convenience can greatly improve quality of life, especially for people with limited mobility and shopping mall owners.


The voice-controlled fan system combines a smart voice module and a motor module to enable voice control of the temperature at home.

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


⚠️ **Important: The smart farm has already been assembled. You do not need to remove and reassemble or reconnect the motor module and smart voice module. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt19.png)

#### 18.4 Experiment Code

![](media/pjty25.png)

#### 18.5 Experiment Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board (ESP32 Dev Module) and an appropriate serial port (COMxx), then click the button![](media/upload2.png) to upload the code.

After the code uploads successfully, speak into the microphone on the smart voice module and use the wake words “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake it up. The speaker will then play the response “How can I help you?”;

After waking the smart voice module, speak into the microphone and say a command such as “Turn on the fan,” “Please turn on the fan,” or “Fan on.” The speaker will play the corresponding response “The fan has been turned on for you,” and the fan will start spinning;

Speak into the microphone and say a command such as “Increase the fan speed” or “Increase it.” The speaker will play the corresponding response “Fan speed increased,” and the fan will spin faster;

Speak into the microphone and say a command such as “Decrease the fan speed” or “Decrease it.” The speaker will play the corresponding response “Fan speed reduced,” and the fan will spin more slowly;

Speak into the microphone and say a command such as “Turn off the fan,” “Please turn off the fan,” “Fan off,” or “Switch off the fan.” The speaker will play the corresponding response “The fan has been turned off for you,” and the fan will stop.

![Img](../../media/image-18.gif)

