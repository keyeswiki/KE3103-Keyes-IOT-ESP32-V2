### Lesson 22: Controlling a Smart Home with a Mobile App

#### 22.1 Project Introduction

Most people have a smartphone, and today most IoT products are controlled using one. This makes them very convenient to use: open the mobile app and tap once to start various devices.

For an IoT smart home, connect the smart home to the home WiFi network. The phone used for control must also be connected to the same WiFi network. Alternatively, you can turn on your phone's hotspot and connect the smart home to it. Once connected, the LCD1602 displays the IP address. Enter that IP address in the mobile app to communicate with the smart home and control its various functions.

#### 22.2 Downloading and Installing the APP

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> If you have already downloaded and installed the APP, you can skip this step.**

**Step 1:** In the browser on your phone/tablet, enter the official website URL in the search box: www.keyes-robot.com

![](media/wyx1.png)

**Step 2:** Find “**Resource Center**” and tap it.

![](media/wyx2.png)

**Step 3:** Find the “**APP Download**” option on the page and tap it.

![](media/wyx3.png)

**Step 4:** On the “**APP Download**” page, find “**keyes IoT home**”.

![](media/wyx4.png)

**Step 5:** Select the appropriate APP for your phone/tablet's operating system and download and install it. Options:

![](media/wyx7.png)

**Android**

a\. Tap the "**Click to Download**" button to download the corresponding "**keyes IoT home.apk**" file.

![](media/wyx5.png)

b\. Follow the installation prompts to install it.

![](media/waxy11.jpg)

![](media/wxyx11.jpg)

c\. After downloading and installing, tap ![](media/IoT-home.jpeg) to open the app. The following screen will appear.

![](media/IOT-home1.png)

Select WIFI.

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)


**Apple**

a\. Tap the "**Go to APP Store**" button to open the APP Store ![](media/APP-Store.png)


![](media/wyx6.png)


b\. Search for **keyes IoT home** in the APP Store, select **keyes IoT home**, then tap ![](media/xiazai.png) Get to download and install the APP.

![](media/WASQ11.png)

c\. After downloading and installing, tap ![](media/IoT-home.jpeg) to open the app. The following screen will appear.

![](media/IOT-home1.png)

Select WIFI

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)

#### 22.3 APP Instructions

The following table lists the control characters and functions corresponding to the buttons in the mobile APP:

|Button:![](media/WIFI-mode.png)|Function: Select WIFI mode| |
|-|-|-|
|Button:![](media/connect.png)|Function: Connect| |
|Button:![](media/led1.png)|Control character: Tap once to send “a”; tap again to send “A”.|Function: Tap once to turn on the LED; tap again to turn it off.|
|Button:![](media/window.png)|Control character: Tap once to send “b”; tap again to send “B”.|Function: Tap once to open the window; tap again to close it.|
|Button:![](media/music.png)|Control character: Tap once to send “c”.|Function: Tap once to play a song.|
|Button:![](media/whistle.png)|Control character: Tap once to send “d”.|Function: Tap once to sound the buzzer once.|
|Button:![](media/door.png)|Control character: Tap once to send “e”; tap again to send “E”.|Function: Tap once to open the door; tap again to close it.|
|Button:![](media/fan.png)|Control character: Tap once to send “f”; tap again to send “F”.|Function: Tap once to turn on the fan; tap again to turn it off.|
|Button:![](media/raindrop.png)| |Function: The display area shows the raindrop value.|
|Button:![](media/humful-gas.png)| |Function: The display area shows the hazardous gas status, safe or dangerous.|
|Button:![](media/anybody.png)| |Function: The display area shows the human detection status, someone or no one.|
|Button:![](media/temper.png)| |Function: The display area shows the temperature value |
|Button:![](media/humidy.png)| |Function: The display area shows the humidity value |
|Button:![](media/sfx1.png)|Control character: Tap once to send “o”; tap again to send “O”.|Function: Tap once to turn on RGB light mode 1 (ambient lighting); tap again to turn off the RGB light.|
|Button:![](media/sfx2.png)|Control character: Tap once to send “p”; tap again to send “P”.|Function: Tap once to turn on RGB light mode 2 (running lights); tap again to turn off the RGB light.|
|Button:![](media/rgb.png)|Control character: Tap once to send “g”; tap again to send “G”, and so on.|Function: Tap once to turn on the RGB light in red; tap again to turn it off, and so on.|

