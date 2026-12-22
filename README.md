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
| LCD RS | P0.16 |
| LCD EN | P0.17 |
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

<img width="1536" height="1024" alt="image" src="https://github.com/user-attachments/assets/6ded0bd2-5cd6-4e9e-8d5a-55985ae423ee" />

## 8. Proteus Circuit Diagram

The complete AgroTimer circuit is designed and simulated using Proteus Design Suite.

The circuit connects the LPC21xx microcontroller with the soil moisture sensor, LM35 temperature sensor, LCD, keypad, RTC, switches, and pump driver circuit.

The Proteus simulation is used to verify the peripheral connections, sensor inputs, LCD outputs, pump control operation, and emergency shutdown functionality.

### 8.1 Proteus Circuit Diagram

<img width="940" height="521" alt="image" src="https://github.com/user-attachments/assets/a605118c-0ecf-4c50-83cb-5e28e83ccdd2" />

## 9. LCD Display Results

The 16×2 LCD displays real-time soil moisture, temperature, time, and pump status.

### Automatic Pump ON

![Automatic Pump ON](https://private-user-images.githubusercontent.com/172580256/737402168-918be123-2681-449b-9cd5-228aa7966ed6.png?jwt=eyJ0eXAiOiJKV1QiLCJhbGciOiJIUzI1NiJ9.eyJpc3MiOiJnaXRodWIuY29tIiwiYXVkIjoicmF3LmdpdGh1YnVzZXJjb250ZW50LmNvbSIsImtleSI6ImtleTUiLCJleHAiOjE3OTc5MTMzNzUsIm5iZiI6MTc5NzkxMzA3NSwicGF0aCI6Ii8xNzI1ODAyNTYvNzM3NDAyMTY4LTkxOGJlMTIzLTI2ODEtNDQ5Yi05Y2Q1LTIyOGFhNzk2NmVkNi5wbmc_WC1BbXotQWxnb3JpdGhtPUFXUzQtSE1BQy1TSEEyNTYmWC1BbXotQ3JlZGVudGlhbD1BS0lBVkNPRFlMU0E1M1BRSzRaQSUyRjIwMjYxMjIyJTJGdXMtZWFzdC0xJTJGczMlMkZhd3M0X3JlcXVlc3QmWC1BbXotRGF0ZT0yMDI2MTIyMlQwNDE3NTVaJlgtQW16LUV4cGlyZXM9MzAwJlgtQW16LVNpZ25hdHVyZT05Yzc5MWJiZmFiNDI3NjIzNmQ4YjEzOTc0OTdkMzE4OTE3YjYwMTk1MzdkZWY4OWM3ODZmZTEyOWEwYmI4YjAzJlgtQW16LUV4cGlyZXM9MzAw)

### Automatic Pump OFF

![Automatic Pump OFF](https://private-user-images.githubusercontent.com/172580256/737402522-57992666-0a5e-4fee-b747-294776e89f61.png?jwt=eyJ0eXAiOiJKV1QiLCJhbGciOiJIUzI1NiJ9.eyJpc3MiOiJnaXRodWIuY29tIiwiYXVkIjoicmF3LmditGh1YnVzZXJjb250ZW50LmNvbSIsImtleSI6ImtleTUiLCJleHAiOjE3OTc5MTMzNzUsIm5iZiI6MTc5NzkxMzA3NSwicGF0aCI6Ii8xNzI1ODAyNTYvNzM3NDAyNTIyLTU3OTkyNjY2LTBhNWUtNGZlZS1iNzQ3LTI5NDc3NmU4OWY2MS5wbmcifQ.8cQQJrMVhO1zOtuCt8Iaoj9hNtPvmKKdOpNYtt2VWFo)

### Emergency Shutdown

![Emergency Shutdown](https://private-user-images.githubusercontent.com/172580256/737402924-2fe95daf-4b4a-41cb-a748-71c17c6e385b.png?jwt=eyJ0eXAiOiJKV1QiLCJhbGciOiJIUzI1NiJ9.eyJpc3MiOiJnaXRodWIuY29tIiwiYXVkIjoicmF3LmdpdGh1YnVzZXJjb250ZW50LmNvbSIsImtleSI6ImtleTUiLCJleHAiOjE3OTc5MTMzNzUsIm5iZiI6MTc5NzkxMzA3NSwicGF0aCI6Ii8xNzI1ODAyNTYvNzM3NDAyOTI0LTJmZTk1ZGFmLTRiNGEtNDFjYi1hNzQ4LTcxYzE3YzZlMzg1Yi5wbmcifQ.oMCE5gw9JwaZWI5R31s_CZ3H9OmTSlk9F6KQ2DwbieU)

---

## 10. Hardware Implementation

The hardware implementation demonstrates the interfacing of the LPC2148 microcontroller with the sensors, LCD, keypad, switches, and irrigation control circuit.

![Hardware Implementation](https://private-user-images.githubusercontent.com/172580256/737401669-e8506bf2-5b48-4057-bec6-05ad0f20e5b6.png?jwt=eyJ0eXAiOiJKV1QiLCJhbGciOiJIUzI1NiJ9.eyJpc3MiOiJnaXRodWIuY29tIiwiYXVkIjoicmF3LmdpdGh1YnVzZXJjb250ZW50LmNvbSIsImtleSI6ImtleTUiLCJleHAiOjE3OTc5MTMzNzUsIm5iZiI6MTc5NzkxMzA3NSwicGF0aCI6Ii8xNzI1ODAyNTYvNzM3NDAxNjY5LWU4NTA2YmYyLTViNDgtNDA1Ny1iZWM2LTA1YWQwZjIwZTViNi5wbmcifQ.8doMYKBDtMN-j8YWqQTaDkQLd_nBpwoEi97YSeFc6uo)

---

## 11. UART Serial Monitoring

UART communication is used to monitor sensor readings, pump operations, system status, maximum runtime messages, and emergency alerts through a serial terminal.

![UART Serial Monitoring](https://private-user-images.githubusercontent.com/172580256/737403735-f5fb857e-8457-40a2-95e0-af9e563a888b.png?jwt=eyJ0eXAiOiJKV1QiLCJhbGciOiJIUzI1NiJ9.eyJpc3MiOiJnaXRodWIuY29tIiwiYXVkIjoicmF3Lmdithubusercontent.comIiwiZXhwIjoxNzk3OTEzMzc1LCJuYmYiOjE3OTc5MTMwNzUsInBhdGgiOiIvMTcyNTgwMjU2LzczNzQwMzczNS1mNWZiODU3ZS04NDU3LTQwYTItOTVlMC1hZjllNTYzYTg4OGIucG5nIn0.EU88i1_p75kivdXFxXaep7Zl65Crki7AeOtYCeVC4RQ)

---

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

---

## 14. Author

- **Name:** Srinu
- **Qualification:** B.Tech – Electronics and Communication Engineering
- **Domain:** Embedded Systems

---

## 15. Development Tools

- Embedded C
- Keil µVision IDE
- Flash Magic
- Proteus Design Suite
- Visual Studio Code
- Git and GitHub

---

## 16. License

This project is licensed under the MIT License. See the `LICENSE` file for details.

- **Project Domain:** Embedded Systems
- **Department:** Electronics and Communication Engineering (ECE)
- **Project Type:** Hardware Implementation and Embedded C Programming

---

**Project:** AgroTimer – Intelligent Plant Monitoring and Automated Irrigation System

**Controller:** LPC2148

**Programming Language:** Embedded C

**IDE:** Keil µVision

**Simulation Tool:** Proteus Design Suite
