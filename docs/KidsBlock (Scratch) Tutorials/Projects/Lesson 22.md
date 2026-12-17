### Lesson 22: Control a Smart Home with a Mobile App

#### 22.1 Project Introduction

Most people have a mobile phone. Today, most IoT products are controlled using a phone, which makes them very convenient to use. Open the mobile app and tap once to start various devices.

For an IoT smart home, connect the smart home to the household WiFi network. The phone used to control it must also be connected to the same WiFi network. Alternatively, you can turn on your phone's hotspot and connect the smart home to it. After the connection is successful, the LCD1602 displays the IP address. Enter the corresponding IP address in the mobile app to communicate with the device and control the smart home's various functions.

#### 22.2 Downloading and Installing the APP

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> If you have already downloaded and installed the APP, you can skip this step.**

**Step 1:** Enter the official website URL in the search box of your phone/tablet browser: www.keyes-robot.com

![](media/wyx1.png)

**Step 2:** Find “**Resource Center**” and tap it.

![](media/wyx2.png)

**Step 3:** Find the “**APP Download**” option on the page and tap it.

![](media/wyx3.png)

**Step 4:** On the “**APP Download**” page, find “**keyes IoT home**”.

![](media/wyx4.png)

**Step 5:** Select the corresponding APP for your phone/tablet's operating system and download and install it. The options are as follows:

![](media/wyx7.png)

**Android**

a\. Tap the "**Download**" button to download the corresponding "**keyes IoT home.apk**" file.

![](media/wyx5.png)

b\. Follow the installation prompts to install the app.

![](media/waxy11.jpg)

![](media/wxyx11.jpg)

c\. After downloading and installing, tap ![](media/IoT-home.jpeg) to open it. The screen shown below will appear.

![](media/IOT-home1.png)

Select WIFI.

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)


**Apple iOS**

a\. Tap the "**Go to APP Store**" button to open the APP Store. ![](media/APP-Store.png)


![](media/wyx6.png)


b\. Search for **keyes IoT home** in the APP Store, select **keyes IoT home**, then tap ![](media/xiazai.png) Get to download and install the APP.

![](media/WASQ11.png)

c\. After downloading and installing, tap ![](media/IoT-home.jpeg) to open it. The screen shown below will appear.

![](media/IOT-home1.png)

Select WIFI

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)

#### 22.3 APP User Guide

The following table lists the control characters sent by the buttons in the mobile APP and the functions of each button:

|Button:![](media/WIFI-mode.png)|Function: Select WIFI mode| |
|-|-|-|
|Button:![](media/connect.png)|Function: Connect| |
|Button:![](media/led1.png)|Control character: Tap once to send “a”; tap again to send “A”.|Function: Tap once to turn on the LED; tap again to turn it off.|
|Button:![](media/window.png)|Control character: Tap once to send “b”; tap again to send “B”.|Function: Tap once to open the window; tap again to close it.|
|Button:![](media/music.png)|Control character: Tap once to send “c”.|Function: Tap once to play a song.|
|Button:![](media/whistle.png)|Control character: Tap once to send “d”.|Function: Tap once to sound the buzzer.|
|Button:![](media/door.png)|Control character: Tap once to send “e”; tap again to send “E”.|Function: Tap once to open the door; tap again to close it.|
|Button:![](media/fan.png)|Control character: Tap once to send “f”; tap again to send “F”.|Function: Tap once to turn on the fan; tap again to turn it off.|
|Button:![](media/raindrop.png)| |Function: The display area shows the raindrop value.|
|Button:![](media/humful-gas.png)| |Function: The display area shows the hazardous gas status as safe or dangerous.|
|Button:![](media/anybody.png)| |Function: The display area shows the human presence status as someone or no one.|
|Button:![](media/temper.png)| |Function: The display area shows the temperature value |
|Button:![](media/humidy.png)| |Function: The display area shows the humidity value |
|Button:![](media/sfx1.png)|Control character: Tap once to send “o”; tap again to send “O”.|Function: Tap once to set the RGB light to ambient-light mode 1; tap again to turn off the RGB light.|
|Button:![](media/sfx2.png)|Control character: Tap once to send “p”; tap again to send “P”.|Function: Tap once to set the RGB light to running-light mode 2; tap again to turn off the RGB light.|
|Button:![](media/rgb.png)|Control character: Tap once to send “g”; tap again to send “G”, and so on.|Function: Tap once to turn the RGB light red; tap again to turn it off, and so on.|

