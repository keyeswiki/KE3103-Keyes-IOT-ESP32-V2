## 9.2.1 Downloading the Mixly IDE

[Click to download the Mixly IDE](https://www.keyesrobot.cn/zh-cn/latest/docs/Download_Center/Download_Center.html#mixly).

## 9.2.2 Overview of the Mixly IDE

Double-click “**Mixly.exe**” to open the Mixly software, as shown below:

![Img](./media/Mixly2-7.png)

**Languages:**

Mixly supports multiple languages. In the interface below, click ![Img](./media/Set-up1.png) to open the personalization settings page. 

![Img](./media/Mixly2-13.png)

Find and click “**Arduino ESP32**” to enter the Mixly programming interface. The software interface is shown below:

![Img](./media/Mixly2-8.png)

Overall, the Mixly software interface is divided into four areas:

![Img](./media/Mixly2-10.png)

![Img](./media/Mixly2-11.png)

1\. The area on the left is the block palette, which contains all the program blocks available in Mixly. They are broadly divided into the following categories according to their functions: “Input/Output,” “Control,” “Math,” “Logic,” “Text,” “Arrays,” “Variables,” “Functions,” “Serial,” “Sensors,” “Actuators,” “Displays,” “Communication,” “Storage,” and “Network.” Each category is represented by blocks of a different color. The blocks in each category are described in Appendix A.

2\. To the right of the block palette is the program workspace. Blocks from the palette can be dragged and dropped into the workspace, where they are assembled into program blocks with a specific logic. This area is similar to the code editor in a text-based programming environment. A trash can is located in the lower-right corner; drag blocks into it to delete them. Above the trash can are three circular buttons for zooming in, zooming out, and centering the workspace.

3\. Above the block palette and program workspace is the basic functions area, similar to the menu area in general-purpose software. It includes buttons found in many software applications, such as “New,” “Open,” “Save,” “Save As,” “Export Library,” and “Manage Libraries,” as well as buttons used in hardware programming software, such as “Compile,” “Upload,” “Board Selection,” “Serial Port,” and “Serial.”

![Img](./media/Mixly2-1111.png)![Img](./media/Mixly2-11111.png)

4\. The bottom of the interface is the message area, which displays relevant information while the software compiles and uploads. You can use these messages to troubleshoot problems that occur during compilation and upload.

There is a ![Img](./media/Mixly2-14.png) button at the upper-right of the interface. Click it to switch to code-only view, as shown below:

![Img](./media/Mixly2-15.png)

Mixly combines visual programming with text-based programming. Being able to display only code or only visual blocks would be limiting. Mixly can display the code and visual blocks together on screen using a button at the upper-right of the interface. Click the ![Img](./media/Mixly2-16.png) button, as shown below:

![Img](./media/Mixly2-17.png)

The corresponding code will now appear to the right of the program workspace. This code corresponds to the blocks in the workspace and changes as the blocks change, but it cannot be edited. The left-pointing arrow button at the far right of the interface also changes to a right-pointing arrow.

⚠️ **Note: For more information about Mixly, click the link:** [https://mixly.readthedocs.io/zh-cn/latest/](https://mixly.readthedocs.io/zh-cn/latest/) .

## 9.2.3 Adding Mixly Libraries (**Important**)

⚠️ **Note: Mixly libraries must be added; otherwise, the example code for the related blocks later in this guide will not open.**

**Important:** The Mixly libraries are provided in the **Mixly Resources** folder. Download and install the libraries.

![Img](./media/Mixly2-18.png)

After installing Mixly, click **Arduino ESP32** to open the code editor. Click “**Settings**” in the upper-right corner, then click “**Manager**” to open the library import interface, as shown below:

![Img](./media/Mixly2-11111.png)

In the library import interface, first click “ **Import** ”, then click ![Img](./media/Mixly2-20.png) to browse to the location of the library files. Find and select the **index.xml** library file, then click “ **OK** ”. The library will begin importing, and after a short while the message “**Import successful**” will appear, indicating that the library was imported successfully, as shown below:

![Img](./media/Mixly2-21.png)

![Img](./media/Mixly2-22.png)

Click “**Manage**” to see the successfully added library, as shown below:

![Img](./media/Mixly2-24.png)

Close the library import window. The library you just added will appear on the left side of the code editor, as shown below:

![Img](./media/Mixly2-25.png)

Use the same method described above to add the library for the **smart voice module**. After adding all the libraries, you can see them in the module bar on the left side of the Mixly IDE.

![Img](./media/ABC12.png)

## 9.2.4 Writing and Uploading Code 

⚠️ **Important: The upload steps are the same for the example code that follows; you can refer to this procedure.**

Make sure the ESP32 board is connected to the computer, then double-click the “ **Mixly.exe**” icon to open Mixly.

![](./media/a36.png)

Method ①: Drag blocks directly into the program workspace to write code. Select pin **IO12**, as shown below:

![Img](./media/Mixly2-26.png)

After writing the code, save it to your computer. Click “ **File** ”-->“ **Save As** ”, as shown below:

![Img](./media/Mixly2-27.png)

Select the ESP32 board type “ **ESP32 Dev Moduel** ” and the serial port (COM3) (**Note: The serial port differs from computer to computer**). (**Note:** The corresponding serial port will appear only after you connect the ESP32 board to the computer with a USB cable.), as shown below:

![Img](./media/Mixly2-28.png)![Img](./media/Mixly2-29.png)

Click ![Img](./media/upload2.png) to upload the code to the ESP32 board, You can see that the yellow LED on the smart home device is lit.

Method ②: Open code that has already been written on your computer  

Extract the archive containing the code files we provided, then save the extracted code folder somewhere convenient. We provide all the code files required for this course; save them somewhere convenient. This course uses the D drive as an example, with the files located at <u>D:Mixly Resources\Mixly_Code</u>. (**You can use another drive, as long as it is convenient to import the example code**)

Click “ **File** ” --> “ **Open** ”, then browse to the location where you saved the code, select the code file, and open it, as shown below:

![Img](./media/Mixly2-1111.png)

![Img](./media/Mixly2-32.png)

![Img](./media/Mixly2-33.png)

After opening the code file, manually select the ESP32 board type “ **ESP32 Dev Moduel** ” and the serial port (COM3) (**Note: The serial port differs from computer to computer**) (**Note:** The corresponding port will appear only after you connect the ESP32 board to the computer with a USB cable.), as shown below:

![Img](./media/Mixly2-28.png)![Img](./media/Mixly2-29.png)

Click ![Img](./media/upload2.png) to upload the code to the ESP32 board. You can now see the yellow LED on the smart home device blinking.
