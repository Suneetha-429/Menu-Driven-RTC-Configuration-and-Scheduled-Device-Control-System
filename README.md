# Menu-Driven-RTC-Configuration-and-Scheduled-Device-Control-System
Developed an embedded automation system using LPC2148 and Embedded C to configure RTC date/time and schedule device ON/OFF operations through a 4×4 keypad. Displays real-time information on a 16×2 LCD and automatically controls an LED using normal and overnight scheduling.

## Project Overview 
This project is an embedded C application developed using the LPC2148 ARM7 microcontroller. It provides a menu-driven interface to configure the Real-Time Clock (RTC) and schedule automatic device ON/OFF operations. The system displays the current date and time on an LCD and automatically controls the device according to user-defined schedules.

##LPC2148 RTC Configuration and Scheduled Device Control System Block Diagram Explanation:

![LPC2148 Block Diagram](./blockdiagram.png)

- 4×4 Matrix Keypad: Used to enter RTC settings and device ON/OFF times.
- Switch: Activates the configuration menu through an external interrupt (EINT).
- RTC: Maintains the current date and time.
- LPC2148: Processes inputs, manages RTC settings and controls the device.
- LCD: Displays current date, time and device status.
- Device (LED): Indicates the scheduled ON/OFF state.

## Hardware Components
- LPC2148 ARM7 Microcontroller
- 16x2 LCD Display
- 4x4 Matrix Keypad
- LED
- External Interrupt Switch
- RTC (Real-Time Clock)

## Software Requirements
- Embedded C
- Keil µVision IDE
- LPC2148 device support
- ARM7 startup code

## Main Features
- RTC time and date configuration
- Date validation, including leap-year checking
- Menu-driven configuration using a 4x4 keypad
- LCD-based user interface
- Scheduled device ON/OFF control
- Overnight scheduling support
- External interrupt-based menu activation

## Project Structure
- `main.c` – Main application and menu management
- `lcd.c`, `lcd.h` – LCD driver
- `keypad.c`, `keypad.h` – Keypad driver
- `rtc.c`, `rtc.h` – RTC configuration and date validation
- `schedule.c`, `schedule.h` – Scheduling and time validation
- `README.txt` – Hardware connections and build instructions

## Working Principle
The user presses the external configuration switch to open the menu. The keypad is used to configure RTC time, date and device ON/OFF schedules. The LCD displays the current time and device status. The LED indicates the scheduled device state.

## Build Instructions
1. Open Keil µVision.
2. Create a project for the LPC2148 microcontroller.
3. Add all five `.c` source files.
4. Include the corresponding header files.
5. Add the appropriate startup code.
6. Configure the target and build the project.
7. Test the program on the LPC2148 hardware.

## Limitations
- RTC and schedule configuration are stored in RAM.
- Settings are lost when the system is reset.
- Hardware testing and clock configuration are required.

## Application
This project demonstrates embedded system programming, RTC interfacing, keypad and LCD interfacing, external interrupts and scheduled device control.Menu-Driven RTC Configuration and Scheduled Device Control System



Developed by
Talari Suneetha

Project:Menu-Driven-RTC-Configuration-and-Scheduled-Device-Control-System
