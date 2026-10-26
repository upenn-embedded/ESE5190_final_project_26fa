# Final Project

**Team Number:**  T15

**Team Name:**  

| Team Member Name | Email Address       |
|------------------|---------------------|
| [Xinyi Gong]         | [Xinyig10@engineering.upenn.edu]           |
| [Kevin Zhao]         | [kzhao426@engineering.upenn.edu]           |
| [Zikang Li]         | [Zikangl@engineering.upenn.edu]           |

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
<img width="1066" height="2048" alt="image" src="https://github.com/user-attachments/assets/e8c00094-a118-45a0-914c-103230eb6e84" />

### 4. Design Sketches

### 5. Software Requirements Specification (SRS)

**5.1 Definitions, Abbreviations**

Here, you will define any special terms, acronyms, or abbreviations you plan to use for hardware

**5.2 Functionality**

| ID     | Description                                                                                                                                                                                                              |
| ------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| SRS-01 | The IMU 3-axis acceleration will be measured with 16-bit depth every 100 milliseconds +/-10 milliseconds                                                                                                                 |
| SRS-02 | The distance sensor shall operate and report values at least every .5 seconds.                                                                                                                                           |
| SRS-03 | Upon non-nominal distance detected (i.e., the trap mechanism has changed at least 10 cm from the nominal range), the system shall be able to detect the change and alert the user in a timely manner (within 5 seconds). |
| SRS-04 | Upon a request from the user, the system shall get an image from the internal camera and upload the image to the user system within 10s.                                                                                 |

### 6. Hardware Requirements Specification (HRS)

**6.1 Definitions, Abbreviations**

Here, you will define any special terms, acronyms, or abbreviations you plan to use for hardware

**6.2 Functionality**

| ID     | Description                                                                                                                        |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | A distance sensor shall be used for obstacle detection. The sensor shall detect obstacles at a maximum distance of at least 10 cm. |
| HRS-02 | A noisemaker shall be inside the trap with a strength of at least 55 dB.                                                           |
| HRS-03 | An electronic motor shall be used to reset the trap remotely and have a torque of 40 Nm in order to reset the trap mechanism.      |
| HRS-04 | A camera sensor shall be used to capture images of the trap interior. The resolution shall be at least 480p.                       |

### 7. Bill of Materials (BOM)


### 8. Final Demo Goals


### 9. Sprint Planning

| Milestone  | Functionality Achieved | Distribution of Work |
| ---------- | ---------------------- | -------------------- |
| Sprint #1  |                        |                      |
| Sprint #2  |                        |                      |
| MVP Demo   |                        |                      |
| Final Demo |                        |                      |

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

