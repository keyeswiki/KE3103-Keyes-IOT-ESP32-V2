
## 6.2.1 Introduction to the Arduino IDE

The Arduino IDE is an integrated development environment designed specifically for Arduino hardware. It is known for its beginner-friendly interface and powerful open-source support. This tool not only simplifies the programming process and lowers the barrier to development, but also provides beginners with an accessible learning platform.

The Arduino IDE has a clean, intuitive user interface and supports features such as syntax highlighting and autocomplete, making programming easier and more enjoyable. More importantly, it is open source, which means users can freely access, modify, and distribute the code, greatly expanding the possibilities for development.

For beginners, the Arduino IDE provides a wealth of tutorials, example code, and community support to help them get started quickly and solve practical problems. Its open-source nature also means that users can refer to and learn from other people's code, accelerating their own learning.

In short, with its beginner-friendly interface and powerful open-source support, the Arduino IDE has become an indispensable tool for Arduino developers. Beginners and professionals alike can benefit from it.



## 6.2.2 Getting started with Arduino

**Important: This tutorial uses Arduino IDE version 2.3.6. If you are using another version, we cannot guarantee that the example code provided in this tutorial will compile and upload successfully.** 

Visit here to [Getting started with Arduino](https://docs.keyestudio.com/projects/Arduino/en/latest/).

## 6.2.3 Arduino IDE overview

![](media/a35.png)

1\. “File”: The menu includes options such as creating a new sketch, opening a program, opening recently used code, opening example code, closing the IDE, saving code, preferences, and advanced settings.

2\. “Edit”: The menu includes options such as copy, paste, auto-format, and font size. These are generally operated using keyboard shortcuts. (We recommend getting into the habit of using shortcuts; with practice, they will become second nature.)

3\. “Sketch”: Common options in this menu include verifying/compiling code, uploading code, and including libraries.

4\. “Tools”: Common options in this menu include selecting a board and selecting a port. Both are important.

5\. “Help”: Click here to view the IDE version and official reference documentation.

6\. “Serial Plotter”: Displays serial data as a line graph.

7\. “Serial Monitor”: Displays the data you want to view.

8\. Verify program button.

9\. Verify and upload program button.

10\. “Sketchbook”: You can create sketches here, and you can also sync and edit them with Arduino Cloud.

11\. “Board Manager”: Add or remove boards.

12\. “Library Manager”: Add or remove libraries.

13\. “Debug”: Monitor code and use breakpoints for debugging.

14\. Search box.

15\. Code editor.

16\. IDE notification area (shows upload errors or success) and Serial Monitor display area.

This concludes the Arduino IDE overview. Next, learn how to add libraries to the Arduino IDE. If no library is added, the IDE will report an error.

## 6.2.4 Installing the ESP32 board (**Important**)

⚠️ **Important: Customers in mainland China may need to use a VPN to download and install the ESP32 board package due to network speed. This can make downloading the ESP32 board package easier.**

### 6.2.4.1 Windows

We found that the ESP32 board option is missing under “**Tools**” > “**Board**” in the Arduino IDE because the ESP32 board package has not been added. Let's add it to the Arduino IDE.

![a30](./media/a30.png)

**Follow these steps to install the ESP32 board package:**

1\. First, open the Arduino IDE.

2\. Click “**File** ——>**Preferences...**”. In **Additional Boards Manager URLs**, copy and paste the ESP32 board package URL, `https://espressif.github.io/arduino-esp32/package_esp32_index.json`, into the text box, then click “**OK**”.

![Img](./media/a30-2.png)

![Img](./media/a30-3.png)

![Img](./media/a30-4.png)

3\. Then click “**OK**” again.

4\. Click the small board icon on the left to open the board options.

![a32](./media/a32.png)

5\. Search for “**ESP32**” in the board search box and click to install the latest version. The installation progress appears in the lower-right corner. Wait a few minutes for the installation to finish. **Keep your network connection stable during installation. If the installation fails, repeat the steps above to reinstall the board package.**

⚠️ **<span style="color: rgb(255, 76, 65);">Note: This tutorial uses ESP32 board package version 3.2.1. Use the same version to avoid code compatibility issues.</span>**

![Img](./media/A.png)

⚠️ **Important: If network problems prevent you from downloading and installing the ESP32 board package, we also provide a compressed ESP32 board package.** **Download the compressed ESP32 board package here:** [https://pan.baidu.com/s/1viH2O8LUy2fRjlu7OZwXyw](https://pan.baidu.com/s/1viH2O8LUy2fRjlu7OZwXyw) 

**Extraction code: KEYE**

**After downloading the compressed package, extract it and add the extracted ESP32 board folder using the path below. The ESP32 board package must be stored at the following location for the installation to be recognized.**

- **Windows**: The path is C:\Users\your user name\AppData\Local\Arduino15\packages . AppData is a hidden folder. To see it, enable “Show hidden files, folders, and drives” in Folder Options.

⚠️ **Reminder:** “your user name” in the path above refers to the user name set up on your computer. If you did not set one, it is usually Administrator.

- **macOS**: Located at ~/Library/Arduino15/packages. Library is also a hidden folder. You can access it by pressing Command + Shift + G in “**Finder**” and entering the path.

- **Linux**: Located at ~/.arduino15/packages .

6\. After installation is complete, restart the Arduino IDE, then click “**Tools**” → “**Board:**” to see the installed ESP32 board. 

### 6.2.4.2 macOS

We found that the ESP32 board option is missing under “**Tools**” > “**Board**” in the Arduino IDE because the ESP32 board package has not been added. Let's add it to the Arduino IDE.

![a30](./media/a30.png)

**Follow these steps to install the ESP32 board package:**

1\. First, open the Arduino IDE and click “**Arduino IDE** ——>**Preferences...**”. In **Additional Boards Manager URLs**, copy and paste the ESP32 board package URL, `https://espressif.github.io/arduino-esp32/package_esp32_index.json`, into the text box, then click “**OK**”.

![Img](./media/ba01.png)

![a30-3](media/a30-3.png)

![a30-4](media/a30-4.png)

3\. Then click “**OK**” again.

4\. Click “**Tools**” ——> “**Board**” ——> “**Boards Manager...**”.

![Img](./media/ba05.png)

5\. Search for “**ESP32**” in the board search box and click to install the latest version. The installation progress appears in the lower-right corner. Wait a few minutes for the installation to finish. **Keep your network connection stable during installation. If the installation fails, repeat the steps above to reinstall the board package.**

⚠️ **<span style="color: rgb(255, 76, 65);">Note: This tutorial uses ESP32 board package version 3.2.1. Use the same version to avoid code compatibility issues.</span>**

6\. After installation is complete, restart the Arduino IDE, then click “**Tools**” → “**Board:**” to see the installed ESP32 board. 


## 6.2.5 Introduction to basic Arduino code

For more detailed explanations, see the official reference: [Language Reference | Arduino Documentation](https://docs.arduino.cc/language-reference/)

---------------