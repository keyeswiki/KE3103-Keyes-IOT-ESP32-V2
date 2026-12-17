### Lesson 14: Voice-Controlled Lighting System

#### 14.1 Project Introduction

This tutorial first explains in detail how the smart voice module works, its pin functions, how to connect the circuit, and how to control it using a microcontroller such as the ESP32. You will then use the smart voice module to control an LED, enabling voice control of the LED's on/off state and brightness.

#### 14.2 Module Information

![](media/SU-03T.png)

**Smart Voice Module:** Voice recognition uses the MUS516P6 offline voice recognition chip. This chip uses a 32-bit RSIC architecture core and includes a DSP instruction set designed specifically for signal processing and voice recognition, an FPU unit that supports floating-point operations, and an FFT accelerator. The smart voice module communicates with the host via a serial interface and supports up to 150 voice commands. Voice commands and firmware can be customized on the user platform, and command words can be changed freely. Development is simple and requires no coding. The module includes a firmware download chip, so firmware can be downloaded using only a data cable. It supports voice volume adjustment and wake-word training, and offers sensitive recognition and high accuracy.


**Technical Specifications:**

- Operating voltage: 3.3V~5.5V
- Load: LDO output 3.3V; external load must not exceed 150MA
- Power supply and standby current: 500MA/60MA
- Hardware: 10 IO ports / 1 UART (serial port) / 5 ADCs / 2 PWMs / 1 I2S / 1 SPI / 1 I2C
- Audio output: 1 MONO amplifier output interface
- Voice commands: 70 (supports up to 150)
- FLASH: 2M
- Speaker power: 8 ohms, 1W
- Supported languages: The default firmware supports Chinese (English can also be generated)
- Operating temperature: 0~80℃
- Dimensions: 47.73mm*23.93mm
- Weight: 8.96g

#### 14.3 Importing Firmware

⚠️ **Important:** The smart voice module comes with the default voice firmware already installed, so you do not need to install it again. If the voice firmware has been lost or you want to install your own voice firmware, follow the instructions at [Voice Firmware Creation Guide](https://www.keyesrobot.cn/projects/KE4084/zh-cn/latest/).

⚠️ **Important:** The voice firmware we provide includes default voice commands and spoken responses. For details, see [Default Voice Firmware](https://www.keyesrobot.cn/projects/KE4084/zh-cn/latest/), which lists some default voice commands and spoken responses. Please review it carefully.

#### 14.4 Components

|![](media/esp32.png)|![](media/yellow-led2.png)|![](media/SU-03T-1.png)|
|-|-|-|
|ESP32 Plus board *1|Yellow LED module *1|Smart voice module *1|
|![](media/3p.png)|![](media/4p.png) |![](media/usb.png)|
|3P cable *1|4P cable *1|USB cable *1|

#### 14.5 Wiring Diagram

Control pins for the smart voice module and yellow LED module:

|Yellow LED (S pin)|io12|
|-|-|
|Smart voice module (TXD pin)|io16|
|Smart voice module (RXD pin)|io27|

⚠️ **Important: The smart home setup is already assembled. You do not need to disassemble and reconnect the smart voice module and yellow LED module. The wiring diagram is provided here again to make it easier for you to write the code!**

![](media/pjt16.png)

#### 14.6 Voice Command Experiment Code 1


Wake the smart voice module, read voice commands, and play spoken responses


![](media/pjtx20.png)


#### 14.7 Experiment Results 1

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and appropriate serial port (COMxx), then click the button ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully, power on the board and set the serial baud rate to 9600.

![](media/WASZ2.jpg)

Speak into the microphone on the smart voice module. Use the wake word “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake the module; the speaker will play the response “How can I help you?” You can then use the serial monitor to view the command parameters corresponding to the voice commands received by the smart voice module.

After waking the smart voice module, say one of the following commands into the microphone: “Turn on the desk lamp,” “Please turn on the light,” “Turn on the light,” “Turn on the lights,” or “I'm home.” The serial monitor prints the command parameter “1,” and the speaker plays the corresponding response “Lighting has been turned on for you.”

Say one of the following commands into the microphone: “Turn off the desk lamp,” “Please turn off the light,” “Turn off the light,” “I'm going to bed,” “Turn off the lights,” or “I'm going out.” The serial monitor prints the command parameter “2,” and the speaker plays the corresponding response “Lighting has been turned off for you.”

Say “Make it brighter” or “Brighter” into the microphone. The serial monitor prints the command parameter “3,” and the speaker plays the corresponding response “The light has been brightened.”

Speak into the microphone on the smart voice module and say “Make it dimmer” or “Darker.” The serial monitor prints the command parameter “4,” and the speaker plays the corresponding response “The light has been dimmed.”

The remaining commands are not listed here individually. See the voice command and spoken response instructions below for their corresponding command parameters and message IDs:

For the default voice commands, spoken responses, and more, see: [Default Voice Firmware](https://www.keyesrobot.cn/projects/KE4084/zh-cn/latest/)

![](media/voice-value1.png)

#### 14.8 Voice-Controlled Lighting System Experiment Code 2


![](media/pjtx21.png)


#### 14.9 Experiment Results 2

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and appropriate serial port (COMxx), then click the button ![](media/upload.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully, power on the board and use the smart voice module to control the LED.

Speak into the microphone on the smart voice module. Use the wake word “Hello, Xiaozhi” or “Xiaozhi, Xiaozhi” to wake the module; the speaker will play the response “How can I help you?”;

After waking the smart voice module, say one of the following commands into the microphone: “Turn on the desk lamp,” “Please turn on the light,” “Turn on the light,” “Turn on the lights,” or “I'm home.” The speaker plays the corresponding response “Lighting has been turned on for you,” and the LED lights up;

Say “Make it brighter” or “Brighter” into the microphone. The speaker plays the corresponding response “The light has been brightened,” and the LED gets brighter;

Say “Make it dimmer” or “Darker” into the microphone. The speaker plays the corresponding response “The light has been dimmed,” and the LED gets dimmer;

Say one of the following commands into the microphone: “Turn off the desk lamp,” “Please turn off the light,” “Turn off the light,” “I'm going to bed,” “Turn off the lights,” or “I'm going out.” The speaker plays the corresponding response “Lighting has been turned off for you,” and the LED turns off.

![Img](../../media/image-14.gif)



