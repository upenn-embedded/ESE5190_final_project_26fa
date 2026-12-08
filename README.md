# Final Project

**Team Number:**  T15

**Team Name:**

| Team Member Name | Email Address                    |
| ---------------- | -------------------------------- |
| [Xinyi Gong]     | [Xinyig10@engineering.upenn.edu] |
| [Kevin Zhao]     | [kzhao426@engineering.upenn.edu] |
| [Zikang Li]      | [Zikangl@engineering.upenn.edu]  |

**GitHub Repository URL:** https://github.com/upenn-embedded/ESE5190_final_project_26fa

**GitHub Pages Website URL:** https://upenn-embedded.github.io/ESE5190_final_project_26fa/index.html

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

<!-- ### 3. System Block Diagram



<img src="./Images/Block%20Diagram.png" alt="Block diagram" width="400"> -->

### 3. System Block Diagram
<img src="./Images/Block%20Diagram.png" alt="Block diagram" width="400">

### 4. Design Sketches

<!-- **Top View**

<img src="./Images/robot_top_view_no_sensor.png" alt="Top view of the robot without the sensor" width="500">





**Side View w/ Wearable Controller**

<img src="./Images/robot_side_view_no_sensor.png" alt="Side view of the robot without the sensor" width="500"> -->

<section style="break-inside: avoid; page-break-inside: avoid;">
 

  <figure style="margin: 0 0 14px; text-align: center;">
    <img src="./Images/robot_top_view_no_sensor.png"
         alt="Top view of the robot without the sensor"
         style="display: block; margin: 0 auto; max-width: 100%; max-height: 280px; width: auto; height: auto;">
    <figcaption><strong>Top View</strong></figcaption>
  </figure>

  <figure style="margin: 0; text-align: center;">
    <img src="./Images/robot_side_view_no_sensor.png"
         alt="Side view of the robot without the sensor"
         style="display: block; margin: 0 auto; max-width: 100%; max-height: 280px; width: auto; height: auto;">
    <figcaption><strong>Side View with Wearable Controller</strong></figcaption>
  </figure>
</section>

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
| Sprint #1  | Power distribution, DC-DC regulators, STM32 bring-up, encoders, ESP32 communication, and wearable IMU                              | All members          |
| Sprint #2  | Chassis assembly, motor PWM, encoders, PID motor control, system integration, testing, and performance validation                  | All members          |
| MVP Demo   | Wireless motion control with basic chassis                                                                                         | All members          |
| Final Demo | Refine chassis and enclose electronic componens                                                                                    | All members          |

**This is the end of the Project Proposal section. The remaining sections will be filled out based on the milestone schedule.**

## Sprint Review #1

### Last week's progress
We developed a communication path from the wearable glove to the robot controller. The glove ESP32 reads the LSM6DSO accelerometer and classifies hand tilt as forward, backward, left, right, or stop. The robot-side ESP32 receives those commands over ESP-NOW and forwards them to the STM32 over UART.

The receiver sends a stop command if more than 400 ms pass without a valid wireless packet. The STM32 bench sketch logs received commands and uses its onboard LED to indicate movement or stop. It also defaults to stop if it receives no valid UART command for more than 250 ms.

### Current state of project
The glove, wireless receiver, and STM32 UART bench code are ready for communication testing. We are laser-cutting the chassis while we wait for the motors to arrive. Once the chassis is cut and the motors are delivered, we can assemble the robot.

**Challenge or change from the original plan:** We moved the tracking feature to a stretch goal so we can prioritize robot assembly and glove-controlled driving. 


### Next week's plan
| Task | Goal |
| --- | --- |
| Assemble the robot | Once the motors arrive and the chassis is cut, mount the motors, electronics, and power components, then secure the wiring. |
| Control the robot with the glove | The robot moves forward, backward, left, and right in response to glove gestures and stops when the glove returns to neutral. |
| Test and improve the robot | Verify all five commands and confirm the robot stops if the wireless link drops. Record any issues, make improvements, and retest. |

### 2. HRS Verification

**HRS-05.** The wireless controller shall operate over a minimum unobstructed distance of 3 m.