#### 22.4 Experiment Components

|![](media/esp32.png)|![](media/xht11.png)|![](media/yellow-led2.png)|![](media/SK6812RGB.png)|
|-|-|-|-|
|ESP32 Plus board *1|XHT11 sensor *1|Yellow LED module *1|SK6812RGB light module *1|
|![](media/buzzer.png)|![](media/motor.png)|![](media/servo.png)|![](media/stem.png)|
|Passive buzzer module *1|130 motor module *1|180-degree servo *2|Raindrop sensor module *1|
|![](media/pir.png)|![](media/gas.png)|![](media/fan2.png)|![](media/lcd2.png)|
|PIR human body sensor *1|MQ2 sensor *1|Fan blade *1|I2C LCD1602 module *1|
|![](media/usb.png)|![](media/4p.png)|![](media/3p.png)| |
|USB cable *1|4P cable *3|3P cable *6| |

#### 22.5 Module Wiring Diagram  

⚠️ **Important: The smart home has already been assembled, so you do not need to disassemble and reassemble or rewire all the sensors/modules. The wiring diagram is provided here again to make it easier for you to write the code!**

|Sensor Module|Sensor Module Pins|Corresponding ESP32 Plus Board Connections|
|-|-|-|
|PIR human body sensor module|G/V/S|G/V/io14|
|Passive buzzer module|G/V/S|G/V/io25|
|Yellow LED module|G/V/S|G/V/io12|
|Motor module|GND/VCC/IN+/IN-|G/V/io19/io18|
|Servo 1 for door control|Brown wire/Red wire/Orange wire|G/V/io13|
|Servo 2 for window control|Brown wire/Red wire/Orange wire|G/V/io5|
|MQ-2 gas sensor module|GND/VCC/D|G/V/io23|
|XHT11 module|G/V/S|G/V/io17|
|SK6812RGB light module|G/V/S|G/V/io26|
|LCD1602 display module|GND/VCC/SDA/SCL|GND/V/SDA/SCL|
|Raindrop sensor module|G/V/S|G/V/io34|

#### 22.6 Experiment Code 1: APP Control of the LED and Fan

Use the APP to control the smart home's LED and fan.

⚠️ <span style="color: rgb(255, 76, 65);">**Important:**</span> After opening the code file, update the WiFi name and password that the ESP32 board will use. Replace `ChinaNet-2.4G-0DF0` and `ChinaNet@233` with your own Wi-Fi name and password, respectively. You must update the WiFi name and password before uploading the code; otherwise, your ESP32 board will not be able to connect to the network.

![](media/ASA11.png)

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> Make sure the WiFi name and password in the code match the network used by your computer, phone/tablet, ESP32 board, and router. They must all be on the same local area network (WiFi).**

⚠️ <span style="color: rgb(255, 76, 65);">**Note: The ESP32 board supports only 2.4GHz WiFi and does not support 5GHz WiFi.**</span>

Experiment code:

![](media/pjtx29.png)

#### 22.7 Procedure and Results 1

Connect the wires as shown in the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click ![](media/upload.png) to upload the example code to the ESP32 board. Once the example code uploads successfully, power on the board.

⚠️ <span style="color: rgb(255, 76, 65);">**Note: The phone/tablet must be connected to the same WiFi network as the smart home. Alternatively, turn on the phone/tablet's hotspot and connect the smart home to it. The WiFi name and password in the example code must match those used by the phone/tablet and smart home.** </span>

⚠️ <span style="color: rgb(255, 76, 65);">**Note: The ESP32 board supports only 2.4GHz WiFi and does not support 5GHz WiFi.**</span>

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> The phone or tablet must be connected to the same WiFi network as the ESP32 board; otherwise, you will not be able to access the control page. Also, the ESP32 board consumes a lot of power when using WiFi, so it requires an external DC power supply (with sufficient voltage; new batteries are recommended) to meet its power requirements. If the power supply cannot meet its requirements, the ESP32 board will keep resetting and the code will not run properly.**

In the Serial Monitor window, click ![](media/AB0.png) and set the baud rate to 9600. If the WiFi connection succeeds, the Serial Monitor will print the assigned IP address. (If the assigned IP address is not printed, press the reset button on the ESP32 board to restart it and reconnect to WiFi.) Different networks (WiFi) use different IP addresses.

![](media/WSA01.png)

At the same time, the LCD1602 display also shows the corresponding IP address.

