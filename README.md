# Final Project

**Team Number:**  T15

**Team Name:**

| Team Member Name | Email Address                    |
| ---------------- | -------------------------------- |
| [Xinyi Gong]     | [Xinyig10@engineering.upenn.edu] |
| [Kevin Zhao]     | [kzhao426@engineering.upenn.edu] |
| [Zikang Li]      | [Zikangl@engineering.upenn.edu]  |

**GitHub Repository URL:**  https://github.com/xinyigbytes10/ESE5190_final_project_26fa

**GitHub Pages Website URL:** [for final submission]*

## Final Project Proposal

### 1. Abstract

We propose to develop a gesture-controlled assistive mobile robot designed to help individuals with limited mobility transport lightweight personal belongings. A wearable ESP32-based controller will interpret hand gestures using an inertial measurement unit (IMU) and wirelessly communicate movement commands to a mobile robot. The robotic platform will use an STM32 microcontroller for real-time motor control, encoder feedback, and sensor integration.

### 2. Motivation

Individuals with limited mobility may experience difficulties carrying everyday belongings or transporting objects independently.
Our proposed robot aims to provide an intuitive, hands-free or reduced-hand-function interface for transporting items of up to 200g.
The project addresses two major engineering challenges:
Human-Robot Interaction: Developing a wearable gesture-based control interface using IMU sensing and wireless communication.
Real-Time Motion Control: Implementing STM32-based PWM generation, encoder feedback, and closed-loop motor control.
Integrating these subsystems provides an opportunity to explore how embedded computing, power electronics, and robotics can work together in a practical assistive device.

### 3. System Block Diagram

![System Block Diagram](<./Images/Block%20Diagram.png>)

### 4. Design Sketches

**Top View**

![System Block Diagram](./Images/robot_top_view_no_sensor.png)


**Side View w/ Wearable Controller**

![System Block Diagram](./Images/robot_side_view_no_sensor.png)

### 5. Software Requirements Specification (SRS)

| ID     | Requirement                                                                                                         | Validation method                                              |
| ------ | ------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------- |
| SRS-01 | The system shall recognize at least four gesture states or commands with at least 90% accuracy in controlled tests. | Perform at least 30 trials per command.                        |
| SRS-02 | The robot shall activate a valid movement command within 500 ms of gesture detection.                               | Measure command-to-actuation latency.                          |
| SRS-03 | The STM32 shall implement IDLE, MANUAL, and SAFETY_STOP operating states.                                           | Verify state transitions and motor-output behavior.            |
| SRS-04 | The STM32 shall implement independent closed-loop speed control for both wheels.                                    | Compare measured and commanded wheel speeds.                   |
| SRS-06 | The robot shall stop automatically when an unsafe obstacle condition occurs.                                        | Introduce test obstacles and intentionally interrupt tracking. |
| SRS-07 | The STM32 shall disable motor commands within 500 ms of losing valid wireless communication.                        | Interrupt the ESP32 wireless link during operation.            |

### 6. Hardware Requirements Specification (HRS)

| ID     | Requirement                                                                                                                               | Validation method                                                       |
| ------ | ----------------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------- |
| HRS-01 | The robot shall independently control two DC motors and achieve a speed of at least 0.5 m/s on level ground.                              | Perform timed distance and steering tests.                              |
| HRS-02 | The STM32 shall acquire feedback from encoders on both motors.                                                                            | Observe encoder signals and verify pulse counts.                        |
| HRS-03 | The platform shall carry at least 200 g of cargo without tipping under normal test conditions.                                            | Conduct loaded movement tests.                                          |
| HRS-04 | The robot shall measure obstacles over at least 0.3–1.0 m under controlled indoor conditions.                                            | Compare measured and actual distances.                                  |
| HRS-05 | The wireless controller shall operate over a minimum unobstructed distance of 3 m.                                                        | Conduct wireless reliability tests.                                     |
| HRS-06 | The power system shall provide regulated 5 V and 3.3 V logic supplies within ±5% of their nominal values during defined operating tests. | Measure voltage ripple and transients at idle and during motor startup. |
| HRS-07 | The robot shall operate for at least 15 minutes on battery power and include a physical motor-power emergency stop.                       | Perform runtime and emergency-stop testing.                             |