#### 22.4 Experiment Components

|![](media/esp32.png)|![](media/xht11.png)|![](media/yellow-led2.png)|![](media/SK6812RGB.png)|
|-|-|-|-|
|ESP32 Plus board *1|XHT11 sensor *1|Yellow LED module *1|SK6812 RGB light module *1|
|![](media/buzzer.png)|![](media/motor.png)|![](media/servo.png)|![](media/stem.png)|
|Passive buzzer module *1|130 motor module *1|180-degree servo *2|Raindrop sensor module *1|
|![](media/pir.png)|![](media/gas.png)|![](media/fan2.png)|![](media/lcd2.png)|
|PIR human infrared sensor *1|MQ2 sensor *1|Fan blade *1|I2C LCD1602 module *1|
|![](media/usb.png)|![](media/4p.png)|![](media/3p.png)| |
|USB cable *1|4P cable *3|3P cable *6| |

#### 22.5 Module Wiring Diagram 

⚠️ **Important: The smart home is already assembled. You do not need to take apart and reassemble or rewire all the sensors/modules. The wiring diagram is provided again here to make it easier for you to write the code!**

|Sensor Module Name|Sensor Module Pins|Corresponding ESP32 Plus Board Connections|
|-|-|-|
|PIR human infrared sensor module|G/V/S|G/V/io14|
|Passive buzzer module|G/V/S|G/V/io25|
|Yellow LED module|G/V/S|G/V/io12|
|Motor module|GND/VCC/IN+/IN-|G/V/io19/io18|
|Servo 1 controlling the door|Brown wire/Red wire/Orange wire|G/V/io13|
|Servo 2 controlling the window|Brown wire/Red wire/Orange wire|G/V/io5|
|MQ-2 gas sensor module|GND/VCC/D|G/V/io23|
|XHT11 module|G/V/S|G/V/io17|
|SK6812 RGB light module|G/V/S|G/V/io26|
|LCD1602 display module|GND/VCC/SDA/SCL|GND/V/SDA/SCL|
|Raindrop sensor module|G/V/S|G/V/io34|

#### 22.6 Experiment Code 1: Controlling the LED and Fan with the APP

Use the APP to control the smart home's LED and fan.

⚠️ <span style="color: rgb(255, 76, 65);">**Important:**</span> After opening the code file, change the WiFi name and password that the ESP32 board will connect to. Replace `ChinaNet-2.4G-0DF0` and `ChinaNet@233` with your own Wi-Fi name and password, respectively. You must update the WiFi name and password before uploading the code; otherwise, your ESP32 board will not be able to connect to the network.

![](media/asab1.png)

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> Make sure the WiFi name and password in the code match the network used by your computer, phone/tablet, ESP32 board, and router. They must all be on the same local network (WiFi).**

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz band, or the ESP32 will not be able to connect to WiFi.**

![](media/pjty29.png)

#### 22.7 Procedure and Experiment Results 1

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click ![](media/upload2.png) to upload the example code to the ESP32 controller board. After the example code uploads successfully, power on the board.

⚠️ <span style="color: rgb(255, 76, 65);">**Note: The phone/tablet and smart home must be connected to the same WiFi network. Alternatively, turn on the phone/tablet's hotspot and connect the smart home to it. The WiFi name and password in the example code must match those of the phone/tablet hotspot and smart home.** </span>

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz band, or the ESP32 will not be able to connect. 5 GHz WiFi networks are not supported.**.

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> The phone or tablet must be connected to the same WiFi network as the ESP32 board; otherwise, you will not be able to access the control page. Also, the ESP32 board consumes a lot of power when using WiFi, so it needs an external DC power supply (with sufficient voltage; new batteries are recommended) to meet its power requirements. If the power supply is insufficient, the ESP32 board will keep resetting and the code will not run properly.**

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> Be sure to use an external power supply. An external DC power supply (with sufficient voltage; new batteries are recommended) is required to meet the power requirements of the ESP32 controller board, two servos, and fan module. If the power supply is insufficient, WiFi on the phone/tablet's APP will disconnect.**

Click ![Img](./media/Serial1.png) to open the Serial Monitor and set the baud rate to 9600. If the WiFi connection succeeds, the Serial Monitor will print the assigned IP address. (If the IP address is not printed, press the reset button on the ESP32 controller board to restart it and reconnect to WiFi.) The IP address differs between networks (WiFi networks).

