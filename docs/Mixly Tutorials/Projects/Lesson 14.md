### Lesson 14: Voice-Controlled Lighting System

#### 14.1 Project Introduction

This tutorial first explains in detail how the smart voice module works, its pin functions, how to connect it, and how to control it using a microcontroller such as the ESP32. You will then use the smart voice module to control an LED, enabling voice control of the LED's on/off state and brightness.

#### 14.2 Module Information

![](media/SU-03T.png)

**Smart Voice Module:** Voice recognition is handled by the MUS516P6 offline speech-recognition chip. This chip uses a 32-bit RSIC architecture core and includes a DSP instruction set specifically designed for signal processing and speech recognition, an FPU unit that supports floating-point operations, and an FFT accelerator. The smart voice module communicates with the host via a serial connection and supports up to 150 voice commands. Users can customize voice commands and firmware on the user platform; command phrases can be changed as desired, and development is simple and requires no coding. The module includes a firmware download chip, so firmware can be downloaded using only a data cable. It supports voice-based volume adjustment and wake-word training, with sensitive recognition and a high accuracy rate.


**Technical Specifications:**

- Operating voltage: 3.3V~5.5V
- Load: LDO output 3.3V; external load must not exceed 150MA
- Power supply and standby current: 500MA/60MA
- Hardware: 10 IO ports / 1 UART (serial port) / 5 ADCs / 2 PWMs / 1 I2S / 1 SPI / 1 I2C
- Audio output: 1 MONO amplifier output interface
- Voice commands: 70 (supports up to 150)
- FLASH: 2M
- Speaker power: 8 ohms, 1W
- Supported languages: The default firmware supports Chinese (English firmware can also be generated)
- Operating temperature: 0~80℃
- Dimensions: 47.73mm*23.93mm
- Weight: 8.96g

#### 14.3 Importing Firmware

⚠️ **Important: The smart voice module comes with the default voice firmware preloaded, so there is no need to import it again. If the voice firmware has been lost or you want to import your own firmware, follow the instructions at [Voice Firmware Creation Guide](https://www.keyesrobot.cn/projects/KE4084/zh-cn/latest/).**

⚠️ **Important: The voice firmware we provide includes default voice command phrases and spoken responses. For more information, see [Default Voice Firmware](https://www.keyesrobot.cn/projects/KE4084/zh-cn/latest/), which lists some of the default voice command phrases and spoken responses. Please review it carefully.**

#### 14.4 Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/SU-03T-1.png)|
|-|-|-|
|ESP32 Plus mainboard *1|Yellow LED module *1|Smart voice module *1|
|![](media/3p.png)|![](media/4p.png) |![](media/usb.png)|
|3P cable *2|4P cable *1|USB cable *1|

#### 14.5 Wiring Diagram

Control pins for the smart voice module and yellow LED module:

|Yellow LED (S pin)|io12|
|-|-|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|

⚠️ **Important: The smart home device is already assembled. There is no need to remove and reassemble or reconnect the smart voice module and yellow LED module. The wiring diagram is provided again here for your convenience when writing the code!**

![](media/pjt16.png)

#### 14.6 Voice Command Experiment Code 1

Wake the smart voice module, read the voice command phrases, and play spoken responses


![](media/pjty20.png)

#### 14.7 Experiment Results 1

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload2.png) to upload the code. Once the upload is successful, set the serial baud rate to 9600.

![](media/WASZ2.jpg)

Speak into the microphone on the smart voice module and say the wake word “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake the module. The speaker will play the response “How can I help you?” You can then view the command parameters corresponding to the voice commands received by the module in the serial monitor.

After waking the smart voice module, speak into the microphone and say a command such as “Turn on the desk lamp,” “Please turn on the light,” “Turn on the light,” “Turn on the lamp,” or “I'm home.” The serial monitor will print the command parameter “1,” and the speaker will play the corresponding response “The lights are now on for you.”;

Speak into the microphone and say a command such as “Turn off the desk lamp,” “Please turn off the light,” “Turn off the light,” “I'm going to bed,” “Turn off the lamp,” or “I'm going out.” The serial monitor will print the command parameter “2,” and the speaker will play the corresponding response “The lights are now off for you.”

Speak into the microphone and say a command such as “Make it brighter” or “Brighter.” The serial monitor will print the command parameter “3,” and the speaker will play the corresponding response “The light has been brightened.”;

Speak into the microphone on the smart voice module and say a command such as “Make it dimmer” or “Dimmer.” The serial monitor will print the command parameter “4,” and the speaker will play the corresponding response “The light has been dimmed.”;

The remaining commands are not listed here individually. Refer to the voice command and spoken response list below for the corresponding command parameters and message numbers:

For the default voice command phrases and spoken responses, see: [Default Voice Firmware](https://www.keyesrobot.cn/projects/KE4084/zh-cn/latest/)

![](media/voice-value2.png)

#### 14.8 Voice-Controlled Lighting System Experiment Code 2


![](media/pjty21.png)

#### 14.9 Experiment Results 2

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload2.png) to upload the code. Once the upload is successful, use the smart voice module to control the LED.

Speak into the microphone on the smart voice module and say the wake word “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake the module. The speaker will play the response “How can I help you?”;

After waking the smart voice module, speak into the microphone and say a command such as “Turn on the desk lamp,” “Please turn on the light,” “Turn on the light,” “Turn on the lamp,” or “I'm home.” The speaker will play the corresponding response “The lights are now on for you,” and the LED will turn on;

Speak into the microphone and say a command such as “Make it brighter” or “Brighter.” The speaker will play the corresponding response “The light has been brightened,” and the LED will get brighter;

Speak into the microphone and say a command such as “Make it dimmer” or “Dimmer.” The speaker will play the corresponding response “The light has been dimmed,” and the LED will get dimmer;

Speak into the microphone and say a command such as “Turn off the desk lamp,” “Please turn off the light,” “Turn off the light,” “I'm going to bed,” “Turn off the lamp,” or “I'm going out.” The speaker will play the corresponding response “The lights are now off for you,” and the LED will turn off.

![Img](../../media/image-14.gif)

