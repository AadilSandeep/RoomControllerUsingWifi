# IoT-Based Room Automation System using ESP32 and Blynk Cloud

This project demonstrates a foundational Internet of Things (IoT) architecture by simulating a room automation setup utilizing the Wokwi development environment. It uses an ESP32 microcontroller to bridge physical hardware components with a cloud-based dashboard (Blynk), allowing users to remotely and independently control a simulated room light and fan.

## Features

* **Remote Control:** Toggle a light and fan independently from anywhere using the Blynk mobile app or web dashboard.
* **Real-time Synchronization:** The hardware state stays perfectly synced with the cloud interface.
* **Non-blocking Execution:** The code utilizes high-speed timing loops instead of `delay()`, ensuring the continuous operation of the stepper motor (simulating a fan) without dropping the critical Wi-Fi connection to the Blynk server.
* **Full Simulation:** Entirely built and testable within the Wokwi browser-based simulator without requiring physical hardware.

## Hardware Components (Simulated in Wokwi)

1.  **ESP32 Development Board (ESP32 DevKit V1):** The central microcontroller handling Wi-Fi communication and logic.
2.  **LED (Red):** Represents the room light.
3.  **220Ω Resistor:** Current limiting for the LED.
4.  **Bipolar Stepper Motor:** Represents the room fan (provides continuous rotational movement).
5.  **A4988 Stepper Motor Driver:** Acts as the bridge between the ESP32 logic signals and the high-current demands of the stepper motor.

## Circuit Wiring Guide

| ESP32 Pin | Component | Connection Point |
| :--- | :--- | :--- |
| `D4` | Resistor -> LED | Anode (Bent Leg) |
| `GND` | LED | Cathode (Straight Leg) |
| `D12` | A4988 Driver | `STEP` |
| `D14` | A4988 Driver | `DIR` |
| `3V3` | A4988 Driver | `VDD` (Logic Power) |
| `GND` | A4988 Driver | `GND` (Logic Ground) |
| `5V / VIN`| A4988 Driver | `VMOT` (Motor Power) |
| `GND` | A4988 Driver | `GND` (Motor Ground) |

*Note: On the A4988 driver, the `RESET` and `SLEEP` pins must be bridged together to enable the board.*

**Stepper Motor to Driver Wiring:**
* Motor A- $\rightarrow$ Driver 1A
* Motor A+ $\rightarrow$ Driver 1B
* Motor B+ $\rightarrow$ Driver 2A
* Motor B- $\rightarrow$ Driver 2B

## Blynk Dashboard Setup

1.  Create a new Template in Blynk (Hardware: ESP32, Connection: WiFi).
2.  Configure two Virtual Pin Datastreams:
    * **Light:** Integer, Virtual Pin `V0`, Min/Max `0/1`.
    * **Fan:** Integer, Virtual Pin `V1`, Min/Max `0/1`.
3.  On the Web Dashboard, add two Switch widgets and assign them to the V0 and V1 datastreams.
4.  Create a new Device from this Template to generate your unique Auth Token.

## Software Setup (Wokwi)

1.  Open a new ESP32 project in [Wokwi](https://wokwi.com/).
2.  Use the `diagram.json` tab to set up the components (ensure the ESP32 type is `"board-esp32-devkit-v1"`).
3.  Open the **Library Manager** and add the `Blynk` library.
4.  Paste the source code into the `sketch.ino` file.
5.  Update the credentials at the top of the code with your specific Blynk Template ID, Name, and Auth Token.

## Usage

1.  Click the Start Simulation button in Wokwi.
2.  Wait for the Serial Monitor to display the Blynk connection graphic and "Ready" message.
3.  Open your Blynk Web Dashboard or Mobile App.
4.  Toggle the switches to observe the corresponding hardware reacting in real-time within the Wokwi simulator.