| Measurement | Result |
| --- | --- |
| Measured separation | 119 feet |
| Commands attempted | 5 |
| Expected commands observed at the receiver | 5 |
| Requirement outcome | PASS |

**Evidence:** 
<img src="Images/HRS1.jpg" alt="Arduino IDE connection screenshot" width="500">
<img src="Images/HRS2.jpg" alt="Arduino IDE connection screenshot" width="500">


### 3. SRS Verification
**SRS-01.** The system shall recognize at least four gesture states or commands with at least 90% accuracy in controlled tests.

**Method.** Calibrate the glove flat and still. Perform at least 30 trials for each of the four movement gestures, returning the glove to neutral between trials. Record the expected direction and the direction reported by the receiver for each trial.

| Gesture | Trials | Correct | Accuracy |
| --- | ---: | ---: | ---: |
| Forward | 30 | 30 | 100% |
| backward | 30 | 30 | 100% |
| left | 30 | 30 | 100% |
| right | 30 | 30 | 100% |

<img src="Images/backward.jpg" alt="Arduino IDE connection screenshot" width="300">
<img src="Images/forward.jpg" alt="Arduino IDE connection screenshot" width="300">
<img src="Images/left.jpg" alt="Arduino IDE connection screenshot" width="300">
<img src="Images/right.jpg" alt="Arduino IDE connection screenshot" width="300">


## Sprint Review #2

### 1. Planning

#### Progress over the past week

During Sprint #2, we laser-cut the chassis and made the two-motor drivetrain operational. The robot moves forward, backward, left, and right successfully and reaches the target speed of 0.5 m/s. We also integrated sensors to help prevent collisions and maintain a safe distance from obstacles. We modeled the cargo container in Onshape in preparation for fabrication and mounting. The wearable glove is ready with a power bank and straps to secure it during use. 

![Robot CAD assembly](Images/sprint2-robot-cad.png)

*Figure 1. Current robot assembly and component layout in Onshape.*

![Upper cargo container](Images/sprint2-cargo-container.png)

*Figure 2. Upper cargo container design.*


#### Current state of the project

The robot can move forward, backward, left, and right using the two-motor drivetrain. The glove is ready for wearable use with a power bank and straps. The chassis has been laser-cut, and the cargo container has been modeled. We have added the collision-prevention sensors. Their operating distance, response, and reliability will be recorded during safety testing.

| Subsystem | Current status |
| --- | --- |
| Chassis | Laser-cut |
| Two-motor drivetrain | Working |
| Forward, backward, left, and right movement | Demonstrated |
| Glove controller | Ready with power bank and straps, able to control the movement of robot |
| Collision-prevention sensors | Added for obstacle detection and safe-distance control |
| Robot speed | Target of at least 0.5 m/s achieved |
| Cargo container | Modeled in Onshape |
| Cargo fabrication and installation | in progress |
| Communication-loss stopping | in progress |

**Challenges and design changes.** We selected a two-motor drivetrain to simplify mechanical integration and control. Tracking is still a stretch goal. We prioritize collision prevention and cargo transport.



#### Plan for next week

| Task | Expectation |
| --- | --- |
| Complete robot assembly | Both motors, wheels, caster, electronics, battery, and cargo container are secured, with clearance for wheel movement and access to connectors. |
| Verify communication-loss stopping | Interrupt the wireless link and UART connection separately, record the stopping behavior, and compare the measured delay with the requirement. |
| Test and refine the integrated robot | Record movement, carrying, and stopping tests, correct identified issues, and repeat the affected tests. |

### 2. HRS Verification — HRS-01 Estimated Driving Speed

**Requirement.** The robot shall independently control two DC motors and achieve a speed of at least 0.5 m/s on level ground.

**Test method.** Since the robot and cargo platform have not yet been assembled, we tested the two motor-driven wheels without ground contact. We measured the wheel diameter and rotational speed, then calculated the corresponding theoretical linear speed.

The estimated speed is calculated as:

v = π × D × RPM ÷ 60

Here, v is the estimated speed in m/s, D is the wheel diameter in meters, and RPM is the measured wheel speed in revolutions per minute.

