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
• GPIO: Digital input and output control.
• ADC: Soil moisture and temperature sensor interfacing.
• RTC: Date and time management.
• Timer: Pump runtime control and timing operations.
• EINT1 and EINT2: Configuration and emergency interrupts.
• LCD: Display interfacing.
• Keypad: User input.
• UART: Serial communication.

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

```text
AgroTimer/
│
├── README.md
│
├── Circuit_Diagrams/
│
└── Project_Photos/
```

## 7. Systematic Block Diagram

The following block diagram illustrates the overall architecture and communication between the input devices, LPC21xx microcontroller, and output devices.

<img width="1536" height="1024" alt="image" src="https://github.com/user-attachments/assets/98d07c9c-3469-4e78-a7d5-262e08703c31" />

## 8. Proteus Circuit Diagram

The complete AgroTimer circuit is designed and simulated using Proteus Design Suite.

The circuit connects the LPC21xx microcontroller with the soil moisture sensor, LM35 temperature sensor, LCD, keypad, RTC, switches, and pump driver circuit.

The Proteus simulation is used to verify the peripheral connections, sensor inputs, LCD outputs, pump control operation, and emergency shutdown functionality.

### 8.1 Proteus Circuit Diagram

<img width="1024" height="791" alt="image" src="https://github.com/user-attachments/assets/6088a584-3a2f-48d2-ac30-72fcf4e262c7" />

## 9. LCD Display Results

The 16×2 LCD displays real-time soil moisture, temperature, time, and pump status.

### Automatic Pump ON

<img width="968" height="281" alt="image" src="https://github.com/user-attachments/assets/a02b6105-c66f-470b-9654-e7756f279b4b" />

### Automatic Pump OFF

<img width="968" height="249" alt="image" src="https://github.com/user-attachments/assets/e1643577-5d6d-495b-870a-3bc130fef21e" />

### Emergency Shutdown

<img width="979" height="241" alt="image" src="https://github.com/user-attachments/assets/0852882e-e5b2-442f-b444-03fc7c8f5c91" />

## 10. Hardware Implementation

The hardware implementation demonstrates the interfacing of the LPC2148 microcontroller with the sensors, LCD, keypad, switches, and irrigation control circuit.

<img width="972" height="580" alt="image" src="https://github.com/user-attachments/assets/12f71138-2b1c-4bca-97c7-9ef5083a5d11" />

## 11. UART Serial Monitoring

UART communication is used to monitor sensor readings, pump operations, system status, maximum runtime messages, and emergency alerts through a serial terminal.

<img width="959" height="459" alt="image" src="https://github.com/user-attachments/assets/18a9386f-2907-411a-8f69-4a46b3885aec" />

## 12. How to Run the Project

1. Open the project in Keil µVision IDE.
2. Compile the Embedded C source code.
3. Generate the HEX file.
4. Load the HEX file into Proteus or program the LPC2148 board using Flash Magic.
5. Connect the hardware and power ON the system.
6. Verify sensor readings, pump operation, and emergency control.

---

## 13. Future Enhancements

- IoT-based remote monitoring.
- Mobile application integration.
- Cloud-based data storage.
- Multiple-zone irrigation control.
- Water-level monitoring.

## 14. Author

- **Name:** Srinu
- **Qualification:** B.Tech – Electronics and Communication Engineering
- **Domain:** Embedded Systems

## 15. Development Tools

- Embedded C
- Keil µVision IDE
- Flash Magic
- Proteus Design Suite
- Visual Studio Code
- Git and GitHub

## 16. License

This project is licensed under the MIT License. See the `LICENSE` file for details.

- **Project Domain:** Embedded Systems
- **Department:** Electronics and Communication Engineering (ECE)
- **Project Type:** Hardware Implementation and Embedded C Programming

**Project:** AgroTimer – Intelligent Plant Monitoring and Automated Irrigation System

**Controller:** LPC2148

**Programming Language:** Embedded C

**IDE:** Keil µVision

**Simulation Tool:** Proteus Design Suite
