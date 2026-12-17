
## 7.2.1 Windows System

### 7.2.1.1 KidsBlock IDE

* [Windows System](https://xiazai.keyesrobot.cn/KidsBlock.exe)
* [KidsBlock Software Tutorial](https://docs.keyestudio.com/projects/KidsBlock/en/latest/docs/Kidsblock.html)

### 7.2.1.2 Installing KidsBlock IDE

1\. Double-click the downloaded software “**KidsBlock.exe**”.

![Img](./media/kidsblock-1.png)

2\. Select “**Install for anyone using this computer**” first, then click “**Next**”.

![Img](./media/kidsblock-2.png)

3\. Click “**Browse(B)...**” first and select the installation location (I chose the C drive, but you can also choose another drive on your computer), then click “**Install**”. The software will now be installed.

![Img](./media/kidsblock-3.png)

![Img](./media/kidsblock-4.png)

4\. The installation will be complete after a few seconds. Click “**Finish**” to open the installed software.

![Img](./media/kidsblock-5.png)

5\. If a computer security alert window appears, click “**Allow access**”. The software page will then open.

![Img](./media/kidsblock-7.png)

![Img](./media/kidsblock-6.png)

When a software update is available, a notification usually appears automatically when you open the Kidsblock IDE page. To ensure the software works properly, choose to upgrade.

![Img](./media/kidsblock-8.png)

You can also update the software manually in Settings.

![Img](./media/kidsblock-9.png)

## 7.2.2 macOS System

### 7.2.2.1 Downloading KidsBlock IDE

* [macOS System](https://xiazai.keyesrobot.cn/KidsBlock.dmg)
* [KidsBlock Software Tutorial](https://docs.keyestudio.com/projects/KidsBlock/en/latest/docs/Kidsblock.html)

### 7.2.2.2 Installing KidsBlock IDE

1\. Double-click the downloaded software file “**KidsBlock.dmg**”.

![Img](./media/kidsblock-11.png)

2\. After double-clicking, the following screen appears.

![Img](./media/kidsblock-12.png)

3\. Hold down the left mouse button and drag “**KidsBlock**” to the **Applications** folder.

![Img](./media/kidsblock-13.png)

4\. While “**KidsBlock**” is being copied to the **Applications** folder, a “**Security Alert**” dialog may appear.

![Img](./media/kidsblock-14.png)

![Img](./media/kidsblock-15.png)

5\. Click the computer’s “**Settings**”, find and click “**Privacy & Security**”, then find and click “**Open Anyway**”. The “ **Open “KidsBlock”?**” dialog will appear. Finally, click the “**Open Anyway**” button.

![Img](./media/kidsblock-16.png)

![Img](./media/kidsblock-17.png)

6\. The “**Privacy & Security**” dialog will appear. Enter the “**Administrator username**” and “**Password**” in the dialog, then click the “**OK**” button.

![Img](./media/kidsblock-18.png)

7\. After a short while, the Kidsblock IDE page will open.

## 7.2.3 How to Use KidsBlock

⚠️ **Important note:** The instructions below use Windows as an example; macOS users can follow them as well.

### 7.2.3.1 Selecting a Device

⚠️ **Important:** The device used in this kit is Smart home ESP32. Refer to the following instructions for how to import the Smart home ESP32 device. The process is similar for importing other devices (or development boards).

1\. Make sure the ESP32 main control board is connected to the computer, then double-click the “**KidsBlock**” icon ![Img](./media/KidsBlock.png) to open KidsBlock.

![Img](./media/a36.png)

2\. Click ![Img](./media/Equip.png).

3\. This tutorial uses the Smart home ESP32 device, so click to select the “**Smart home ESP32**” device, as shown below:

![Img](./media/Equip-3.png)

4\. Connect to the serial port (COM30), then click ![Equip-4](media/Equip-4.png).

5\. Then click “**Back to Editor**” to return to the code editing area, as shown below:

![Img](./media/Equip-5.png)

### 7.2.3.2 Software Interface Overview

Understanding the KidsBlock software interface will help you learn to program, as shown below:

![Img](./media/Equip-7.png)

![Img](./media/Equip-8.png)

### 7.2.3.3 Adding KidsBlock Libraries

⚠️ **Important note:** If you write experiment code by dragging code blocks yourself, you must add the “Web Editor PRO” and “Voice Recognition Module” libraries as shown below. If you directly import the example code we provide, you do not need to add these libraries, and you can skip this step.

As shown below, click ![Img](./media/Extension.png) in the lower-left corner of the KidsBlock IDE to open the Extensions interface.

First click “**AI**”, then find and click the “**Voice Recognition Module**” device. The Voice Recognition Module library will then be added.

![Img](./media/PRO01.png)

Click ![Img](./media/Return.png) to return to the programming interface. The successfully added “Voice Recognition Module” library will appear in the code blocks panel on the left side of the KidsBlock IDE.

![Img](./media/web-editing00.png)

### 7.2.3.4 Writing and Uploading Code

（**The upload procedure for example code in subsequent tutorials is the same; you can refer to this section.**）

Make sure the ESP32 main control board is connected to the computer, then double-click the “ **KidsBlock** ” icon to open KidsBlock.

**Method ①:** Write code by dragging code blocks directly into the code editing area, as shown below:

![Img](./media/Equip-9.png)

After writing the code, save it to your computer by clicking “**File**” --> “**Save to Computer**”, as shown below:

![Img](./media/Equip-10.png)

Click ![Img](./media/upload.png) to upload the code to the ESP32 main control board.

**Method ②:** Open code that has already been written and saved on your computer.

Click “**File**” --> “**Upload from Computer**”, then select the path where the KidsBlock(Scratch)_code is saved, and open the code file, as shown below:

![Img](./media/Equip-12.png)

![Img](./media/Equip-13.png)

After opening the code file, you need to connect to the serial port manually.

![Img](./media/Equip-14.png)

Then click “**Back to Editor**” to return to the code editing area, as shown below:

![Img](./media/Equip-5.png)

Click ![Img](./media/upload.png) to upload the code to the ESP32 main control board, The yellow LED on the smart home device will now start blinking.
