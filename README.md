# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

## BLE Sniffer for Sensors Connectivity using MCXW236B Click and FRDM-MCXN947
<strong>System Architecture Overview</strong>

The **BLE Sniffer application** consists of two tightly integrated software components:

1. **Firmware on the FRDM-MCXN947 Development Board**  
   This firmware serves as the host controller and manages bidirectional communication with the BLE radio module (MCXW236B) via a dedicated serial manager. It transmits a precise sequence of Host Controller Interface (HCI) commands over UART to configure the MCXW236B Click Board as a **Bluetooth Low Energy (BLE) sniffer** operating in **GAP Central node**. Once configured, the firmware continuously receives raw HCI event blocks from the Click Board, enabling the host to capture and process BLE traffic for further decoding and analysis.

2. **HCI Firmware on the MCXW236B Click Board**  
   The Click Board runs a dedicated HCI image that enables it to function as a **BLE packet capture device**. It behaves as an **HCI black box**, meaning it does not interpret or process BLE traffic internally but instead forwards raw HCI event data to the host for decoding.

**Data Flow and Processing**
- The FRDM-MCXN947 board receives raw HCI event packets from the MCXW236B Click Board.
- These packets are **aggregated and parsed** to extract relevant sensor data using a custom decoding layer.
- Non-sensor or malformed data is **filtered out** to optimize processing and visualization.
- The decoded data is structured according to the **SBDT (Sensor Beacon Data Types)** specification, which maximizes the utility of the **31-byte BLE advertising payload** by encoding multiple sensor readings efficiently.

**Software Deployment**
- The source code provided targets the **FRDM-MCXN947 board**, including the serial manager, HCI command sequences, and data parsing logic.
- The **HCI firmware image** for the MCXW236B Click Board must be generated separately using the **MCXW236B SDK** on Visual Studio Code (latest version). Refer to the **TBD section** for detailed instructions on building and flashing the HCI image.

**Graphical User Interface**
- The main GUI of the BLE Sniffer application was developed using **GUI Guider**, a visual design tool for embedded UIs.
- The GUI displays real-time sensor data captured via BLE, including voltage and temperature readings, and provides controls for initiating single or continuous conversions.


#### Boards: FRDM-MCXN947, FRDM-MCXW23 or MCXW236B-CLICK 
#### Accessories: NXP_LCD_PAR_S035
#### Categories: Sensor, Graphics, Wireless Connectivity, RTOS, Tools
#### Peripherals: Bluetooth, CLOCKS, DISPLAY, GPIO, UART, SENSOR
#### Toolchains: MCUXpresso IDE, VS Code