### 7. Bill of Materials (BOM)

| Component            | Example                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                     | Price  | Count | Estimated cost |
| -------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------ | ----- | -------------- |
| Main controller      | STM32 Nucleo-F4                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             | $19.07 | 1     | $19.07         |
| Wireless controllers | ESP32 (from class)                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          | $0.00  | 2     | $0.00          |
| IMU                  | LSM6DSO (from class)                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        | $0.00  | 1     | $0.00          |
| Robot chassis        | Laser Cut Acrylic, 3D Prints                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                | $0.00  | 1     | $0.00          |
| Wheel/motor kit      | [12V Metal Gearmotor w/ Encoder](https://www.robotshop.com/products/e-s-motor-12v-37d-metal-gearmotor-w-11ppr-encoder-80d-wheel-kits-107rpm?qd=v1.jdrx_Lg6zLR9hC5f0hO6qg.us-en.1792771493.15.4f217e9d51909ce6.IpWDkQ1iPbHTepd9tp0y4Xc8BHuhVwsaoPKGERmSqZc%7Ea1.2.product.0b95fcf8-9566-4519-814f-10390d2bfec9.search.4_TMnLLsYf5RCu7XIGoVTw&_su_rec=-55qniBJ3b8wU2xtU4-RcF-vIDY9KTqpRZidgMThA_FVBXwvzoZekQV-rWznNzUuc7ho0DKOT_ZbQLVNbuKeKe83ptX6maD0rnvukqzFzQeijQ2dX8nbfgzGVUHFQkN8Xo_S91vcw4GXw0xFiChTGccO40NdMPxk4T7ejJmYRyAPVlCsNGUEA-JnXRxriIL5Mc_qWus5iIe6oJwJ9L2N5PFC4VccPN6LJ8aNqwQ4Ma0KYsrWvFoF2YqEdlJx1RFu4JTGWQTNogtMgdloEO3dXMYkKKyr9vXmE3aiEddChnbqKysiiWTveCmNBphBSVZgNtOuPyi1bCFL9mJCNzMAZMqnQjHRcDuS4SOu5Ev_MJsBvVGm_nmGIfDluWu4CPpJqodWkmJraghpa0NnfIeFTpNbAz6WEHCUH2D45jIhrK9G&_su_rec_id=20220ffa-4f80-4e5d-911c-2cd09c7bfe83-1792769793) | $19.89 | 4     | $79.56         |
| Motor driver         | [10Amp 5V-30V DC Motor Driver](https://www.cytron.io/p-10amp-5v-30v-dc-motor-driver-2-channels)                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              | $25.90 | 2     | $51.80         |
| 3.3 V regulator      | [LD1117](https://www.adafruit.com/product/2165)                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              | $1.25  | 1     | $1.25          |
| Motor driver battery | [3S Lipo Battery](https://www.amazon.com/Battery-5200mAh-Connector-Helicopter-Airplane/dp/B09CTSFH36?crid=3F188V0D0YCX5&dib=eyJ2IjoiMSJ9.jyo4za47YvWucWOzUaKFr80uOkVIMfll46IaXNw-PmawTAq3q-oeT-wfXTh7CKrLS5YhHVRJNDMsUSm-79EvxZBdhav3-YV3G7S62PwvkisLET31cl_oh2GDcgwwoCDqf8jKRDxLJdhQwgEggmKGTdHA10-LL2Aiur1sZATxqtPk22yVDOZ6ET6FGR9fX1tKkrveOkVFapJolaS_fz9gwbJkOHB6KpeqHZouFezOpKJ5-w2NsvhV_a3ucrQEv081EJy-bR_DZ3dMiY2zFsJVi97DAsCdFxuU8bq6vw7KS5E.z49qUy9-4LTxbCTatExTtK508nIXaAEhNDijkg0zErc&dib_tag=se&keywords=3s+lipo+batteries&qid=1792956253&sprefix=3s+lipo+batteries%2Caps%2C168&sr=8-23)                                                                                                                                                                                                                                                         | $28.99 | 1     | $28.99         |
| Controller battery   | [2S Lipo Battery](https://www.amazon.com/OVONIC-5200mAh-Connector-Airplane-Helicopter/dp/B07JJ4Q65Z?crid=1QFO37LYZCKC3&dib=eyJ2IjoiMSJ9._UZq0RCiVVcyfGfCTtssD3KEkNYn9Znc34CBdVCJBqfhUxD-R5JqrXAPMks6MSsRiaI1fbjTE0TU6S76mkBMISMoPLAmGa5PO8bsL3U4ffBuIyDA-mPwJIYu4oMv1xGkEBnIxlqxPZwGIPlFNpfpj39BWb8zH5gn0ySW_uGHrQN4UlN3ZPM6zUm0V7yAUrtAGfrWsFsBrQoxMmcVVWgHNY_Gi_HqtuSbZL5Y00NzH3GwH1rxZUv8FxDb5q18Ahb-SxbHtzVyPicm2MnQH9o09R_9-XfK6S2KUcd1RTpYZCw.I0VRoHX_9DRYRPPnGHhHeqqS2qAOMU-XBYihHGgjrlk&dib_tag=se&keywords=2s+lipo+batteries&qid=1792956427&sprefix=2s+lipo+batteries%2Caps%2C164&sr=8-9)                                                                                                                                                                                                                                                           | $14.99 | 1     | $14.99         |
| Wearable power       | Portable regulated supply                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   | $0.00  | 1     | $0.00          |
| Mechanical parts     | 3D-printed mounts and cargo tray                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            | $0.00  | 1     | $0.00          |
| Miscellaneous        | Connectors, wiring, fasteners                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               | $10.00 | 1     | $10.00         |
| Estimated subtotal   |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                             |        |       | $205.66        |
| 15% contingency      |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            |        |       | $236.51        |



## 1. Bill of Materials (BOM)

The proposed system consists of a wearable gesture controller and a four-wheel mobile robot. The major components are selected to support wireless gesture recognition, real-time closed-loop motor control, stable power distribution, and transportation of at least 200 g of cargo.

| Component | Selected Part | Qty. | Purpose and Justification |
|---|---|---:|---|
| Main microcontroller | STM32 Nucleo-F4 | 1 | Performs real-time motor control, generates PWM signals, reads wheel encoder feedback, and implements closed-loop PID speed control. |
| Wireless microcontrollers | ESP32 development boards | 2 | One ESP32 processes wearable gesture data; the other receives ESP-NOW commands and forwards them to the STM32 via UART. Supports the required 3 m wireless operating range. |
| Inertial measurement unit | LSM6DSO (6-axis IMU) | 1 | Measures hand acceleration and angular velocity through I²C for recognition of at least four gesture commands. |
| DC gearmotors with encoders | 12 V metal gearmotor with encoder | 4 | Provide propulsion for the four-wheel chassis. Encoder feedback enables independent closed-loop control of the left and right sides. |
| Motor drivers | 10 A, 5–30 V DC motor driver | 2 | Convert STM32 PWM and GPIO signals into bidirectional motor control. One driver controls each side of the differential-drive platform. |
| Robot battery | 3S LiPo battery (11.1 V nominal) | 1 | Powers the DC motors and robot electronics, supporting the required minimum 15-minute operating time. |
| Controller battery | 2S LiPo battery | 1 | Provides a separate battery supply for control electronics, subject to final power-distribution design. |
| Wearable power source | Portable rechargeable regulated supply | 1 | Independently powers the wearable ESP32 and IMU for untethered operation. |
| Voltage regulators | 5 V buck converter and LD1117 3.3 V regulator | 1 each | Provide regulated logic power supplies within ±5% of nominal voltage. |
| Robot chassis | Laser-cut acrylic and 3D-printed structure | 1 | Supports the motors, electronics, batteries, and cargo while maintaining a low center of gravity. |
| Cargo tray and mounts | 3D-printed components | 1 set | Secure the electronics and provide a removable tray capable of carrying at least 200 g. |
| Emergency-stop switch | Physical motor-power cutoff switch | 1 | Disconnects motor power immediately in unsafe conditions. |
| Wiring and connectors | Wires, connectors, fasteners | 1 set | Provide reliable electrical connections and mechanical assembly. |

### Component Selection Based on Requirements

**Gesture Recognition and Wireless Communication (SRS-01, SRS-02, HRS-05):** The LSM6DSO provides six-axis motion measurements for detecting predefined gestures. Two ESP32 boards communicate using ESP-NOW, allowing the wearable controller to send movement commands wirelessly over at least 3 m, with command-to-actuation latency below 500 ms.

**Motor Control and Encoder Feedback (HRS-01, HRS-02, SRS-04):** Four 12 V gearmotors with encoders provide differential-drive locomotion. The STM32 uses timer encoder interfaces to measure wheel speed and PWM outputs to control the motor drivers. Closed-loop PID control regulates the left and right wheel speeds independently.

**Mechanical and Power Requirements (HRS-03, HRS-06, HRS-07):** The custom chassis and cargo tray are designed to carry at least 200 g while maintaining stability. A 3S LiPo battery supplies motor power, while voltage regulators provide stable 5 V and 3.3 V logic supplies. The system must operate for at least 15 minutes and include a physical emergency-stop switch.

**System Safety (SRS-03, SRS-07):** The STM32 implements IDLE, MANUAL, and SAFETY_STOP states. Motor commands are disabled if valid wireless communication is lost for 500 ms, while the physical emergency-stop switch provides an independent hardware safety mechanism.

Link to BOM: [docs.google.com/spreadsheets/d/1z9VgOyjyJbqt170NbhPvdMZSBQE2kIOJAppHkaNy2o4/edit?gid=2071228825#gid=2071228825](https://docs.google.com/spreadsheets/d/1z9VgOyjyJbqt170NbhPvdMZSBQE2kIOJAppHkaNy2o4/edit?gid=2071228825#gid=2071228825)

### 8. Final Demo Goals

Our final demonstration will take place on a flat indoor floor with a controlled operating area.

The demonstration will include:

1. System Initialization: Power on the STM32 and ESP32 controllers, establish wireless communication, and calibrate the gesture controller.
2. Gesture-Controlled Navigation: Demonstrate forward movement, turning, and stopping.
3. Closed-Loop Motor Control: Demonstrate encoder feedback and speed regulation.
4. Cargo Transportation: Carry a lightweight object along a short indoor route.

The prototype will be operated under supervision at limited speeds and will not carry hazardous or fragile objects.

### 9. Sprint Planning

| Milestone  | Functionality Achieved                                                                                                             | Distribution of Work |
| ---------- | ---------------------------------------------------------------------------------------------------------------------------------- | -------------------- |
| Sprint #1  | Chassis assembly, power distribution, DC-DC regulators, STM32 bring-up, motor PWM, encoders, ESP32 communication, and wearable IMU | All members          |
| Sprint #2  | PID motor control, system integration, testing, and performance validation                                                        | All members          |
| MVP Demo   | Wireless motion control with basic chassis                                                                                         | All members          |
| Final Demo | Refine chassis and enclose electronic componens                                                                                    | All members          |

**This is the end of the Project Proposal section. The remaining sections will be filled out based on the milestone schedule.**

## Sprint Review #1

### Last week's progress

### Current state of project

### Next week's plan

## Sprint Review #2

### Last week's progress

### Current state of project

### Next week's plan

## MVP Demo

## Final Report

Don't forget to make the GitHub pages public website!
If you’ve never made a GitHub pages website before, you can follow this webpage (though, substitute your final project repository for the GitHub username one in the quickstart guide):  [https://docs.github.com/en/pages/quickstart](https://docs.github.com/en/pages/quickstart)

### 1. Video

### 2. Images

### 3. Results

#### 3.1 Software Requirements Specification (SRS) Results

| ID     | Description                                                                                               | Validation Outcome                                                                          |
| ------ | --------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------- |
| SRS-01 | The IMU 3-axis acceleration will be measured with 16-bit depth every 100 milliseconds +/-10 milliseconds. | Confirmed, logged output from the MCU is saved to "validation" folder in GitHub repository. |

#### 3.2 Hardware Requirements Specification (HRS) Results

| ID     | Description                                                                                                                        | Validation Outcome                                                                                                      |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | A distance sensor shall be used for obstacle detection. The sensor shall detect obstacles at a maximum distance of at least 10 cm. | Confirmed, sensed obstacles up to 15cm. Video in "validation" folder, shows tape measure and logged output to terminal. |
|        |                                                                                                                                    |                                                                                                                         |

### 4. Conclusion

## References