![](media/qxe12.jpg)

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span>** In this example, enter your own **ESP32 IP address** in the APP. (**192.168.3.57 is used here as an example; change the IP address in the APP from 192.168.3.57 to your own ESP32 IP address**).

**1. Open the APP and select WIFI**

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)

**2. Use the APP to control the LED and fan**

A. Enter the IP address in the APP (the IP address assigned and shown on the LCD1602, or the IP address shown in the IDE Serial Monitor after clicking ![](media/AB0.png))

B. Tap **CONNECT** to connect to the IP address.

C. A successful connection is indicated by the message Connected. Be sure to check for it.

D. After the IP address is connected, tap LED to turn on the smart home's LED. Tap the Fan button to turn on the fan. Follow the steps shown below.

![](media/APP1.jpg) 

![Img](../../media/image-20.gif)

#### 22.8 Code Flowchart

![](media/project22.png) 

#### 22.9 IoT Smart Home Experiment Code 2 

⚠️ <span style="color: rgb(255, 76, 65);">**Important:**</span> After opening the code file, update the WiFi name and password that the ESP32 board will use. Replace `ChinaNet-2.4G-0DF0` and `ChinaNet@233` with your own Wi-Fi name and password, respectively. You must update the WiFi name and password before uploading the code; otherwise, your ESP32 board will not be able to connect to the network.

![](media/ASA11.png)

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> Make sure the WiFi name and password in the code match the network used by your computer, phone/tablet, ESP32 board, and router. They must all be on the same local area network (WiFi).**

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4Ghz frequency; otherwise, the ESP32 cannot connect. 5GHz WiFi is not supported.**

The code is too long. Only a part of it is shown here.

![](media/pjtx30.png)

#### 22.10 Procedure and Results 2

Connect the wires as shown in the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and an appropriate serial port (COMxx), then click ![](media/upload.png) to upload the example code to the ESP32 board. Once the example code uploads successfully, power on the board.

⚠️ <span style="color: rgb(255, 76, 65);">**Note: The phone/tablet must be connected to the same WiFi network as the smart home. Alternatively, turn on the phone/tablet's hotspot and connect the smart home to it. The WiFi name and password in the example code must match those used by the phone/tablet and smart home.** </span>

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4Ghz frequency; otherwise, the ESP32 cannot connect. 5GHz WiFi is not supported.**

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> The phone or tablet must be connected to the same WiFi network as the ESP32 board; otherwise, you will not be able to access the control page. Also, the ESP32 board consumes a lot of power when using WiFi, so it requires an external DC power supply (with sufficient voltage; new batteries are recommended) to meet its power requirements. If the power supply cannot meet its requirements, the ESP32 board will keep resetting and the code will not run properly.**

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> An external power supply is required. Use an external DC power supply (with sufficient voltage; new batteries are recommended) to meet the power requirements of the ESP32 board, the two servos, and the fan module. If their power requirements are not met, the WiFi connection on the phone/tablet APP will be disconnected.**

In the Serial Monitor window, click ![](media/AB0.png) and set the baud rate to 9600. If the WiFi connection succeeds, the Serial Monitor will print the assigned IP address. (If the assigned IP address is not printed, press the reset button on the ESP32 board to restart it and reconnect to WiFi.) Different networks (WiFi) use different IP addresses.

![](media/WSA01.png)

At the same time, the LCD1602 display also shows the corresponding IP address.

![](media/qxe12.jpg)

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span>** In this example, enter your own **ESP32 IP address** in the APP. (**192.168.3.57 is used here as an example; change the IP address in the APP from 192.168.3.57 to your own ESP32 IP address**).

**1. Open the APP and select WIFI**

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)

**2. Use the APP to control the smart home**

A. Enter the IP address in the APP (the IP address assigned and shown on the LCD1602, or the IP address shown in the IDE Serial Monitor after clicking ![](media/AB0.png))

B. Tap **CONNECT** to connect to the IP address.

C. A successful connection is indicated by the message Connected. Be sure to check for it.

D. After connecting to the IP address, tap the corresponding buttons on the APP screen to operate the corresponding modules. You can also check the sensor data.

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> An external power supply is required. Use an external DC power supply (with sufficient voltage; new batteries are recommended) to meet the power requirements of the ESP32 board, the two servos, and the fan module. If their power requirements are not met, the ESP32 board will keep resetting and the code will not run properly.**

![](media/app0.jpg)

![Img](../../media/image-22-1.gif)

