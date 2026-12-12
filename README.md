# AgroTimer-Intelligent-Irrigation-System
AgroTimer is an LPC2148-based intelligent irrigation system that monitors soil moisture and temperature, automates water pump operation using ADC and RTC scheduling, and supports manual control, LCD display, keypad configuration, UART logging, and emergency shutdown to promote efficient water management.
# 🌱 AgroTimer – Intelligent Plant Monitoring and Automated Irrigation System

## 1. Project Overview

AgroTimer is an intelligent plant monitoring and automated irrigation system developed using an LPC21xx microcontroller and Embedded C.

The system monitors soil moisture and temperature using a Soil Moisture Sensor and LM35 Temperature Sensor. Based on the measured soil moisture level and predefined threshold values, the controller automatically operates a water pump to provide the required irrigation.

An RTC module is used to schedule irrigation at predefined times. The system also supports manual pump control, configurable irrigation settings, maximum pump runtime, and emergency shutdown.

A 16×2 LCD displays real-time sensor readings and system status, while UART communication provides serial monitoring of sensor values and system events.

The main objective is to reduce water wastage, minimize manual intervention, and provide an efficient and reliable irrigation solution.

## 2. Project Objectives

- To automate plant irrigation based on soil moisture levels.
- To monitor soil moisture and temperature in real time.
- To control the water pump automatically using predefined moisture thresholds.
- To schedule irrigation using a Real-Time Clock (RTC).
- To configure dry threshold, target moisture, irrigation schedules, and maximum pump runtime.
- To provide manual irrigation control.
- To implement an emergency shutdown mechanism using external interrupts.
- To display sensor readings and pump status on a 16×2 LCD.
- To monitor system activities through UART communication.
- To reduce unnecessary water consumption and manual effort.

## 3. Hardware Components

| S.No | Component | Purpose |
|---|---|---|
| 1 | LPC21xx Microcontroller (LPC2138/LPC2148) | Main processing and control unit |
| 2 | Soil Moisture Sensor | Measures soil moisture level |
| 3 | LM35 Temperature Sensor | Measures temperature |
| 4 | DC Water Pump | Supplies water to plants |
| 5 | Relay / Motor Driver | Controls the water pump |
| 6 | 16×2 LCD Display | Displays sensor readings and system status |
| 7 | 4×4 Matrix Keypad | User input and configuration |
| 8 | RTC Module / Internal RTC | Maintains date and time |
| 9 | Push Buttons / Switches | Mode selection, manual control, configuration, and emergency shutdown |
| 10 | Power Supply | Provides required electrical power |
| 11 | Connecting Wires | Hardware interconnections |

### Microcontroller Pin Connections

| Component | LPC21xx Pin |
|---|---|
| Soil Moisture Sensor | P0.28 / AD0.1 |
| LM35 Temperature Sensor | P0.29 / AD0.2 |
| Pump Control | P0.4 |
| Mode Switch | P0.18 |
| Manual Switch | P0.19 |
| Configuration Switch (SW3) | P0.3 / EINT1 |
| Emergency Switch (SW4) | P0.7 / EINT2 |
| LCD Data Lines (D0–D7) | P0.8–P0.15 |
| LCD RS | P1.22 |
| LCD EN | P1.23 |
| Keypad Rows | P1.24–P1.27 |
| Keypad Columns | P1.28–P1.31 |

## 4. Software and Tools Used

| Software / Tool | Purpose |
|---|---|
| Embedded C | Microcontroller programming |
| Keil µVision IDE | Writing, compiling, and debugging Embedded C programs |
| Flash Magic | Programming the microcontroller |
| Proteus Design Suite | Circuit design and hardware simulation |
| UART Serial Terminal | Monitoring sensor readings and system messages |

### Embedded Peripherals Used

- GPIO – Digital input and output control.
- ADC – Soil moisture and temperature sensor interfacing.
- RTC – Date and time management.
- Timer – Pump runtime control and timing operations.
- EINT1 and EINT2 – Configuration and emergency interrupts.
- LCD – Display interfacing.
- Keypad – User input.
- UART – Serial communication.

## 5. Working Principle

The AgroTimer system operates according to the following sequence:

1. **System Initialization:** The LPC21xx microcontroller initializes all required peripherals, including GPIO, LCD, ADC, RTC, keypad, timers, external interrupts, and UART. The pump is initially kept OFF.

2. **Sensor Monitoring:** The soil moisture sensor measures the moisture content of the soil, while the LM35 sensor measures temperature. The ADC converts analog sensor signals into digital values.

3. **Moisture Calculation:** The controller processes the ADC readings and converts the soil moisture reading into a percentage.

4. **RTC Scheduling:** The RTC checks the current time against the configured morning and evening irrigation schedules.

