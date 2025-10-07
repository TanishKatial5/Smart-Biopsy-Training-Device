# 🏥 Smart Biopsy Training Device with Real-Time Feedback and Active Guidance

A low-cost, sensor-driven medical training platform that provides real-time feedback and active correction for needle insertion procedures. This device helps novice clinicians develop precise motor control and procedural skills through integrated sensory feedback and automated angle correction.

[![Arduino](https://img.shields.io/badge/Arduino-00979D?style=flat&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![C++](https://img.shields.io/badge/C++-00599C?style=flat&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Medical Robotics](https://img.shields.io/badge/Medical-Robotics-red?style=flat)](#)

---

## 📘 Table of Contents
1. [Overview](#-overview)
2. [Key Features](#-key-features)
3. [System Architecture](#-system-architecture)
4. [Hardware Components](#-hardware-components)
5. [Software Implementation](#-software-implementation)
6. [Results](#-results)
7. [Installation & Setup](#-installation--setup)
8. [Usage](#-usage)
9. [Future Improvements](#-future-improvements)
10. [References](#-references)
11. [Author](#-author)
12. [License](#-license)

---

## 🎯 Overview

Minimally invasive procedures like needle biopsies require exceptional precision and technique. Inaccurate needle placement can lead to serious complications including missed diagnoses, hemorrhage, or tissue damage. Traditional training methods lack real-time feedback and corrective guidance, resulting in prolonged learning curves and increased patient risk.

This smart biopsy training device addresses these challenges by providing:
- **Real-time sensory feedback** on insertion angle and applied force
- **Active correction** through motorized angle adjustment
- **Visual alerts** via LCD display and LED indicators
- **Low-cost design** using Arduino and 3D-printed components

### Clinical Significance
- Reduces training time for needle-based procedures
- Improves procedural accuracy and safety
- Provides quantitative performance metrics
- Scalable for resource-limited educational settings

---

## ✨ Key Features

### 🎮 Real-Time Feedback System
- **Dual IMU tracking**: Monitors both needle angle and hand orientation
- **Force sensing**: Measures insertion pressure with FSR calibration
- **Visual feedback**: LCD display shows angle deviation and force readings
- **Audio/visual alerts**: Red LED warning for unsafe technique

### 🤖 Active Guidance Mechanism
- **Motorized correction**: Stepper motor adjusts needle angle in real-time
- **PI controller**: Maintains target insertion angle (52.5°) with quick response
- **±15° range of motion**: Provides corrective guidance within safe limits
- **Threshold-based activation**: Engages only when deviation exceeds ±7.5°

### 📊 Performance Monitoring
- **Angular deviation tracking**: Measures precision of needle insertion
- **Force measurement**: Monitors applied pressure (0-10 N range)
- **Task completion time**: Records procedural duration
- **NASA-TLX integration**: Assesses cognitive workload

---

## 🏗️ System Architecture

```
┌─────────────────────────────────────────────────────────┐
│                    Arduino Nano                          │
│                 (Main Controller)                        │
└──────┬──────────┬──────────┬──────────┬────────────┬────┘
       │          │          │          │            │
   ┌───▼───┐  ┌──▼──┐   ┌───▼───┐  ┌───▼────┐  ┌───▼───┐
   │ IMU 1 │  │IMU 2│   │  FSR  │  │Stepper │  │ LCD & │
   │(Needle│  │(Hand│   │(Force)│  │ Motor  │  │  LED  │
   │ Angle)│  │Angle│   │       │  │        │  │       │
   └───────┘  └─────┘   └───────┘  └────────┘  └───────┘
```

### Communication Protocol
- **I²C**: IMU sensors and LCD display (space-efficient)
- **Analog**: FSR force readings
- **Digital**: Stepper motor control and LED output

---

## 🔧 Hardware Components

### Electronics
| Component | Model | Purpose |
|-----------|-------|---------|
| Microcontroller | Arduino Nano | Main processing unit |
| IMU Sensors (×2) | MPU-6050 | Orientation tracking |
| Force Sensor | FSR (Force-Sensing Resistor) | Pressure measurement |
| Motor | Stepper Motor | Active angle correction |
| Display | LCD (I²C) | Visual feedback |
| Indicator | Red LED | Safety warning |

### Mechanical
- **3D-printed housing**: Custom enclosure for all components
- **Parallel linkage mechanism**: Translates motor rotation to needle pivot
- **Needle holder**: Secure mounting with corrective freedom
- **Ergonomic grip**: Comfortable hand positioning

### Design Considerations
- Lightweight construction for extended use
- Compact form factor for easy handling
- Accessible sensor calibration position
- Modular component mounting for maintenance

---

## 💻 Software Implementation

### Control Algorithm

#### 1. Sensor Data Acquisition
```cpp
// Read IMU data using MPU6050 library
MPU6050 needleIMU(0x68);
MPU6050 handIMU(0x69);

float needleAngle = calculateAngle(needleIMU);
float handAngle = calculateAngle(handIMU);
float force = readFSR();
```

#### 2. PI Controller for Angle Correction
```cpp
float targetAngle = 52.5;  // Target insertion angle
float Kp = 1.2;            // Proportional gain
float Ki = 0.5;            // Integral gain

float error = targetAngle - needleAngle;
integral += error * dt;
float correction = Kp * error + Ki * integral;

if (abs(error) > 7.5) {
    stepMotor(correction);
}
```

#### 3. Safety Thresholds
- **Force limit**: 5 N (triggers LED warning)
- **Angle tolerance**: ±7.5° (activates correction)
- **Target angle**: 52.5° (optimal for lung/liver biopsies)

### Libraries Used
- `MPU6050.h` - IMU sensor interface
- `LiquidCrystal_I2C.h` - LCD display control
- `Wire.h` - I²C communication
- `Stepper.h` - Motor control

### Signal Processing
- **Orientation calculation**: Derived from angular velocity and acceleration
- **FSR calibration**: Linear regression with known weights (0 N, 2 N)
- **Noise filtering**: Moving average for stable readings
- **Drift compensation**: Periodic IMU recalibration

---

## 📈 Results

### Performance Metrics

Testing was conducted across three conditions:
1. **Baseline**: No feedback or guidance
2. **Feedback-Only**: Visual LCD/LED feedback active
3. **Active Guidance**: Motor correction enabled

| Metric | Baseline | Feedback-Only | Active Guidance | Improvement |
|--------|----------|---------------|-----------------|-------------|
| **Angular Deviation** | 15.34° | 5.23° | 5.21° | **66% ↓** |
| **Maximum Force** | 12.98 N | 5.21 N | 4.67 N | **64% ↓** |
| **Task Completion** | 3.12 s | 4.21 s | 6.73 s | - |
| **NASA-TLX Score** | 61.3 | 43.7 | 38.0 | **38% ↓** |

### Key Findings
✅ **Precision improvement**: 66% reduction in angular deviation with active guidance  
✅ **Force reduction**: 64% decrease in applied pressure, reducing tissue damage risk  
✅ **Cognitive workload**: 38% lower NASA-TLX score indicates easier learning  
✅ **Safety compliance**: Both assisted modes kept force below 5 N threshold

### Visual Results

**Angular Deviation Over Time**
- Baseline: High variance, poor consistency
- Feedback-Only: Moderate improvement, user-dependent
- Active Guidance: Stable, minimal deviation

**Force Profile**
- Baseline: Frequent threshold violations (>5 N)
- Feedback-Only: Better control, occasional spikes
- Active Guidance: Smooth, consistent pressure application

---

## 🚀 Installation & Setup

### Prerequisites
```bash
# Arduino IDE (1.8.x or higher)
# USB cable for Arduino Nano
# Required libraries (install via Library Manager)
```

### Library Installation
1. Open Arduino IDE
2. Go to **Sketch → Include Library → Manage Libraries**
3. Install the following:
   - `MPU6050` by Electronic Cats
   - `LiquidCrystal I2C` by Frank de Brabander
   - `Wire` (built-in)
   - `Stepper` (built-in)

### Hardware Setup
1. **Print 3D housing** using provided STL files
2. **Assemble components**:
   - Mount Arduino Nano in housing
   - Install IMU sensors (I²C addresses: 0x68, 0x69)
   - Attach FSR along needle path
   - Connect stepper motor to parallel linkage
   - Wire LCD display and LED indicator
3. **Connect to computer** via USB

### Software Upload
```bash
# Clone repository
git clone https://github.com/TanishKatial5/Smart-Biopsy-Training-Device.git
cd Smart-Biopsy-Training-Device

# Open in Arduino IDE
open BiopsyTrainingDevice.ino

# Select board: Tools → Board → Arduino Nano
# Select port: Tools → Port → [Your Port]
# Upload: Sketch → Upload
```

---

## 📱 Usage

### Initial Calibration
1. Place device on flat surface
2. Press reset button to calibrate IMU zero positions
3. Wait for calibration confirmation (LCD display)

### Operating Modes

#### Mode 1: Feedback-Only
```
- LCD displays angle deviation and force
- LED warns when thresholds exceeded
- No motor correction
```

#### Mode 2: Active Guidance
```
- Full feedback as above
- Motor adjusts needle angle automatically
- Maintains 52.5° insertion angle
```

### Training Workflow
1. **Setup**: Calibrate device on target surface
2. **Practice**: Insert needle into training foam
3. **Monitor**: Watch LCD for real-time feedback
4. **Adjust**: Correct technique based on readings
5. **Review**: Check performance metrics after session

### LED Warning System
- 🟢 **Green/Off**: Force < 5 N, angle within tolerance
- 🔴 **Red**: Force ≥ 5 N OR angle deviation > 7.5°

---

## 🔮 Future Improvements

### Technical Enhancements
- [ ] Expand range of motion to ±30° with redesigned housing
- [ ] Add 6-DOF control (3 translation + 3 rotation axes)
- [ ] Implement Kalman filtering to reduce IMU drift
- [ ] Add wireless connectivity for remote monitoring
- [ ] Integrate haptic feedback for force sensation

### Calibration & Accuracy
- [ ] Multi-point FSR calibration for nonlinear response
- [ ] Automatic IMU drift compensation algorithm
- [ ] Temperature-compensated force readings
- [ ] Factory calibration profiles for consistency

### User Interface
- [ ] Touchscreen interface for parameter adjustment
- [ ] Bluetooth app for smartphone feedback
- [ ] Data logging and performance analytics
- [ ] Adjustable target angles via UI (not hardcoded)

### Clinical Validation
- [ ] Conduct trials with certified physicians
- [ ] Expand testing with larger sample size (n>30)
- [ ] Test with realistic tissue phantoms
- [ ] Validate against clinical outcome data

---

## 📚 References

1. Ferlay J, et al. (2021). Global cancer statistics 2020. *CA Cancer J Clin*, 71(3):209-249.
2. vanSonnenberg E, et al. (1982). Image-guided fine-needle aspiration biopsy. *Radiology*, 142(2):379-386.
3. Haddad FG, et al. (2020). Complications following percutaneous liver biopsy. *World J Hepatol*, 12(11):621-632.
4. Sabatini AM (2006). Quaternion-based strap-down integration method. *Med Biol Eng Comput*, 44(5):403-411.
5. Åström KJ, Hägglund T (2006). *Advanced PID Control*. ISA Society.
6. Hart SG, Staveland LE (1988). Development of NASA-TLX. *Advances in Psychology*, 52:139-183.

**Full reference list available in project documentation.**

---

## 👨‍💻 Author

**Tanish Katial**  
Mechanical Engineering Student  
Boston University

- 📧 Email: [your.email@bu.edu]
- 💼 LinkedIn: [linkedin.com/in/tanishkatial]
- 🔗 Portfolio: [your-portfolio.com]

### Project Context
Developed as part of **ME 571: Medical Instrumentation** course at Boston University, supervised by course faculty. This project demonstrates the application of control systems, sensor integration, and human factors engineering to medical device design.

---

## 📄 License

This project is released under the **MIT License**.

```
MIT License

Copyright (c) 2024 Tanish Katial

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

---

## 🙏 Acknowledgments

- **Course Instructor**: ME 571 Faculty, Boston University
- **Medical Advisors**: Clinical staff for procedural insights
- **3D Printing Lab**: Boston University Maker Space

---

## ⚠️ Disclaimer

This device is intended **for educational and training purposes only**. It is not approved for clinical use and should not be used on human subjects. All medical procedures should be performed by qualified healthcare professionals using approved medical equipment.

---

<div align="center">

**Made with ❤️ for safer medical training**

[⬆ Back to Top](#-smart-biopsy-training-device-with-real-time-feedback-and-active-guidance)

</div>