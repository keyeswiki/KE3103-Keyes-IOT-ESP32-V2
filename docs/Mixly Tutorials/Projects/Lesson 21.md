### Lesson 21 WiFi Control

#### 21.1 Project Introduction

The Internet of Things (IoT) connects hardware devices to a network. The most convenient way to connect to a network is via WiFi. The ESP32 Plus mainboard has a built-in WiFi module, so connecting our smart home system to a network is fairly simple.

We will connect the smart home system to a local area network (LAN), such as your home WiFi or a hotspot enabled on your phone. Once connected, it will be assigned an address that can be used for communication. We will print the assigned address in the Serial Monitor. We will also read the strings sent by the various buttons in the app and print them in the Serial Monitor.

#### 21.2 Related Information

Station mode: When the ESP32 is set to Station mode, it acts as a WiFi client. It can connect to a router and communicate with other devices on the router's network over WiFi. As shown in the figure below, the PC and router are already connected. For the ESP32 to communicate with the PC, the PC and router must be connected.

![](media/station.jpeg)

#### 21.3 Components

|![](media/esp32.png)|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)|
|-|-|-|-|
|ESP32 Plus mainboard *1|I2C LCD1602 module *1|4P cable *1|USB cable *1|

#### 21.4 Module Wiring Diagram

Control pins for the I2C 1602 LCD module:

|I2C 1602 LCD module (SDA pin)|SDA|
|-|-|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home system is already assembled. You do not need to remove and reassemble or reconnect the I2C 1602 LCD module. The wiring diagram is provided again here to make it easier for you to write the code!**

![](media/pjt9.png)

#### 21.5 Downloading and Installing the App

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span>If you have already downloaded and installed the app, you can skip this step.**

**Step 1:** Enter the official website URL in the search bar of your phone/tablet browser: www.keyes-robot.com

![](media/wyx1.png)

**Step 2:** Find “**Resource Center**” and click it.

![](media/wyx2.png)

**Step 3:** Find the “**APP Download**” option on the page and click it.

![](media/wyx3.png)

**Step 4:** On the “**APP Download**” page, find “**keyes IoT home**”.

![](media/wyx4.png)

**Step 5:** Select the app version for your phone/tablet's operating system and download and install it. Follow the instructions below:

![](media/wyx7.png)

**Android**

a\. Click the "**Download**" button to download the corresponding "**keyes IoT home.apk**" file.

![](media/wyx5.png)

b\. Follow the installation prompts to install the app.

![](media/waxy11.jpg)

![](media/wxyx11.jpg)

c\. After downloading and installing, tap ![](media/IoT-home.jpeg) to open the app. The screen shown below will appear.

![](media/IOT-home1.png)

Select WIFI.

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)


**Apple iOS**

a\. Click the "**Go to APP Store**" button to open the APP Store ![](media/APP-Store.png)


![](media/wyx6.png)


b\. Search for **keyes IoT home** in the APP Store, select **keyes IoT home**, then tap ![](media/xiazai.png) Get to download and install the app.

![](media/WASQ11.png)

c\. After downloading and installing, tap ![](media/IoT-home.jpeg) to open the app. The screen shown below will appear.

![](media/IOT-home1.png)

Select WIFI

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)

#### 21.6 Code for the Smart Home WiFi Connection Experiment

⚠️ <span style="color: rgb(255, 76, 65);">**Important:**</span> After opening the code file, you need to change the WiFi name and password that the ESP32 development board will connect to. Replace `ChinaNet-2.4G-0DF0` and `ChinaNet@233` with your own Wi-Fi name and WiFi password. Update the WiFi name and password before uploading the code; otherwise, your ESP32 development board will not be able to connect to the network.


![](media/asab1.png)

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> Make sure that the WiFi name and password in the code match the network used by your computer, phone/tablet, ESP32 development board, and router. They must all be on the same local area network (WiFi).**

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span>WiFi must use the 2.4 GHz frequency; otherwise, the ESP32 cannot connect to it.**


![](media/pjty28.png)

#### 21.7 Results

