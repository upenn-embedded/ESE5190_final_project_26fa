## Sprint Review #1

### 1. Planning

#### Progress over the past week

We developed a communication path from the wearable glove to the robot controller. The glove ESP32 reads the LSM6DSO accelerometer and classifies hand tilt as forward, backward, left, right, or stop. The robot-side ESP32 receives those commands over ESP-NOW and forwards them to the STM32 over UART.

The receiver sends a stop command if more than 400 ms pass without a valid wireless packet. The STM32 bench sketch logs received commands and uses its onboard LED to indicate movement or stop. It also defaults to stop if it receives no valid UART command for more than 250 ms.

**Proof of work:** 
<img src="Images/P1.jpg" alt="Arduino IDE connection screenshot" width="500">

#### Current state of the project

The glove, wireless receiver, and STM32 UART bench code are ready for communication testing. We are laser-cutting the chassis while we wait for the motors to arrive. Once the chassis is cut and the motors are delivered, we can assemble the robot.

**Challenge or change from the original plan:** We moved the tracking feature to a stretch goal so we can prioritize robot assembly and glove-controlled driving. 

#### Plan for next week

| Task | Goal |
| --- | --- |
| Assemble the robot | Once the motors arrive and the chassis is cut, mount the motors, electronics, and power components, then secure the wiring. |
| Control the robot with the glove | The robot moves forward, backward, left, and right in response to glove gestures and stops when the glove returns to neutral. |
| Test and improve the robot | Verify all five commands and confirm the robot stops if the wireless link drops. Record any issues, make improvements, and retest. |

### 2. HRS Verification

**HRS-05.** The wireless controller shall operate over a minimum unobstructed distance of 3 m.

**Method.** Place the glove and robot-side ESP32 3 m apart with a clear line of sight. Perform a known sequence of gestures and record the receiver's serial output. Compare the intended commands with the commands received.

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
| Forward | 5 | 5 | 100% |
| Left | 5 | 5 | 100% |
| Right | 5 | 5 | 100% |
| Backward | 5 | 5 | 100% |
<img src="Images/backward.jpg" alt="Arduino IDE connection screenshot" width="500">
<img src="Images/forward.jpg" alt="Arduino IDE connection screenshot" width="500">
<img src="Images/left.jpg" alt="Arduino IDE connection screenshot" width="500">
<img src="Images/right.jpg" alt="Arduino IDE connection screenshot" width="500">



