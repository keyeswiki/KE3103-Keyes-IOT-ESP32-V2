### Lesson 21 WiFi Control

#### 21.1 Project Introduction

The Internet of Things (IoT) connects hardware devices to a network. The most convenient way to connect to a network is via WiFi. The ESP32 Plus board has a built-in WiFi module, so connecting our smart home to a network is relatively simple.

We will connect the smart home to a local area network, such as your home WiFi or a hotspot enabled on your phone. Once connected, it will be assigned an address that can be used for communication. We will print the assigned address in the Serial Monitor. We will also read the strings for each button in the app and print them in the Serial Monitor.

#### 21.2 Related Information

Station mode: When the ESP32 is set to Station mode, it acts as a WiFi client. It can connect to a router network and communicate with other devices on the router over WiFi. As shown below, the PC and router are already connected. For the ESP32 to communicate with the PC, the PC and router must be connected.

![](media/station.jpeg)

#### 21.3 Components

|![](media/esp32.png)|![](media/lcd2.png)|![](media/4p.png)|![](media/usb.png)|
|-|-|-|-|
|ESP32 Plus board *1|I2C LCD1602 module *1|4P cable *1|USB cable *1|

#### 21.4 Module Wiring Diagram

Control pins for the I2C 1602 LCD module:

|I2C 1602 LCD module (SDA pin)|SDA|
|-|-|
|I2C 1602 LCD module (SCL pin)|SCL|

⚠️ **Important: The smart home has already been assembled. You do not need to remove and reassemble or reconnect the I2C 1602 LCD module. The wiring diagram is provided here again for your convenience when writing the code!**

![](media/pjt9.png)

#### 21.5 Downloading and Installing the App

⚠️ **<span style="color: rgb(255, 76, 65);">Reminder:</span> If you have already downloaded and installed the app, you can skip this step.**

**Step 1:** Enter the official website URL in the search bar of your phone/tablet browser: www.keyes-robot.com

![](media/wyx1.png)

**Step 2:** Find “**Resource Center**” and click it.

![](media/wyx2.png)

**Step 3:** Find the “**APP Download**” option on the page and click it.

![](media/wyx3.png)

**Step 4:** On the “**APP Download**” page, find “**keyes IoT home**”.

![](media/wyx4.png)

**Step 5:** Select and download the app for your phone/tablet's operating system. Instructions are below:

![](media/wyx7.png)

**Android**

a\. Click the "**Download**" button to download the corresponding "**keyes IoT home.apk**" file.

![](media/wyx5.png)

b\. Follow the installation prompts to install it.

![](media/waxy11.jpg)

![](media/wxyx11.jpg)

c\. After downloading and installing, tap ![](media/IoT-home.jpeg) to open the app. The following screen will appear.

![](media/IOT-home1.png)

Select WIFI.

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)


**Apple iOS**

a\. Click the "**Go to APP Store**" button to open the APP Store ![](media/APP-Store.png)


![](media/wyx6.png)


b\. Search for **keyes IoT home** in the APP Store, select **keyes IoT home**, then tap ![](media/xiazai.png) to get the app and install it.

![](media/WASQ11.png)

c\. After downloading and installing, tap ![](media/IoT-home.jpeg) to open the app. The following screen will appear.

![](media/IOT-home1.png)

Select WIFI

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)

#### 21.6 Code for Connecting the Smart Home to WiFi

⚠️ <span style="color: rgb(255, 76, 65);">**Reminder:**</span> After opening the code file, you must change the WiFi name and password that the ESP32 board will connect to. Replace `ChinaNet-2.4G-0DF0` and `ChinaNet@233` with your own Wi-Fi name and WiFi password, respectively. Update the WiFi name and password before uploading the code; otherwise, your ESP32 board will not be able to connect to the network.

![](media/ASA11.png)

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> Make sure the WiFi name and password in the code match the network used by your computer, phone/tablet, ESP32 board, and router. They must all be on the same local area network (WiFi).**

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz band; otherwise, the ESP32 cannot connect. 5 GHz WiFi is not supported.**。

Test code:

![](media/pjtx28.png)

#### 21.7 Experiment Results

Wire everything according to the wiring diagram and connect an external power supply. Select the correct board type (ESP32 Dev Module) and the appropriate serial port (COMxx), then click the button ![](media/upload.png) to upload the example code to the ESP32 board. After the code uploads successfully, power on the board.