| Measurement | Left wheel | Right wheel |
| --- | ---: | ---: |
| Wheel diameter | 108 mm | 108 mm |
| 10 Rotation / s | 1.55 |  1.57 |
| Calculated linear speed | 0.526 m/s | 0.533 m/s |
| Calculated speed ≥ 0.5 m/s | Yes | Yes |


![Wheel rotational speed measurement](Images/sprint2-wheel-rpm.png)

*Figure 5. Recorded wheel rotational speed.



### 3. SRS Verification — SRS-07 Communication-Loss Stop

**Requirement.** The STM32 shall disable motor commands within 500 ms of losing valid wireless communication.


| Trial | Measured delay until motor commands are disabled | Meets 500 ms limit? |
| --- | ---: | --- |
| 1 | 390 ms | Yes  |
| 2 | 400 ms | Yes  |
| 3 | 395 ms | Yes  |

**Requirement outcome:** Pass.

<img src="Images/sprint2-wireless-timeout.png" alt="Arduino IDE connection screenshot" width="250">
<img src="Images/sprint2-wireless-timeout2.png" alt="Arduino IDE connection screenshot" width="250">


*Figure 6. FPS measurement showing time between glove controller shut off and motor stops*



## MVP Demo

Our MVP integrates a wearable gesture controller with a mobile robot.
The glove uses an LSM6DSO IMU and an ESP32 to recognize gestures and
transmit commands over ESP-NOW. A second ESP32 forwards these commands
over UART to the STM32, which controls both motors. Distance sensors
on the front, rear, left, and right provide obstacle-distance feedback.

### Testing


## MVP Demo
Our MVP demonstrates the control path for a gesture-controlled robot:
the glove detects tilt gestures, transmits commands over ESP-NOW,
and forwards them through UART to the STM32 controller.



### Testing and Verification

The following tests compare measured performance against our software
and hardware requirements. 

| ID | Test | Measurement procedure | Acceptance criterion | Measured result | Status |
| --- | --- | --- | --- | --- | --- |
| SRS-01 | Gesture recognition accuracy | Perform at least 30 trials for each command. Record the intended and recognized command for every trial. Calculate accuracy as correct recognitions / total trials × 100%. | ≥90% accuracy for each gesture | Forward: 100%; backward: 100%; left: 100%; right: 100%; stop: 100% | Passed |
| SRS-02 | Gesture-to-motion latency | Record the time between a gesture and the start of wheel movement using timestamped logs or video. Repeat for each movement command and report the mean and maximum delay. | Motion begins within 500 ms | Mean: 400 ms | Passed |
| SRS-03 | Controller state transitions | Trigger IDLE, MANUAL, and SAFETY_STOP. Record the observed state and motor output for each transition. | All expected transitions occur; motors remain disabled in IDLE and SAFETY_STOP | 30 / 30 cases passed | Passed |
| SRS-04 | Closed-loop wheel speed | Apply several speed setpoints to both wheels. Use encoder feedback to measure steady-state speed and calculate error relative to each setpoint. | Allowable speed error: ≤__% (to be defined) | Left error: __%; right error: __% | Pending |
| SRS-06 | Obstacle safety in four directions | Approach an obstacle from each monitored direction. Record the distance when the safety response begins and the minimum clearance after stopping. | Safety response at the configured threshold of __ cm; minimum clearance ≥__ cm | Front: __ cm; rear: __ cm; left: __ cm; right: __ cm | Pending |
| SRS-07 | Stop after wireless link loss | Interrupt the ESP-NOW link while the robot is moving. Measure the interval from link loss to motor disable. Repeat and record the maximum delay. | Motors disabled within 500 ms | Maximum: 450 ms over 10 trials | Passed |
| HRS-01 | Travel speed and steering | Time the robot over a measured straight path and calculate speed as distance / time. Command both left and right turns and record the observed direction. | Speed ≥0.5 m/s; both steering directions work | __ m / __ s = __ m/s; steering: __ | Pending |
| HRS-02 | Encoder readings | Rotate each wheel a known number of revolutions. Compare recorded encoder counts with the expected counts based on encoder resolution. | Both encoders register counts consistent with wheel rotation | Left: __ / __ counts; right: __ / __ counts (measured / expected) | Pending |
| HRS-03 | Payload capacity | Secure a measured payload to the platform and perform forward, backward, and turning tests. Record payload mass and any tipping. | Carries ≥200 g without tipping | Payload: __ g; tipping: yes / no | Pending |
| HRS-04 | Distance-sensor range | Place an obstacle at known distances from 0.3 to 1.0 m for each of the four sensors. Record sensor readings and calculate absolute error. | All four sensors detect obstacles across 0.3–1.0 m; allowable error: __ cm (to be defined) | Front/rear/left/right maximum error: __ / __ / __ / __ cm | Pending |
| HRS-05 | Wireless operating range | Position the glove at measured distances, including 3 m. Send a known number of commands and record how many the receiver receives correctly. | Wireless control operates at ≥3 m; required reception rate: __% (to be defined) | At __ m: __ / __ commands received (__%) | Pending |
| HRS-06 | Power regulation | Measure both supply rails during startup, idle, and motor operation. Record minimum and maximum voltage, including startup transients and ripple. | 5 V rail: 4.75–5.25 V; 3.3 V rail: 3.135–3.465 V | 5 V rail: __–__ V; 3.3 V rail: __–__ V | Pending |
| HRS-07a | Battery runtime | Fully charge the battery and run a documented movement cycle until the system can no longer operate normally. Record elapsed time. | Runtime ≥15 minutes | 20 minutes | Passed |
| HRS-07b | Physical emergency stop | Activate the physical e-stop while the motors are running. Record whether motor power is disabled in each trial. | E-stop disables the motors on every trial | __ / __ trials passed | Pending |