5. **Automatic Irrigation:** When irrigation is scheduled and soil moisture is below the configured dry threshold, the controller switches ON the pump.

6. **Pump Runtime Monitoring:** The timer monitors the configured maximum pump operating time. When the maximum duration expires, the pump switches OFF.

7. **Moisture Rechecking:** After the pump stops due to maximum runtime, the controller checks the soil moisture again. If the soil is still below the target moisture level, another watering cycle can begin when the operating conditions permit.

8. **Target Moisture Control:** The pump stops when the target moisture level is reached.

9. **Manual Operation:** The user can control irrigation using the manual switch, subject to safety conditions.

10. **Configuration Menu:** Pressing SW3 activates EINT1 and opens the configuration menu. The user can update RTC settings, moisture thresholds, irrigation schedules, and maximum pump runtime using the keypad.

11. **Emergency Shutdown:** Pressing SW4 activates EINT2. The emergency condition immediately switches OFF the pump and remains latched until the required acknowledgement is completed.

12. **Status Monitoring:** The LCD displays soil moisture, temperature, operating mode, and pump status. UART sends sensor readings and important system events.

## 6. Project Folder Structure

The project is organized into separate driver files and application modules for easy development, debugging, and maintenance.

```text
AgroTimer/
├── pmain.c
│
├── types/
│   ├── ptypes.h
│
├── delay/
│   ├── pdelay.c
│   ├── pdelay.h
│ 
├── Application/
│   ├── menu.c
│ 
├── GPIO/
│   ├── pgpio.c
│  
├── ADC/
│   ├── padc.c
│
├── LCD/
│   ├── plcd.c
│   ├── plcd.h
│
├── Keypad/
│   ├── pkeypad.c
│
├── RTC/
│   ├── prtc.c
│   
├── Timer/
│   ├── ptimer.c
│
├── Interrupt/
│   ├── pinterrupt.c
│ 
├── Irrigation/
│   ├── pirrigation.c
│
├── UART/
│   ├── puart.c
│
├── project/
│   ├── pproject.h
│   
└── Documentation/
    ├── Proteus_Circuit.png
    └── Block_Diagram.png
```

*Note: This is a suggested logical folder structure. The actual files and filenames should match your Keil project.*

## 7. Systematic Block Diagram

The following block diagram illustrates the overall architecture and communication between the input devices, LPC21xx microcontroller, and output devices.

```text
              +-----------------------+
              |     INPUT SECTION     |
              +-----------------------+
                         |
          +--------------+--------------+
          |              |              |
    +-----------+  +-----------+  +-----------+
    |   Soil    |  |   LM35    |  |   RTC     |
    | Moisture  |  |  Sensor   |  |  Module   |
    |  Sensor   |  |           |  |           |
    +-----------+  +-----------+  +-----------+
          |              |              |
          +--------------+--------------+
                         |
                         v
              +-----------------------+
              |      LPC21xx          |
              |   MICROCONTROLLER     |
              |                       |
              |  +-----------------+  |
              |  | ADC             |  |
              |  | GPIO            |  |
              |  | RTC             |  |
              |  | TIMER           |  |
              |  | EINT1 / EINT2   |  |
              |  | UART            |  |
              |  +-----------------+  |
              +-----------------------+
                         |
          +--------------+--------------+
          |              |              |
          v              v              v
    +-----------+  +-----------+  +-----------+
    |   LCD     |  |  Keypad   |  | UART      |
    | 16 x 2    |  |  4 x 4    |  | Serial    |
    | Display   |  |           |  | Monitor   |
    +-----------+  +-----------+  +-----------+
                         |
                         v
              +-----------------------+
              |    PUMP CONTROL       |
              |   Relay / Driver      |
              +-----------------------+
                         |
                         v
              +-----------------------+
              |      DC WATER PUMP    |
              +-----------------------+

    Configuration Switch: SW3 / EINT1
    Emergency Switch: SW4 / EINT2
    Mode and Manual Switches: GPIO Inputs
```

## 8. Proteus Circuit Diagram

The complete AgroTimer circuit is designed and simulated using Proteus Design Suite.

The circuit connects the LPC21xx microcontroller with the soil moisture sensor, LM35 temperature sensor, LCD, keypad, RTC, switches, and pump driver circuit.

The Proteus simulation is used to verify the peripheral connections, sensor inputs, LCD outputs, pump control operation, and emergency shutdown functionality.

### 8.1 Proteus Circuit Diagram

<img width="1024" height="791" alt="b0b32c63-a9b8-4f76-a0c8-16f3c82881cc" src="https://github.com/user-attachments/assets/d707e9c3-60df-46c2-832e-2400ed063af7" />