⚠️ <span style="color: rgb(255, 76, 65);">**Note: Your phone/tablet must be connected to the same WiFi as the smart home. Alternatively, enable a hotspot on your phone/tablet and connect the smart home to it. The WiFi name and password in the example code must match those used by your phone/tablet and the smart home.** </span>

⚠️ **<span style="color: rgb(255, 76, 65);">Note:</span> WiFi must use the 2.4 GHz band; otherwise, the ESP32 cannot connect. 5 GHz WiFi is not supported.**。

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> Your phone or tablet must be connected to the same WiFi as the ESP32 board; otherwise, you will not be able to access the control page. The ESP32 board consumes a lot of power when using WiFi, so it needs an external DC power supply (with sufficient voltage; a new battery is recommended) to meet its power requirements. If the power supply is insufficient, the ESP32 board will keep resetting and the code will not run properly.**

In the Serial Monitor window, click ![](media/AB0.png) and set the baud rate to 9600. If the WiFi connection succeeds, the Serial Monitor will print the assigned IP address (if no IP address appears, press the reset button on the ESP32 board to restart it and reconnect to WiFi). The IP address differs between networks (WiFi).

![](media/WSA01.png)

The LCD1602 display will also show the corresponding IP address.

![](media/qxe12.jpg)

⚠️ **<span style="color: rgb(255, 76, 65);">Important:</span> In this example, you can enter your own **ESP32 IP address** in the app (**The example uses 192.168.3.57. Change the IP address in this example app, 192.168.3.57, to your own ESP32 IP address**).

**Open the app and select WIFI**

![](media/IOT-home2.png)

![](media/IOT-home3.jpg)

Enter the IP address shown on the LCD1602 or printed in the Serial Monitor window in the app, then click the **CONNECT** button.

![](media/WAXD11.jpg)

After connecting to WIFI, tap the corresponding buttons in the app. The Serial Monitor window will print the strings received.

![](media/APP3.jpg)

![](media/WSA10.png)

#### 21.8 App Usage Instructions

The control characters and functions corresponding to each button in the phone app are summarized in the table below:

|Button:![](media/WIFI-mode.png)|  |Function: Select WIFI mode| 
|-|-|-|
|Button:![](media/connect.png)|  |Function: Connect using a WIFI IP address| 
|Button:![](media/led1.png)|Control character: Tap once to send “a”; tap again to send “A”.|Function: Tap once to turn on the LED; tap again to turn it off.|
|Button:![](media/window.png)|Control character: Tap once to send “b”; tap again to send “B”.|Function: Tap once to open the window; tap again to close it.|
|Button:![](media/music.png)|Control character: Tap once to send “c”.|Function: Tap once to play a song.|
|Button:![](media/whistle.png)|Control character: Tap once to send “d”.|Function: Tap once to make the buzzer beep.|
|Button:![](media/door.png)|Control character: Tap once to send “e”; tap again to send “E”.|Function: Tap once to open the door; tap again to close it.|
|Button:![](media/fan.png)|Control character: Tap once to send “f”; tap again to send “F”.|Function: Tap once to turn on the fan; tap again to turn it off.|
|Button:![](media/raindrop.png)| |Function: The display area shows the raindrop value.|
|Button:![](media/humful-gas.png)| |Function: The display area shows the hazardous gas status: safe or dangerous.|
|Button:![](media/anybody.png)| |Function: The display area shows the human detection status: someone or no one.|
|Button:![](media/temper.png)| |Function: The display area shows the temperature value |
|Button:![](media/humidy.png)| |Function: The display area shows the humidity value |
|Button:![](media/sfx1.png)|Control character: Tap once to send “o”; tap again to send “O”.|Function: Tap once to turn on RGB light mode 1 (ambient lighting); tap again to turn off the RGB light.|
|Button:![](media/sfx2.png)|Control character: Tap once to send “p”; tap again to send “P”.|Function: Tap once to turn on RGB light mode 2 (running lights); tap again to turn off the RGB light.|
|Button:![](media/rgb.png)|Control character: Tap once to send “g”; tap again to send “G”, and so on.|Function: Tap once to turn on the RGB light in red; tap again to turn it off, and so on.|