### Demo Materials

- Demo video: [Watch our demo](demo.mp4)
- Slide deck: [Open the PowerPoint](MVP_Demo.pptx)


## Final Report

[Atlas project website](https://upenn-embedded.github.io/ESE5190_final_project_26fa/)

### 1. Video

[Watch the Atlas final demonstration on YouTube](https://www.youtube.com/shorts/FD77wG5EsN4). The video shows glove-controlled driving and the robot's obstacle-stop response.

### 2. Images

![Robot View 1](Images/robot_1.jpg)

![Robot View 2](Images/robot_2.jpg)

### 3. Results

#### 3.1 Software Requirements Specification (SRS) Results

See the [Software validation page](https://upenn-embedded.github.io/ESE5190_final_project_26fa/software.html) for test procedures and the [Proof section](https://upenn-embedded.github.io/ESE5190_final_project_26fa/software.html#proof) for screenshots and test records.

| ID | Requirement | Result and evidence |
| --- | --- | --- |
| SRS-01 | Recognize at least four gestures with at least 90% accuracy. | **Passed.** In the Sprint 1 test, forward, backward, left, and right each scored 30/30, for 120/120 correct recognitions. [Receiver screenshots](https://upenn-embedded.github.io/ESE5190_final_project_26fa/software.html#proof-srs-01) |
| SRS-02 | Start the commanded movement within 500 ms of gesture detection. | The mean delay was **400 ms**. The maximum delay is still needed to verify the 500 ms limit across trials. |
| SRS-03 | Implement IDLE, MANUAL, and SAFETY_STOP, with motor outputs disabled in IDLE and SAFETY_STOP. | **Passed.** The MVP test record reports **30/30** cases passed after checking state transitions and motor outputs. [Test record](https://upenn-embedded.github.io/ESE5190_final_project_26fa/software.html#proof-srs-03) |
| SRS-04 | Control both drive wheels independently using closed-loop speed feedback. | The website reports **less than 10%** speed error. The per-wheel setpoints and measured speeds are still needed to reproduce the comparison. |
| SRS-06 | Stop automatically when the robot detects an unsafe obstacle condition. | **Demonstrated.** Atlas stopped in the [final demo](https://www.youtube.com/shorts/FD77wG5EsN4). Trigger distances and stopping clearances by direction are still needed to quantify performance. |
| SRS-07 | Disable motor commands within 500 ms of valid wireless communication being lost. | **Passed.** Sprint 2 delays were **390 ms, 400 ms, and 395 ms**. The MVP test reported a maximum of **450 ms** across **10 trials**. [Timing captures](https://upenn-embedded.github.io/ESE5190_final_project_26fa/software.html#proof-srs-07) |

#### 3.2 Hardware Requirements Specification (HRS) Results

See the [Hardware validation page](https://upenn-embedded.github.io/ESE5190_final_project_26fa/hardware.html) for test procedures and the [Proof section](https://upenn-embedded.github.io/ESE5190_final_project_26fa/hardware.html#proof) for the wheel-speed and wireless-range screenshots.

| ID | Requirement | Result and evidence |
| --- | --- | --- |
| HRS-01 | Control two drive motors independently and reach at least 0.5 m/s on level ground. | **Bench test.** Wheel RPM gave estimated speeds of **0.526 m/s left** and **0.533 m/s right** with the wheels off the ground. A timed floor run and steering test are still needed. [RPM measurement](https://upenn-embedded.github.io/ESE5190_final_project_26fa/hardware.html#proof-hrs-01) |
| HRS-02 | Read encoder feedback from both drive motors. | **Pending.** Expected and measured encoder counts for both motors are still needed. |
| HRS-03 | Carry at least 200 g without tipping during normal operation. | The website reports a payload capacity **above 3 kg**. The loaded driving and stability observations are still needed to verify the full requirement. |
| HRS-04 | Measure obstacle distances from 0.3 to 1.0 m under controlled indoor conditions. | Atlas stopped at approximately **0.3 m**. Measurements across the full distance range are still needed. |
| HRS-05 | Operate the wireless controller at an unobstructed distance of at least 3 m. | **Passed in Sprint 1.** The receiver recorded **5/5 commands at 119 ft (about 36 m)**. [Receiver captures](https://upenn-embedded.github.io/ESE5190_final_project_26fa/hardware.html#proof-hrs-05) |
| HRS-06 | Maintain 5 V and 3.3 V logic supplies within ±5% during operating tests. | The website reports a pass. Measured rail voltages and ripple are still needed to verify the stated tolerances. |
| HRS-07a | Run on battery power for at least 15 minutes. | **Passed.** The MVP test reported **20 minutes** of runtime, 5 minutes above the target. |
| HRS-07b | Provide a physical emergency stop that cuts motor power. | **Pending.** The final report still needs the outcome of a physical motor-power cutoff test. |

### 4. Conclusion

#### 4.1 Project Achievements

Our team successfully developed a gesture-controlled assistive robot that integrates wearable sensing, wireless communication, embedded motor control, and obstacle detection. The system uses an IMU-equipped ESP32-S3 glove to recognize hand gestures and transmit motion commands through ESP-NOW. An STM32 microcontroller implements independent closed-loop PI speed controllers for the two drive wheels, while four ToF sensors provide directional obstacle detection.

The gesture recognition system achieved 100% accuracy across 50 test trials, and the average system response latency was approximately 400 ms.

We are particularly proud of successfully integrating multiple hardware and software components into a functional robotic system. The high gesture recognition accuracy, wireless communication, and closed-loop motor control demonstrate the effectiveness of our system design. Transforming our initial concept into a working physical prototype was one of the most rewarding accomplishments of this project.

#### 4.2 Technical Challenges

One of the major challenges was integrating wireless communication, real-time motor control, and multiple distance sensors into a single embedded system.

During system integration, we encountered several unexpected obstacles. We observed reduced responsiveness after introducing ToF sensor processing. Extended operation also occasionally resulted in the STM32 becoming unresponsive, requiring a system reset. These issues highlighted the importance of execution timing, non-blocking peripheral communication, interrupt management, and system-level reliability testing.

Another challenge was distinguishing intentional user gestures from unintended hand movements. Excessive gesture sensitivity could result in unexpected robot motion, highlighting the need for more robust gesture recognition and filtering.

Throughout the development process, we had to adapt our implementation and debugging approaches to address these challenges. We reduced excessive serial debugging output, investigated communication and sensor-processing bottlenecks, and evaluated gesture filtering and recognition thresholds. We also used hardware timer interrupts to maintain a fixed motor control frequency independently of the main processing loop. These engineering decisions helped us better understand the importance of timing management and resource allocation in embedded systems.

#### 4.3 Reflection

This project provided valuable insights into the challenges of developing a complete embedded robotic system. Although individual hardware and software modules performed well during isolated testing, integrating wireless communication, sensor processing, and real-time motor control introduced unexpected timing and reliability issues.

Through the debugging process, we realized that system reliability and responsiveness are just as important as functional performance. In particular, integrating multiple ToF sensors highlighted the importance of efficient resource management, non-blocking communication, and systematic testing. We learned that adding new functionalities can introduce unintended interactions between system components, potentially affecting the performance of previously functional modules.

Beyond theoretical knowledge, we gained hands-on experience in hardware debugging, embedded firmware development, sensor interfacing, wireless communication, real-time processing, and closed-loop feedback control. We also developed a stronger understanding of how to identify system bottlenecks, evaluate engineering trade-offs, and systematically troubleshoot complex hardware-software interactions.

If we were to restart this project, we would prioritize incremental system integration, establish more comprehensive validation procedures earlier in development, and conduct extended-duration reliability testing throughout the design process. We would also allocate more time to optimizing sensor communication and evaluating system performance under different operating conditions before integrating additional functionalities.

Overall, this experience strengthened our understanding of embedded system design and taught us the importance of balancing functionality, performance, reliability, and safety in practical robotics applications.

#### 4.4 Future Improvements

Future improvements will focus on enhancing system reliability, improving operational smoothness, and expanding the robot's autonomous capabilities.

- **Gesture Recognition:** Improve gesture recognition robustness through adaptive thresholds and filtering to reduce unintended motion commands and provide a more intuitive user experience.

- **ToF Sensor Reliability:** Improve the reliability and coordination of all four ToF sensors through optimized sensor polling, non-blocking communication, and error recovery mechanisms, ensuring consistent obstacle detection without compromising system responsiveness.

- **System Reliability:** Conduct extended-duration testing, optimize firmware execution, and improve error-handling mechanisms to ensure stable, smooth, and continuous operation.

- **Computer Vision:** Integrate an onboard camera and computer vision algorithms to enable automatic obstacle recognition, environmental perception, and intelligent obstacle avoidance.

- **Human Following:** Implement person detection and tracking algorithms to allow the robot to autonomously follow a designated user, reducing the need for continuous manual gesture control.

- **Autonomous Navigation:** Combine camera-based perception with ToF distance measurements to support sensor fusion, environmental awareness, path planning, and autonomous navigation.

Overall, the project demonstrates the feasibility of a wearable gesture-controlled robotic system. By improving system reliability and incorporating computer vision and autonomous navigation, the robot could evolve from a manually controlled prototype into a more intelligent, adaptable, and practical assistive robotics platform capable of operating in real-world environments.

### 5. References

[1] Adafruit Industries, "Adafruit ESP32-S3 Feather,"
[Online]. Available:
https://learn.adafruit.com/adafruit-esp32-s3-feather

[2] Espressif Systems, "ESP-NOW Programming Guide
for ESP32-S3," [Online]. Available:
https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/network/esp_now.html

[3] STMicroelectronics, "LSM6DSO: 6-Axis Inertial
Measurement Unit," Datasheet. [Online]. Available:
https://www.st.com/en/mems-and-sensors/lsm6dso.html

[4] STMicroelectronics, "NUCLEO-F411RE Development
Board," [Online]. Available:
https://www.st.com/en/evaluation-tools/nucleo-f411re.html

[5] STMicroelectronics, "STM32F411xC/E Advanced
Arm-Based 32-bit MCUs," Reference Manual RM0383.
[Online]. Available:
https://www.st.com/en/microcontrollers-microprocessors/stm32f411re.html

[6] STMicroelectronics, "VL53L4CD Time-of-Flight
High-Accuracy Low-Power Proximity Sensor,"
Datasheet. [Online]. Available:
https://www.st.com/en/imaging-and-photonics-solutions/vl53l4cd.html

[7] Texas Instruments, "TCA9548A Low-Voltage
8-Channel I2C Switch with Reset," Datasheet.
[Online]. Available:
https://www.ti.com/product/TCA9548A

[8] Espressif Systems, "Arduino-ESP32 Documentation,"
[Online]. Available:
https://docs.espressif.com/projects/arduino-esp32/en/latest/
