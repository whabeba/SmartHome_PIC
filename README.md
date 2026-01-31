Smart Home Control System
Final Project – Embedded Systems

Project Overview
The Smart Home Control and Monitoring System is an embedded system project implemented using the PIC18F6722 microcontroller.
The system monitors the home environment, controls electrical appliances, manages lighting and temperature, and provides an interactive security system based on password authentication.

The project is designed using a modular approach to simplify development, testing, and maintenance.
All system functionalities are fully simulated using Proteus.

SYSTEM ARCHITECTURE DIAGRAM
                  +----------------------+
                  |   PIC18F6722 MCU     |
                  |----------------------|
                  |                      |
 Inputs ---------->|  Sensors Interface  |
                  |                      |
                  |  - Temperature Sensor|
                  |  - LDR Sensor        |
                  |  - Keypad            |
                  |  - Emergency Button  |
                  |                      |
                  |----------------------|
                  |   Control Logic      |
                  |                      |
                  |  - Temperature Ctrl  |
                  |  - Lighting Ctrl     |
                  |  - Device Ctrl       |
                  |  - Security System   |
                  |                      |
                  |----------------------|
                  |   Timer & Interrupts |
                  |                      |
                  |  - Periodic Tasks    |
                  |  - PWM Timing        |
                  |                      |
 Outputs <---------|----------------------|
                  |   Output Interface   |
                  |                      |
                  |  - LCD Display       |
                  |  - Seven Segment     |
                  |  - Relays            |
                  |  - Servo Motor       |
                  |  - Buzzer & LEDs     |
                  +----------------------+

PROGRAM FLOWCHART

            Start
              |
              v
     System Initialization
   (LCD, Keypad, Timers,
    PWM, Sensors, Interrupts)
              |
              v
        Display Welcome
              |
              v
        Main Loop
              |
              v
   Read Sensors (Temp, LDR)
              |
              v
     Read Keypad Input
              |
              v
   +----------------------+
   | Temperature Control |
   | Temp > Threshold ?  |
   +----------------------+
        | Yes        | No
        v            v
   Activate Fan     Keep Fan Off
      (PWM)
              |
              v
   +----------------------+
   | Lighting Control    |
   | Light Level Low ?   |
   +----------------------+
        | Yes        | No
        v            v
   Turn Lights On   Turn Lights Off
     (PWM)
              |
              v
   +----------------------+
   | Security Mode ?     |
   +----------------------+
        | Yes        | No
        v            v
   Enter Password   Skip
        |
        v
   Correct Password ?
      | Yes      | No
      v          v
 Unlock Door   Increase Attempts
 (Servo)            |
      |             v
      |      Attempts == 3 ?
      |           | Yes
      |           v
      |     Activate Alarm
      |     (Buzzer + LED)
              |
              v
   Update Displays (LCD / 7-Segment)
              |
              v
   Emergency Button Pressed ?
        | Yes        | No
        v            v
 Turn Off All     Continue System
   Devices
              |
              v
         Loop Back


System Features

1. Temperature Control

* Reads temperature using a temperature sensor
* Displays temperature on the LCD
* Controls a fan or cooling device using PWM when the temperature exceeds a predefined threshold

2. Lighting Control

* Reads ambient light using an LDR sensor
* Displays light level on the LCD and Seven-Segment Display
* Automatically turns lights on or off based on sensor readings or user input
* Controls light intensity using PWM

3. Electrical Device Control

* Controls electrical appliances using relays such as fan, heater, and lamp
* Devices can be controlled automatically by the system or manually through the keypad

4. Interactive Security System

Password Entry via Keypad

* LCD displays an Enter Password prompt
* Each entered digit is masked using an asterisk

Correct Password

* Door unlocks simulated using a servo motor
* LCD displays Access Granted Welcome
* System can display current temperature, light level, or device status

Incorrect Password

* LCD displays Access Denied
* After three wrong attempts, the buzzer and LED alarm are activated
* Optional countdown or lockout message can be displayed on the LCD

5. User Interface and Selectable Display

* LCD Display shows detailed information such as temperature, light levels, device status, and security messages
* Seven-Segment Display shows information selected by the user such as temperature, light level, device status, or security codes
* Keypad is used for password entry, selecting displayed information, and manual device control

6. Timers and Interrupts

* Timers manage periodic tasks such as updating displays and turning off devices after a specific period
* Interrupts are used only with timers for periodic system tasks

7. Alerts and Emergency Handling

* Buzzer and LED are used for alerts during threshold violations or unauthorized access
* Emergency stop button turns off all appliances immediately

8. Modular Design

temperature.h and temperature.c handle temperature sensor reading and fan control
light.h and light.c handle light sensor reading and lighting control
devices.h and devices.c handle electrical appliance control
security.h and security.c handle password entry, door control, LCD messages, and alarm handling
display.h and display.c handle LCD and seven-segment display management
keypad.h and keypad.c handle keypad input, user selection, and password entry
timer.h and timer.c handle timer configuration and timer interrupt management
main.c integrates all modules into the complete system

---

Simulation
The complete system is fully simulated using Proteus, including all sensors, actuators, displays, and control units.

---

Team Information
The maximum number of students allowed in each team is six.

---

Tools and Technologies
Microcontroller: PIC18F6722
Programming Language: Embedded C
Simulation Software: Proteus

---

License
This project is developed for educational purposes as a final project in embedded systems.

# SmartHome_PIC
# SmartHome_PIC
