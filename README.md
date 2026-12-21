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
│
├── README.md/
│
├── Circuit_Diagrams/
│
├── Project_Photos/
```

## 7. Systematic Block Diagram

The block diagram illustrates the overall architecture of AgroTimer, showing the sensor inputs, user interfaces, LPC2148 microcontroller, pump control, LCD display, UART communication, and power supply.

System Block Diagram:

```
<img width="1536" height="1024" alt="image" src="https://github.com/user-attachments/assets/571ee7f9-7e70-40a9-b0ff-2265d8e9e640" />

```

## 8. Proteus Circuit Diagram

The complete AgroTimer circuit is designed and simulated using Proteus Design Suite.

The circuit connects the LPC21xx microcontroller with the soil moisture sensor, LM35 temperature sensor, LCD, keypad, RTC, switches, and pump driver circuit.

The Proteus simulation is used to verify the peripheral connections, sensor inputs, LCD outputs, pump control operation, and emergency shutdown functionality.

### 8.1 Proteus Circuit Diagram

<img width="1024" height="791" alt="b0b32c63-a9b8-4f76-a0c8-16f3c82881cc" src="https://github.com/user-attachments/assets/d707e9c3-60df-46c2-832e-2400ed063af7" />

9. LCD Display Results
The 16×2 LCD displays real-time soil moisture, temperature, time, and pump status.

Automatic Pump ON
<img width="968" height="281" alt="image" src="https://github.com/user-attachments/assets/8dc9fe75-4c43-4c78-a814-e72466969ae5" />

Automatic Pump OFF
<img width="968" height="249" alt="image" src="https://github.com/user-attachments/assets/6ae9388c-ff9a-460b-862c-7d66fe34d06d" />

Emergency Shutdown
<img width="979" height="241" alt="image" src="https://github.com/user-attachments/assets/fc3a3181-5c2b-419a-be58-ee4d93edca6d" />

10. Hardware Implementation
The hardware implementation demonstrates the interfacing of the LPC2148 microcontroller with the sensors, LCD, keypad, switches, and irrigation control circuit.
<img width="972" height="580" alt="image" src="https://github.com/user-attachments/assets/a6abcfe8-d08f-4b8f-957c-74f7d3ada58d" />

11. UART Serial Monitoring
UART communication is used to monitor sensor readings, pump operations, system status, maximum runtime messages, and emergency alerts through a serial terminal.
<img width="959" height="459" alt="image" src="https://github.com/user-attachments/assets/384e6e27-cddb-4d3a-8f93-84d987689543" />

13. How to Run the Project
Open the project in Keil µVision IDE.
Compile the Embedded C source code.
Generate the HEX file.
Load the HEX file into Proteus or program the LPC21xx board using Flash Magic.
Connect the hardware and power ON the system.
Verify sensor readings, pump operation, and emergency control.

14. Future Enhancements
IoT-based remote monitoring.
Mobile application integration.
Cloud-based data storage.
Multiple-zone irrigation control.
Water-level monitoring.

15. Author
Name: Koushik
Qualification: B.Tech – Electronics and Communication Engineering
Domain: Embedded Systems

16. Development Tools
Embedded C
Keil µVision IDE
Flash Magic
Proteus Design Suite
Visual Studio Code
Git and GitHub

17. License
This project is licensed under the MIT License. See the LICENSE file for details.

Project Domain: Embedded Systems
Department: Electronics and Communication Engineering (ECE)
Project Type: Hardware Implementation and Embedded C Programming
