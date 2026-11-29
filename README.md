# PSOC&trade; Control C3 MCU: emUSB-Device - HID generic application

This code example demonstrates the usage of the emUSB-Device middleware stack to configure the USB block in a supported Infineon MCU as a generic human interface device (HID), which takes help from an external HID software tool to send in the generic HID inputs which it then relays back.

[View this README on GitHub.](https://github.com/Infineon/mtb-example-ce242882-usb-device-hid-generic)

[Provide feedback on this code example.](https://yourvoice.infineon.com/jfe/form/SV_1NTns53sK2yiljn?Q_EED=eyJVbmlxdWUgRG9jIElkIjoiQ0UyNDI4ODIiLCJTcGVjIE51bWJlciI6IjAwMi00Mjg4MiIsIkRvYyBUaXRsZSI6IlBTT0MmdHJhZGU7IENvbnRyb2wgQzMgTUNVOiBlbVVTQi1EZXZpY2UgLSBISUQgZ2VuZXJpYyBhcHBsaWNhdGlvbiIsInJpZCI6ImRhdmlkLnp1b0BpbmZpbmVvbi5jb20iLCJEb2MgdmVyc2lvbiI6IjEuMC4xIiwiRG9jIExhbmd1YWdlIjoiRW5nbGlzaCIsIkRvYyBEaXZpc2lvbiI6Ik1DRCIsIkRvYyBCVSI6IklDVyIsIkRvYyBGYW1pbHkiOiJQU09DIn0=)


## Requirements

- [ModusToolbox&trade;](https://www.infineon.com/modustoolbox) v3.8 or later
- Board support package (BSP) minimum required version for:
   - KIT_PSC3M6_EVAL: v1.0.0
- Programming language: C
- Associated parts: [PSOC&trade; Control C3 MCU](https://www.infineon.com/products/microcontroller/32-bit-psoc-arm-cortex/32-bit-psoc-control-arm-cortex-m33-mcu) parts


## Supported toolchains (make variable 'TOOLCHAIN')

- GNU Arm&reg; Embedded Compiler v14.2.1 (`GCC_ARM`) – Default value of `TOOLCHAIN`
- Arm&reg; Compiler v6.22 (`ARM`)
- IAR C/C++ Compiler v9.50.2 (`IAR`)

**Note:** For the IAR C/C++ Compiler and the Arm&reg; Cortex&reg;-M33 CPU, only the `softfp` and `hardfp` floating-point ABI variants are supported; `softfloat` is not supported. Use the `VFP_SELECT` make variable in the *Makefile* to select between `softfp` and `hardfp`.


## Supported kits (make variable 'TARGET')

- [PSOC&trade; Control C3M6 Evaluation Kit](https://www.infineon.com/evaluation-board/KIT-PSC3M6-EVAL) (`KIT_PSC3M6_EVAL`) – Default value of `TARGET`


## Hardware setup 

This example uses the board's default configuration. See the kit user guide to ensure that the board is configured correctly.


## Software setup

See the [ModusToolbox&trade; tools package installation guide](https://www.infineon.com/ModusToolboxInstallguide) for information about installing and configuring the tools package.

Install a terminal emulator if you do not have one. Instructions in this document use [Tera Term](https://teratermproject.github.io/index-en.html).


## Using the code example


### Create the project

The ModusToolbox&trade; tools package provides the Project Creator as both a GUI tool and a command line tool.

<details><summary><b>Use Project Creator GUI</b></summary>

1. Open the Project Creator GUI tool

   There are several ways to do this, including launching it from the dashboard or from inside the Eclipse IDE. For more details, see the [Project Creator user guide](https://www.infineon.com/ModusToolboxProjectCreator) (locally available at *{ModusToolbox&trade; install directory}/tools_{version}/project-creator/docs/project-creator.pdf*)

2. On the **Choose Board Support Package (BSP)** page, select a kit supported by this code example. See [Supported kits](#supported-kits-make-variable-target)

   > **Note:** To use this code example for a kit not listed here, you may need to update the source files. If the kit does not have the required resources, the application may not work

3. On the **Select Application** page:

   a. Select the **Application(s) Root Path** and the **Target IDE**

      > **Note:** Depending on how you open the Project Creator tool, these fields may be pre-selected for you

   b. Select this code example from the list by enabling its check box

      > **Note:** You can narrow the list of displayed examples by typing in the filter box

   c. (Optional) Change the suggested **New Application Name** and **New BSP Name**

   d. Click **Create** to complete the application creation process

</details>


<details><summary><b>Use Project Creator CLI</b></summary>

The 'project-creator-cli' tool can be used to create applications from a CLI terminal or from within batch files or shell scripts. This tool is available in the *{ModusToolbox&trade; install directory}/tools_{version}/project-creator/* directory.

Use a CLI terminal to invoke the 'project-creator-cli' tool. On Windows, use the command-line 'modus-shell' program provided in the ModusToolbox&trade; installation instead of a standard Windows command-line application. This shell provides access to all ModusToolbox&trade; tools. You can access it by typing "modus-shell" in the search box in the Windows menu. In Linux and macOS, you can use any terminal application.

The following example clones the "[emUSB-Device HID Generic](https://github.com/Infineon/mtb-example-ce242882-usb-device-hid-generic)" application with the desired name "USB-device-hid-generic" configured for the *KIT_PSC3M6_EVAL* BSP into the specified working directory, *C:/mtb_projects*:

   ```
   project-creator-cli --board-id KIT_PSC3M6_EVAL --app-id mtb-example-ce242882-usb-device-hid-generic --user-app-name USB-device-hid-generic --target-dir "C:/mtb_projects"
   ```

The 'project-creator-cli' tool has the following arguments:

Argument | Description | Required/optional
---------|-------------|-----------
`--board-id` | Defined in the <id> field of the [BSP](https://github.com/Infineon?q=bsp-manifest&type=&language=&sort=) manifest | Required
`--app-id`   | Defined in the <id> field of the [CE](https://github.com/Infineon?q=ce-manifest&type=&language=&sort=) manifest | Required
`--target-dir`| Specify the directory in which the application is to be created if you prefer not to use the default current working directory | Optional
`--user-app-name`| Specify the name of the application if you prefer to have a name other than the example's default name | Optional

<br>

> **Note:** The project-creator-cli tool uses the `git clone` and `make getlibs` commands to fetch the repository and import the required libraries. For details, see the "Project creator tools" section of the [ModusToolbox&trade; tools package user guide](https://www.infineon.com/ModusToolboxUserGuide) (locally available at {ModusToolbox&trade; install directory}/docs_{version}/mtb_user_guide.pdf).

</details>


### Open the project

After the project has been created, you can open it in your preferred development environment.


<details><summary><b>Eclipse IDE</b></summary>

If you opened the Project Creator tool from the included Eclipse IDE, the project will open in Eclipse automatically.

For more details, see the [Eclipse IDE for ModusToolbox&trade; user guide](https://www.infineon.com/MTBEclipseIDEUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mt_ide_user_guide.pdf*).

</details>


<details><summary><b>Visual Studio (VS) Code</b></summary>

Launch VS Code manually, and then open the generated *{project-name}.code-workspace* file located in the project directory.

For more details, see the [Visual Studio Code for ModusToolbox&trade; user guide](https://www.infineon.com/MTBVSCodeUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mt_vscode_user_guide.pdf*).

</details>


<details><summary><b>Arm&reg; Keil&reg; µVision&reg;</b></summary>

Double-click the generated *{project-name}.cprj* file to launch the Keil&reg; µVision&reg; IDE.

For more details, see the [Arm&reg; Keil&reg; µVision&reg; for ModusToolbox&trade; user guide](https://www.infineon.com/MTBuVisionUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mt_uvision_user_guide.pdf*).

</details>


<details><summary><b>IAR Embedded Workbench</b></summary>

Open IAR Embedded Workbench manually, and create a new project. Then select the generated *{project-name}.ipcf* file located in the project directory.

For more details, see the [IAR Embedded Workbench for ModusToolbox&trade; user guide](https://www.infineon.com/MTBIARUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mt_iar_user_guide.pdf*).

</details>


<details><summary><b>Command line</b></summary>

If you prefer to use the CLI, open the appropriate terminal, and navigate to the project directory. On Windows, use the command-line 'modus-shell' program; on Linux and macOS, you can use any terminal application. From there, you can run various `make` commands.

For more details, see the [ModusToolbox&trade; tools package user guide](https://www.infineon.com/ModusToolboxUserGuide) (locally available at *{ModusToolbox&trade; install directory}/docs_{version}/mtb_user_guide.pdf*).

</details>


## Operation

1. Connect the board to your PC using the provided USB cable through the KitProg3 or JLink USB connector

2. Open a terminal program and select the KitProg3 or JLink COM port. Set the serial port parameters to 8N1 and 115200 baud

3. Program the board using one of the following:

   <details><summary><b>Using Eclipse IDE</b></summary>

      1. Select the application project in the Project Explorer

      2. In the **Quick Panel**, scroll down, and click **\<Application Name> Program (KitProg3_MiniProg4)** or **\<Application Name> Program (JLink)**
   </details>


   <details><summary><b>In other IDEs</b></summary>

   Follow the instructions in your preferred IDE

   </details>


   <details><summary><b>Using CLI</b></summary>

     From the terminal, execute the `make program` command to build and program the application using the default toolchain to the default target. The default toolchain is specified in the application's Makefile but you can override this value manually:
      ```
      make program TOOLCHAIN=<toolchain>
      ```

      Example:
      ```
      make program TOOLCHAIN=GCC_ARM
      ```
   </details>

4. After programming, the application starts automatically. Confirm that "emUSB Device: HID generic application" is displayed on the UART terminal

   **Figure 1. Terminal output on program startup**

   ![](images/emusb-hid-device-initialization.png)

5. The user LED blinks at 1 Hz to indicate that the board is ready to be configured and used as an emUSB HID device

6. Connect the board to your PC from the PSOC&trade; Contorl C3 USB Device port (see the kit user guide for its location) via a USB-C cable

7. The user LED stops blinking to indicate that the USB HID device has been detected successfully

8. On the computer, open a terminal console and run the *usbhidtool* to send a few bytes. The tool requires the VID, PID, number of bytes to send, and data as input arguements. See the [USB-HID tool documentation](https://github.com/OpenAcousticDevices/USB-HID-Tool) or use the following example:

    **In Windows:**
    ```
    usbhidtool.exe 0x058B 0x0274 4 0xDE 0xAD 0xBE 0xEF
    ```

    **In Linux:**
    ```
    ./usbhidtool 0x058B 0x0274 4 0xDE 0xAD 0xBE 0xEF
    ```
    After writing to the device, you should see the same data written back to the terminal console.
    ```
    de ad be ef 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
    ```
 
    **Note:** The *usbhidtool* always sends 64 bytes to the device, independent of how many bytes provided. Any remaining data is written with zeros


## Debugging

You can debug the example to step through the code.


<details><summary><b>In Eclipse IDE</b></summary>

Use the **\<Application Name> Debug (KitProg3_MiniProg4)** or **\<Application Name> Debug (JLink)** configuration in the **Quick Panel**. For details, see the "Program and debug" section in the [Eclipse IDE for ModusToolbox&trade; user guide](https://www.infineon.com/MTBEclipseIDEUserGuide).


</details>


<details><summary><b>In other IDEs</b></summary>

Follow the instructions in your preferred IDE.

</details>


## Design and implementation

This code example intends to provide the functionality of a generic human interface device (HID) using the SEGGER emUSB-Device middleware library. The USB Implementers Forum has defined the human interface device (HID) class as an abstract USB class protocol which was developed for handling devices that would be used directly by users to control the operation of computer systems.

The firmware consists of a `main()` function and one separate application functions (`usbd_hid_init()` to implement the desired functionality. The main function is responsible for calling the relevant emUSB-Device middleware target APIs and application functions, such as `USBD_Init()` for the initialization of the emUSB-Device stack, and setting up the endpoint information for HID class. For more information regarding the usage of emUSB-Device target APIs, see the [emUSB-Device user guide](https://github.com/Infineon/emusb-device/blob/c021f17494cc8f26e4c23f27949faeea278db56a/docs/UM09001_emUSBD.pdf) (locally available at *<mtb_shared>/emusb-device/<version-tag>/docs*).

A report descriptor is a structure which is used to transmit the HID control data to and from an HID device. A report descriptor defines the format of a report and is composed of report items that define one or more top-level collections. Each collection defines one or more HID reports. Usages are a part of HID report descriptors which is used to indicate the vendor's suggested use for a specific control or a group of controls. The usage of an HID application is defined using a usage page ID.

This example uses the usage table for a generic USB device. See the USB Specification and the HID Usage Tables guide for detailed information about HID input, output, and feature reports.

The `usbd_hid_init()` application function utilizes `usb_hid_generic_report` to capture the generic HID description of the emUSB-Device and set up the USB device endpoint. The generic USB-HID report in `usb_hid_generic_report` is generated using the following documents and HID descriptor tool given by the [USB Implementers Forum](https://www.usb.org/) (USB-IF) on their website.

 Name | Description
------|------------
[HID Spec Definition](https://www.usb.org/sites/default/files/hid1_11.pdf) | Device class definition for human interface devices (HID) firmware specification (5/27/2001), version 1.11
[HID Usage Tables](https://www.usb.org/sites/default/files/hut1_3_0.pdf) | HID Usage Tables for universal serial bus (USB) version 1.3
[HID Descriptor Tool](https://www.usb.org/document-library/hid-descriptor-tool)| Generic HID descriptor tool by USB Implementers Forum

The firmware then configures the device information required for enumeration using the `USBD_SetDeviceInfo()` target API. After the USB core configuration is complete, the `USBD_Start()` target API is called to initiate a hardware attach and update the endpoint configuration. The main loop is where the USB device waits to be configured. The user LED blinks at 1 Hz to indicate the wait state.

When the USB cable is connected to the device, the host will start enumeration of the device and the device will function as a generic USB HID device that echoes the generic HID inputs to the terminal using the `USBD_HID_Read()` and `USBD_HID_Write()` target APIs to read and write HID data, respectively.


### Resources and settings

**Table 1. Application resources**

 Resource  |  Alias/object           |    Purpose
 :-------- | :---------------------- | :------------
 USB  | usb_0_obj               | USB device block configured with generic HID descriptor
 UART | cy_retarget_io_uart_obj | UART HAL object used by retarget-io for Debug UART port
 GPIO | CYBSP_USER_LED          | User LED

<br>


## Related resources

Resources  | Links
-----------|----------------------------------
Documentation | [PSOC&trade; Control C3 MCU documents](https://documentation.infineon.com/psoccontrolc3/docs/kfc1732622054982)
Development kits | [PSOC&trade; Control C3 development kits](https://documentation.infineon.com/psoccontrolc3/docs/yyw1732688626489)
Tools, BSPs, libraries, and code examples | [ModusToolbox&trade;](https://documentation.infineon.com/modustoolbox/) – ModusToolbox&trade; software is a collection of easy-to-use libraries and tools enabling rapid development with Infineon MCUs for applications ranging from wireless and cloud-connected systems, edge AI/ML, embedded sense and control, to wired USB connectivity using PSoC&trade; Industrial/IoT MCUs, AIROC&trade; Wi-Fi and Bluetooth&reg; connectivity devices, XMC&trade; Industrial MCUs, and EZ-USB&trade;/EZ-PD&trade; wired connectivity controllers. ModusToolbox&trade; incorporates a comprehensive set of BSPs, HAL, libraries, configuration tools, and provides support for industry-standard IDEs to fast-track your embedded application development

<br>


## Other resources

Infineon provides a wealth of data at [www.infineon.com](https://www.infineon.com) to help you select the right device, and quickly and effectively integrate it into your design.


## Document history

Document title: *CE242882* - *PSOC&trade; Control C3 MCU: emUSB-Device - HID generic application*

 Version | Description of change
 ------- | ---------------------
 1.0.0   | New code example
 1.0.1   | Documentation update

<br>


All referenced product or service names and trademarks are the property of their respective owners.

The Bluetooth&reg; word mark and logos are registered trademarks owned by Bluetooth SIG, Inc., and any use of such marks by Infineon is under license.

PSOC&trade;, formerly known as PSoC&trade;, is a trademark of Infineon Technologies. Any references to PSoC&trade; in this document or others shall be deemed to refer to PSOC&trade;.

---------------------------------------------------------

(c) 2026, Infineon Technologies AG, or an affiliate of Infineon Technologies AG. All rights reserved.
This software, associated documentation and materials ("Software") is owned by Infineon Technologies AG or one of its affiliates ("Infineon") and is protected by and subject to worldwide patent protection, worldwide copyright laws, and international treaty provisions. Therefore, you may use this Software only as provided in the license agreement accompanying the software package from which you obtained this Software. If no license agreement applies, then any use, reproduction, modification, translation, or compilation of this Software is prohibited without the express written permission of Infineon.
<br>
Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A SPECIFIC USE/PURPOSE OR MERCHANTABILITY. Infineon reserves the right to make changes to the Software without notice. You are responsible for properly designing, programming, and testing the functionality and safety of your intended application of the Software, as well as complying with any legal requirements related to its use. Infineon does not guarantee that the Software will be free from intrusion, data theft or loss, or other breaches (“Security Breaches”), and Infineon shall have no liability arising out of any Security Breaches. Unless otherwise explicitly approved by Infineon, the Software may not be used in any application where a failure of the Product or any consequences of the use thereof can reasonably be expected to result in personal injury.