<img width="720" height="1600" alt="circuit" src="https://github.com/user-attachments/assets/cd3dfa5c-5508-48aa-ae18-80d232ba0c6b" />

<img width="1600" height="720" alt="emer" src="https://github.com/user-attachments/assets/7e51a105-5dbb-4c9d-9834-1e08ebb04da1" />

### 8.2 Circuit Description

- The soil moisture sensor is connected to the ADC input of the microcontroller.
- The LM35 temperature sensor is connected to another ADC input.
- The LCD is connected through GPIO pins to display system information.
- The keypad is connected to GPIO pins for configuration.
- The RTC provides current date and time for scheduled irrigation.
- SW3 is connected to EINT1 for opening the configuration menu.
- SW4 is connected to EINT2 for emergency shutdown.
- The pump is controlled through a relay or motor driver connected to P0.4.
- UART provides serial communication for monitoring system operations.

- Sensor readings displayed on the LCD.
- Automatic pump ON/OFF operation.
- RTC-based irrigation scheduling.
- Maximum runtime control.
- Manual irrigation operation.
- Configuration menu operation.
- Emergency pump shutdown.
  
<img width="1600" height="720" alt="simulation op" src="https://github.com/user-attachments/assets/3fada523-8fc9-4d38-98fd-1f2c839b0f23" />

---

**Project:** AgroTimer – Intelligent Plant Monitoring and Automated Irrigation System

**Controller:** LPC21xx Series

**Programming Language:** Embedded C

**IDE:** Keil µVision

**Simulation Tool:** Proteus Design Suite
## 12. How to Run the Project

Follow these steps to build and run the AgroTimer project:

### Step 1: Download the Project
- Clone or download the AgroTimer repository from GitHub.
- Extract the project files if downloaded as a ZIP file.

### Step 2: Open the Project
- Open Keil µVision IDE.
- Open the AgroTimer project file (`.uvproj` or `.uvprojx`).
- Verify that all source files and header files are included in the project.

### Step 3: Configure the Microcontroller
- Select the appropriate LPC21xx microcontroller.
- Configure the required clock settings.
- Verify the peripheral pin configurations.

### Step 4: Compile the Program
- Build the project using the Keil µVision IDE.
- Check for compilation and linker errors.
- Generate the HEX file after successful compilation.

### Step 5: Program the Microcontroller
- Connect the LPC21xx development board to the computer.
- Use Flash Magic to program the generated HEX file into the microcontroller.

### Step 6: Connect the Hardware
- Connect the soil moisture sensor and LM35 temperature sensor.
- Connect the LCD and keypad.
- Connect the RTC and control switches.
- Connect the pump driver circuit.
- Verify all power supply and ground connections.

### Step 7: Run the System
- Power ON the controller.
- Observe the sensor readings on the LCD.
- Test automatic irrigation and RTC scheduling.
- Test manual pump operation.
- Test the configuration menu.
- Verify emergency shutdown functionality.

### Step 8: Proteus Simulation (Optional)
- Open the Proteus circuit file (`.pdsprj`).
- Load the compiled HEX file into the microcontroller.
- Configure the required clock frequency.
- Start the simulation and verify the system operation.

## 13. Future Enhancements

The following features can be added to improve the AgroTimer system:

- **IoT Integration:** Monitor and control irrigation remotely using an internet connection.
- **Mobile Application:** Develop a mobile application for remote monitoring and configuration.
- **Cloud Data Storage:** Store soil moisture and temperature readings for historical analysis.
- **Multiple Irrigation Zones:** Control watering for multiple plants or agricultural areas independently.
- **Water Level Monitoring:** Add a water-level sensor to prevent pump operation when the water tank is empty.
- **Weather Forecast Integration:** Adjust irrigation schedules according to weather conditions.
- **Data Logging:** Maintain historical records of pump operation and sensor readings.
- **Advanced Notifications:** Send alerts when emergency shutdown or abnormal operating conditions occur.

## 14. Author

**Project Name:** AgroTimer – Intelligent Plant Monitoring and Automated Irrigation System

**Developed By:** Srinu

**Qualification:** B.Tech – Electronics and Communication Engineering

**Domain:** Embedded Systems

**Programming Language:** Embedded C

**Microcontroller:** LPC21xx Series

## 15. Development Tools

| Tool | Purpose |
|---|---|
| Keil µVision IDE | Embedded C development and compilation |
| Flash Magic | Programming the microcontroller |
| Proteus Design Suite | Circuit design and simulation |
| Visual Studio Code | Source code and README editing |
| Git | Version control |
| GitHub | Source code hosting and project documentation |

## 16. License

This project is intended for educational and academic purposes.

You may use, study, and modify the source code with appropriate acknowledgement of the original project author.

Unless a separate license file is added to this repository, all rights are reserved by the author.