![](media/AWSA01.png)

At the same time, the LCD1602 display also shows the corresponding IP address.

![](media/qxe12.jpg)

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> In this example, enter your own **ESP32 IP address** in the APP (**192.168.3.57 is used here as an example; change the IP address 192.168.3.57 in this example's APP to your own ESP32 IP address**).**

**1. Open the APP and select WIFI**

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)

**2. Use the APP to control the LED and fan**

A. Enter the IP address in the APP (the assigned IP address is shown on the LCD1602, or click the IDE's Serial Monitor ![](media/Serial1.png) to see the IP address in the Serial Monitor window).

B. Tap **CONNECT** to connect to the IP address.

C. A successful connection is indicated by the word Connected appearing on the screen. Be sure to check for it.

D. Once connected to the IP address, tap the LED button to turn on the smart home's LED. Tap it again to turn the LED off. Tap the Fan button to turn on the fan, and tap it again to turn the fan off. See the following figure.

![](media/APP1.jpg)

![Img](../../media/image-22.gif)

#### 22.8 Code Flowchart

![](media/project22.png) 

#### 22.9 IoT Smart Home Experiment Code 2 

⚠️ <span style="color: rgb(255, 76, 65);">**Important:**</span> After opening the code file, change the WiFi name and password that the ESP32 board will connect to. Replace `ChinaNet-2.4G-0DF0` and `ChinaNet@233` with your own Wi-Fi name and password, respectively. You must update the WiFi name and password before uploading the code; otherwise, your ESP32 board will not be able to connect to the network.

![](media/asab1.png)

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> Make sure the WiFi name and password in the code match the network used by your computer, phone/tablet, ESP32 board, and router. They must all be on the same local network (WiFi).**

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz band, or the ESP32 will not be able to connect to WiFi.**

![](media/pjty30.png)

#### 22.10 Procedure and Experiment Results 2

Connect the wires according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click ![](media/upload2.png) to upload the example code to the ESP32 controller board. After the example code uploads successfully, power on the board.

⚠️ <span style="color: rgb(255, 76, 65);">**Note: The phone/tablet and smart home must be connected to the same WiFi network. Alternatively, turn on the phone/tablet's hotspot and connect the smart home to it. The WiFi name and password in the example code must match those of the phone/tablet hotspot and smart home.** </span>

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz band, or the ESP32 will not be able to connect. 5 GHz WiFi networks are not supported.**.

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> The phone or tablet must be connected to the same WiFi network as the ESP32 board; otherwise, you will not be able to access the control page. Also, the ESP32 board consumes a lot of power when using WiFi, so it needs an external DC power supply (with sufficient voltage; new batteries are recommended) to meet its power requirements. If the power supply is insufficient, the ESP32 board will keep resetting and the code will not run properly.**

Click ![Img](./media/Serial1.png) to open the Serial Monitor and set the baud rate to 9600. If the WiFi connection succeeds, the Serial Monitor will print the assigned IP address. (If the IP address is not printed, press the reset button on the ESP32 controller board to restart it and reconnect to WiFi.) The IP address differs between networks (WiFi networks).

![](media/AWSA01.png)

At the same time, the LCD1602 display also shows the corresponding IP address.

![](media/qxe12.jpg)

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> In this example, enter your own **ESP32 IP address** in the APP (**192.168.3.57 is used here as an example; change the IP address 192.168.3.57 in this example's APP to your own ESP32 IP address**).**

**1. Open the APP and select WIFI**

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)

**2. Use the APP to control the smart home**

A. Enter the IP address in the APP (the assigned IP address is shown on the LCD1602, or click the IDE's Serial Monitor ![Img](./media/Serial1.png) to see the IP address in the Serial Monitor window).

B. Tap **CONNECT** to connect to the IP address.

C. A successful connection is indicated by the word Connected appearing on the screen. Be sure to check for it.

D. Once connected to the IP address, tap the corresponding buttons in the APP to operate the corresponding sensor modules.

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> Be sure to use an external power supply. An external DC power supply (with sufficient voltage; new batteries are recommended) is required to meet the power requirements of the ESP32 controller board, two servos, and fan module. If the power supply is insufficient, the ESP32 controller board will keep resetting and the code will not run properly.**

![](media/app0.jpg)

![Img](../../media/image-22-1.gif)