## Table of Contents
1. [Software](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Results](#step4)
5. [FAQs](#step5) 
6. [Support](#step6)
7. [Release Notes](#step7)

## 1. Software<a name="step1"></a>
- [MCUXpresso IDE v24.12.148 or later](https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/mcuxpresso-integrated-development-environment-ide:MCUXpresso-IDE)
- [MCXUpresso SDK 24.12.00 for FRDM-MCXN947](https://mcuxpresso.nxp.com/en/builder?hw=FRDM-MCXN947)
- [Visual Studio Code (latest) with MCUXpresso extension for MCXW236B](https://code.visualstudio.com/download)

**The following steps will guide you through setting up the software environment.**<br>
- Download MCUXPresso and install it following the installer instructions.<br> 
- Download the FRDM-MCXN947 SDK and install it in MCUXPresso by draging and droping SDK zip into **"Installed SDK"** view into MCUXpresso IDE.<br>
- Download Visual Studio Code (target your Operating System) and install it following the installer instruction.<br>
- Download and install Git v2.39.0 or later (for cloning and running west commands).<br>

### 1.1 MCXW23 Software Environment Overview
The Software environment for the MCXW23 MCU is VS Code. Please consider also the [Getting started with MCUXpresso for Visual Studio Code](https://www.nxp.com/design/design-center/training/TIP-GETTING-STARTED-WITH-MCUXPRESSO-FOR-VS-CODE) as a starting point for VS Code.

The build system uses `cmake` and `gcc` for ARM. For more details, please refer to the [mcuxsdk repository](https://mcuxpresso.nxp.com/mcuxsdk/latest/html/gsd/repo.html).

For debugging, software download and development purpose, [VS Code with MCUXpresso plugin](https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/mcuxpresso-for-visual-studio-code:MCUXPRESSO-VSC) and [Segger Jlink version 8.44a or newer](https://www.segger.com/downloads/jlink/) needs to be installed. 

In addition to the presented software, the following SDK example applications are required:

```- ble_controller/hci_bb/hci_bb_mcxw23 (SDK example for MCXW236B Click board)```

- Additional resources: GitHub SDK for Bluetooth Wireless platforms - [details](https://community.nxp.com/t5/Wireless-Connectivity-Knowledge/MCUXSDK-How-to-use-GitHub-SDK-for-KW4x-MCXW7x-MCXW2x/ta-p/2133360) . Below a screenshot for SDK project selection:

![sdk_example](images/sdk_example.png)

## 2. Hardware<a name="step2"></a>
For the Bluetooth LE Sniffer based on the MCXW23 HCI Black Box, the following hardware is required:
* [NXP FRDM-MCXN947 MCU board](https://www.nxp.com/design/design-center/development-boards-and-designs/FRDM-MCXN947)<br>
Flashed with the firmware from this repository in MCUXpresso;<br>
![Alt text](images/FRDM-MCXN947.png)

* [LCD-PAR-S035 TFT Display](https://www.nxp.com/design/design-center/development-boards-and-designs/general-purpose-mcus/3-5-480x320-ips-tft-lcd-module:LCD-PAR-S035) <br>
![Alt text](images/lcd_par_s035.png)

* [NXP MCXW236 - Click](https://www.mouser.com/ProductDetail/NXP-Semiconductors/MCXW236B-CLICK?qs=4dK74SdgGtwUxWtbAuOcTw%3D%3D)<br>
Flashed with the SDK example: frdmmcxw23_hci_bb_mcxw23 firmware from the GitHUB SDK package imported from Visual Studio Code.<br>
![Alt text](images/mcxw23_click.png) 

Below is an overview of the setup using FRDM_MCXN947 and MCXW236 Click Board. <br>
![FRDM_MCXN947_MCXW236_Click](images/ble_sniffer_hw.png)


## 3. Setup<a name="step3"></a>
**Provisioning the FRDM-MCXN947 Board**

The following steps describe how to setup the system and how to flash both boards: the FRDM-MCXN947 board using MCUXpresso and the MCXW236B Click board with Visual Studio Code.

### 3.1 Step 1: Connect Display to FRDM-MCXN947
- Check that the switch SW1 In the LCD is set to 010 (16bits 8080) and plug-in the LCD in the board (use the next image like reference) you should connect the LCD in the J8 header with two pins free in the top of the header.

![Alt text](images/freePINS.png)

### 3.2 Step 2: Connect the Inclinometer click board atop FRDM-MCXN947
- Plug-in the MCXW236B Click board atop the native mikroe slot of the FRDM board. 
- Then plug-in the USB cable between the host PC and the FRDM-MCXN947.  

At this point, it is assumed that all required SW was already downloaded and installed (refer to Software section).

### 3.3 Step 3: Build demo project
- Open MCUXpresso IDE and select a directory to create your workspace.
- Go to "Quickstart Panel" and click on "Import from Application Code Hub".<br><br>
![Alt text](images/import_ACH.png)<br><br>
- Enter <b>"ble_sniffer"</b> in search bar.  Select project card.
- Click "GitHub link" within wizard to copy GITHUB information into IDE wizard.<br><br>
![Alt text](images/source_link.png)<br><br>
- Continue to follow the default steps of the Wizard.  Click Next, Click Next for "main" branch.
- Select the desired destination to store the imported project.  Initial branch = main.  Click Next.
- Click next to select the discovered Eclipse projects.
- Click Finish to complete the import into workspace.
<br><br>
![Alt text](images/build.png)<br><br>
- Right click on project and select build to start building the project.

**Provisioning the MCXN236B Click Board**

This section describes the steps required to flash the Bluetooth LE HCI Black Box application using VS Code, user interactions, and testing methods for the BLE Sniffer use case application.

### 3.4 Step 4
- Open VS Code and import the MCUSDK repository to a local folder. This action will take some time, wait for its completion before continue...<br>
![Import repository](images/import_repo.png)

- Import the hci_bb_mcxw23 example from the repository;<br>
![Import project 1](images/sdk_example.png)

- Select Toolchain and press Import button:<br>
![Import project 2](images/import_project_2.png)

- Source code is under **"Project Files"** folder:<br>
![Source code](images/source_code.png)

- Open the file hci_uart.h and update the Baudrate to 230400 bd.<br>
```#define HCI_UART_BAUDRATE (230400u)```

### 3.5 Step 5 - Building the example
- Select the project, right click and press Pristine Build. 
- Result of the build is in the Terminal Window:<br>
![build_project](images/successful_build.png)

### 3.6 Step 6 - Flashing and debugging
- VS Code flashing - Select Debug Probes, Select project and press Run -> Run Without Debugging (CTRL+F5):<br>
![flashing_vscode](images/flashing_vscode.png)

- Alternative option is to use Segger/j-link (if the board is flashed with Jlink firmware), replace **<project_path>** with your project path:<br>
```
loadbin C:\<project_path>\hci_bb_mcxw23.bin, 0
```
- VS Code debug - Select Debug Probes, Select project and press Run -> Start Debugging (F5):<br>
![start_debugging](images/start_debugging.png)

Device Behavior After Flashing:
- After flashing, the device enters idle mode, awaiting initialization commands from the FRDM-MCXN947 development board.
- Once the FRDM-MCXN947 boots up, it transmits a configuration sequence to the HCI Black Box (MCXW236B Click Board) to enable BLE scanning mode.
- Upon successfully capturing BLE advertising packets, the device forwards the raw HCI event data to the FRDM-MCXN947 for decoding and filtering


## 4. Results<a name="step4"></a>
At this step, we are considering that all the boards are correctly flashed. 

Below are the steps to run the demo:
- The LCD display presents structured data from nearby sensors broadcasting their parameters via BLE advertising packets. The graphical user interface (GUI) provides a toggle feature that allows users to switch between viewing decoded sensor values and raw data formats for enhanced analysis and debugging.
- The BLUE LED will blink approx. for 200ms each time a sensor advertising package has been detected.


## 5. FAQs<a name="step5"></a>
To verify UART communication between the FRDM‑MCXN947 host application and the MCXW236B Click Board (HCI application), connect a logic analyzer to the UART RX and TX pins on the mikroE slot and observe the HCI traffic to confirm proper data exchange.<br>

## 6. Support<a name="step6"></a>
- Reach out to NXP Wireless Community page for more support - [NXP Wireless Community](https://community.nxp.com/t5/Wireless-MCU/bd-p/wireless-connectivity)

#### Project Metadata

<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXN947-blue)]()
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXW23-blue)]()

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-GRAPHICS-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=graphics)
[![Category badge](https://img.shields.io/badge/Category-WIRELESS%20CONNECTIVITY-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=wireless_connectivity)
[![Category badge](https://img.shields.io/badge/Category-RTOS-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=rtos)
[![Category badge](https://img.shields.io/badge/Category-SENSOR-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=sensor)
[![Category badge](https://img.shields.io/badge/Category-TOOLS-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=tools)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-BLUETOOTH-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=bluetooth)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-CLOCKS-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=clocks)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-DISPLAY-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=display)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-GPIO-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=gpio)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-UART-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=uart)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-SENSOR-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=sensor)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-MCUXPRESSO%20IDE-orange)](https://mcuxpresso.nxp.com/appcodehub?toolchain=mcux)
[![Toolchain badge](https://img.shields.io/badge/Toolchain-VS%20CODE-orange)](https://mcuxpresso.nxp.com/appcodehub?toolchain=vscode)

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

>**Warning**: For more general technical questions regarding NXP Microcontrollers and the difference in expected functionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/X-Follow%20us%20on%20X-black.svg)](https://x.com/NXP)

## 7. Release Notes<a name="step7"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 1.0     | Initial release on Application Code Hub        | December 17<sup>th</sup> 2025 |

