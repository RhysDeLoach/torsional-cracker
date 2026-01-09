# Torsional Cracker Control Firmware
MODEL Lab | University of Georgia | August 2024

This repository contains the embedded control firmware developed as part of my work as an **Undergraduate Research Assistant** in the **MODEL Lab**, supported by **USDA Grant 6042-21220-014-000-D**. The project investigates whether applying a **torsional load immediately prior to or during impact** can improve **pecan half-yield percentage** during cracking.

This script controls a custom **axial pecan cracking system** that combines a solenoid-based impact mechanism with a servo-driven torsional actuator. The firmware coordinates relay control and motor commands to ensure consistent timing between torsional rotation and impact events.

---

## Research Objective
Traditional impact-based pecan cracking can result in excessive kernel breakage. This work explores whether introducing a **controlled torsional force** around the time of impact can increase half-yield percentage.

Specifically, the system evaluates:
- Timing of torsional rotation relative to impact
- Fixed-angle torsional loading prior to impact
- Resulting effects on half-yield percentage

---

## Hardware Configuration
The control system integrates the following hardware components:

- **Controller:** Arduino Opta PLC  
- **Motor:** Silverpak 17C servo motor (RS-485 communication)  
- **Impact Mechanism:** Custom axial cracker using a solenoid-driven impactor  
- **User Input:** Physical switch for charge/fire sequencing  
- **Indicators:** Onboard LEDs for system state feedback  

---

## Firmware Functionality
The firmware performs the following tasks:

1. **Switch-Based State Control**
   - Detects user input to transition between *charged* and *fired* states.
   - Prevents repeated triggering without proper state transitions.

2. **Relay Control**
   - Activates a charge relay for solenoid preparation.
   - Activates a fire relay to initiate the impact event.

3. **Motor Command Execution**
   - Sends RS-485 commands to the Silverpak 17C motor.
   - Applies a fixed angular rotation at a defined velocity and acceleration.
   - Synchronizes torsional motion with the impact timing.

4. **System Feedback**
   - Uses LEDs to indicate system power, charge, and fire states.

---

## Motor Control Details
The Silverpak 17C motor is configured using microstep-based motion commands:

- **Resolution:** 51200 microsteps per revolution  
- **Velocity Control:** Defined in microsteps per second  
- **Acceleration Control:** Derived using the manufacturer-specific `L` parameter  
- **Command Interface:** RS-485 ASCII command strings  

Motor motion is initiated immediately before or during the impact event to introduce torsional stress into the pecan shell.

---

## Experimental Context
This firmware represents one component of a larger experimental setup used to systematically study mechanical cracking behavior in pecans. Data collected using this system contributes to evaluating mechanical strategies for improving cracking efficiency and half-yield in agricultural processing applications.

---

## Notes
This repository focuses solely on embedded control logic.

Hardware development for the experimental system was a collaborative effort involving multiple members of the MODEL Lab. The embedded firmware contained in this repository was designed and implemented entirely by the author.