Connect the wires according to the wiring diagram, connect an external power supply, select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click ![](media/upload2.png) to upload the example code to the ESP32 mainboard. After the example code uploads successfully, power on the board.

⚠️ <span style="color: rgb(255, 76, 65);">**Note: The phone/tablet must be connected to the same WiFi as the smart home system, or the phone/tablet can enable a hotspot and the smart home system can connect to it. The WiFi name and password in the example code must match those of the phone/tablet and the smart home system.** </span>

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span>WiFi must use the 2.4 GHz frequency; otherwise, the ESP32 cannot connect to it. 5 GHz WiFi is not supported.**。

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> Your phone or tablet must be connected to the same WiFi as the ESP32 development board; otherwise, you will not be able to access the control page. Also, the ESP32 development board consumes a lot of power when using WiFi, so you need to connect an external DC power supply (the supply voltage must be sufficient; using new batteries is recommended) to meet its power requirements. If its power requirements are not met, the ESP32 board will keep resetting and the code will not run properly.**

Click ![Img](./media/Serial1.png) to open the Serial Monitor and set the baud rate to 9600. If the WiFi connection succeeds, the Serial Monitor will print the assigned IP address (if the address is not printed, press the reset button on the ESP32 mainboard to restart it and reconnect to WiFi). The IP address varies between networks (WiFi).

![](media/AWSA01.png)

At the same time, the LCD1602 display will show the corresponding IP address.

![](media/qxe12.jpg)

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span>** In this example, you can enter your own **ESP32 IP address** in the app (**the example uses 192.168.3.57; replace the IP address 192.168.3.57 in the app with your own ESP32 IP address**).

**Open the app and select WIFI**

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)

Enter the IP address shown on the LCD1602 display or printed in the Serial Monitor, then click the **CONNECT** button.

![](media/WAXD11.jpg)

After connecting to WIFI, tap the corresponding buttons in the app. The received strings will be printed in the Serial Monitor window.

![](media/APP3.jpg)

![](media/AWSA10.png)

#### 21.8 App Instructions

The following table lists the control characters sent by each button in the phone app and the function of each button:

|Button:![](media/WIFI-mode.png)|  | Function: Select WIFI mode| 
|-|-|-|
|Button:![](media/connect.png)|   |Function: Connect using a WIFI IP address| 
|Button:![](media/led1.png)|Control character: Tap once to send “a”; tap again to send “A”.|Function: Tap once to turn on the LED; tap again to turn it off.|
|Button:![](media/window.png)|Control character: Tap once to send “b”; tap again to send “B”.|Function: Tap once to open the window; tap again to close it.|
|Button:![](media/music.png)|Control character: Tap once to send “c”.|Function: Tap once to play a song.|
|Button:![](media/whistle.png)|Control character: Tap once to send “d”.|Function: Tap once to make the buzzer beep once.|
|Button:![](media/door.png)|Control character: Tap once to send “e”; tap again to send “E”.|Function: Tap once to open the door; tap again to close it.|
|Button:![](media/fan.png)|Control character: Tap once to send “f”; tap again to send “F”.|Function: Tap once to turn on the fan; tap again to turn it off.|
|Button:![](media/raindrop.png)| |Function: The display area shows the raindrop value.|
|Button:![](media/humful-gas.png)| |Function: The display area shows the hazardous gas status, safe or dangerous.|
|Button:![](media/anybody.png)| |Function: The display area shows the human detection status, someone or no one.|
|Button:![](media/temper.png)| |Function: The display area shows the temperature value |
|Button:![](media/humidy.png)| |Function: The display area shows the humidity value |
|Button:![](media/sfx1.png)|Control character: Tap once to send “o”; tap again to send “O”.|Function: Tap once to turn on RGB lighting mode 1 (ambient lighting); tap again to turn off the RGB light.|
|Button:![](media/sfx2.png)|Control character: Tap once to send “p”; tap again to send “P”.|Function: Tap once to turn on RGB lighting mode 2 (running lights); tap again to turn off the RGB light.|
|Button:![](media/rgb.png)|Control character: Tap once to send “g”; tap again to send “G”, and so on.|Function: Tap once to turn the RGB light red; tap again to turn it off, and so on.|


