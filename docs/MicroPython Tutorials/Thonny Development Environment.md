### 8.2.1 Download and Install Thonny IDE (Important)

Thonny is a free, open-source software platform. It is lightweight, has a simple interface, is easy to use, and offers a rich set of features, making it a suitable Python IDE for beginners. In this tutorial, we use this IDE to develop for ESP32 throughout the course. Thonny supports multiple operating systems, including Windows, Mac OS, and Linux.

#### 8.2.1.1 Download and Install Thonny

Thonny is a free, open-source software platform. It is lightweight, has a simple interface, is easy to use, and offers a rich set of features, making it a suitable Python IDE for beginners. In this tutorial, we use the Thonny IDE to develop for ESP32 throughout the course. Thonny supports multiple operating systems, including Windows, Mac OS, and Linux.

(1) Software downloads and open-source code repository

- Thonny official website: [https://thonny.org](https://thonny.org) 

  Please select and download the version that matches your operating system.

  You can also use the installation packages we provide:

- Windows:

  Link: [https://pan.baidu.com/s/1LNCP-fBc-P_SrdiMuaeijg?pwd=te7y](https://pan.baidu.com/s/1LNCP-fBc-P_SrdiMuaeijg?pwd=te7y) Extraction code: te7y

- Mac:

  Link: [https://pan.baidu.com/s/1Qd7ShCmdWUlR7KQJ7kyzCA?pwd=ee41](https://pan.baidu.com/s/1Qd7ShCmdWUlR7KQJ7kyzCA?pwd=ee41) Extraction code: ee41

 **<span style="color: rgb(255, 0, 65);">Note: This tutorial uses version 4.1.7. Please use the same version to avoid code compatibility issues.</span>**

![img](./media/1101.png)



(2) Double-click ![1103](media/1103.png) with the left mouse button, then select **Install for all users**. You can also select Install for me only.

![img](./media/1104.png)

(3) If you are not familiar with installing computer software, keep clicking **Next** until the installation is complete.

![img](./media/1105.png)

![img](./media/1106.png)

(4) Thonny installation path. Keep the default path and click **Next** to continue. To choose a different folder, click <strong>Browse...</strong>.

![img](./media/1107.png)

(5) The program will create shortcuts in the Start Menu folder shown below. Keep the default folder and click **Next** to continue. To choose a different folder, click **Browse...**.

![img](./media/1108.png)

(6) Select **Creak desktop icon** to create a desktop shortcut.

![img](./media/1109.png)

(7) Click **Install** to install the software. Wait for the installation to complete.

![img](./media/1110.png)

(8) When installation is complete, click **Finish** to exit the installer.

![img](./media/1111.png)

---

### 8.2.2 Basic Thonny Configuration and Introduction

#### 8.2.2.1 Basic Thonny Configuration

(1) Double-click the Thonny desktop icon ![img](./media/2101.png) to open the language selection and initial setup screen.

![img](./media/2102.png)

Then click **Let's go!** to finish the setup.

(2) Click **View** and check **Shell** and **Files** 

![img](./media/1205.png)

---

#### 8.2.2.2 Introduction to Thonny

(1) Toolbar overview

![img](./media/1301.png)

|                      Button                       |       Function        |
| :---------------------------------------------: | :---------------: |
| ![img](./media/1302.png)  |       New        |
| ![img](./media/1303.png)  |      Open...      |
| ![img](./media/1304.png)  |       Save        |
| ![img](./media/1305.png)  |   Run current script    |
| ![img](./media/1306.png)  |   Debug current script    |
| ![img](./media/1307.png) |       Step over        |
| ![img](./media/1308.png)  |       Step into        |
| ![img](./media/1309.png)  |       Step out        |
| ![img](./media/1310.png)  |     Resume execution      |
| ![img](./media/1311.png)  | Stop/restart backend process |

(2) Interface overview

![img](./media/1312.png)

---

### 8.2.3 Flashing Firmware (<span style="color: rgb(255, 76, 65);">Important</span>)

To run Python programs on the ESP32 board, we first need to flash the firmware to the ESP32 board.

#### 8.2.3.1 Download MicroPython Firmware

The firmware used in this tutorial is: **esp32-20210902-v1.17.bin**. This version of the firmware is also included in our resources, at the path shown below. (<span style="color: rgb(255, 76, 65);">Note: The example assumes that the **MicroPython resources\MicroPython_library files** folder has been moved to drive D:. You can copy and paste the downloaded **MicroPython resources** folder to drive D:.</span>)

![img](./media/4102.png)

#### 8.2.3.2 Flashing MicroPython Firmware

(1) Connect the ESP32 board to the computer using a USB cable.

![img](./media/4103.png)

(2) Open Thonny, click **Run**, and select **Configure interpreter**.

![4105](media/4105.png)

On the interpreter page, make the selections shown below (the COM port number depends on your computer), **then click Install or update MicroPython (esptool)**.

![4106](media/4106.png)

As shown below, browse to the location where the firmware is stored and select **esp32-20210902-v1.17.bin**.

![4107](media/4107.png)

Click **Install** and wait for the installation-complete message.

![4108](media/4108.png)

![4109](media/4109.png)

(3) When installation is complete, click **Close**.

![4110](media/4110.png)

Click **OK**.

(5) Click the ![1311](./media/1311.png)**Stop/restart backend process** button. Everything is now ready.

---

### 8.2.4 Adding MicroPython Libraries (<span style="color: rgb(255, 76, 65);">Important</span>)

Some projects require additional libraries. Here, we will upload these libraries to the ESP32 board so that we can run the code directly.

1\. Connect the ESP32 board to your computer using a Micro USB data cable.

![Img](./media/4103.png)

2\. Open Thonny IDE and click “**View** -> **Files**” in the top menu bar.

3\. Navigate to the previously downloaded **MicroPython resources** folder, then open the **MicroPython_library files** folder.
(<span style="color: rgb(255, 76, 65);">Note: The example assumes that the **MicroPython resources\MicroPython_library files** folder has been moved to drive D:. You can copy and paste the downloaded **MicroPython resources** folder to drive D:.</span>)

![Img](./media/5306.png)

4\. Select the **i2c_lcd\.py** file in the <span style="color: rgb(255, 76, 65);">MicroPython_library files</span> folder, right-click **i2c_lcd\.py**, and select “**<span style="color: rgb(255, 76, 65);">Upload to/</span>**”. The **i2c_lcd\.py** file will then be uploaded to the “**MicroPython device**” drive.

![Img](./media/5307.png)

5\. You will see the file you just uploaded to the “**MicroPython device**” drive.

![Img](./media/5308.png)

6\. Use the same method to upload the remaining library files to the “**MicroPython device**” drive.

7\. You will then see all the files you just uploaded to the “**MicroPython device**” drive.

![Img](./media/5309.png)

**<span style="color: rgb(255, 76, 65);">Important:</span>** If you find that you no longer need certain library files after adding them, you can delete them. The example here uses the **i2c_lcd\.py** library file. In general, library files added in the tutorial for a particular kit project do not need to be deleted.

![Img](./media/5314.png)