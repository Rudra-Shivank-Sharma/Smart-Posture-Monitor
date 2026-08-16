# Smart Multi-Sensor Posture Monitoring and Correction System Using ESP32

A low-cost, multi-sensor posture monitoring system designed to detect incorrect sitting posture and provide real-time corrective feedback using an ESP32 microcontroller.

The system monitors **neck posture, back posture, and sitting pressure** using two flex sensors and an FSR sensor. Sensor readings are processed by the ESP32 and used to determine posture status, calculate a posture score, and activate corrective alerts when poor posture is detected.

## 📸 Project Prototype

![Project Prototype](Hardware/Prototype.jpeg)

## 🎯 Problem Statement

Students and office workers often spend long periods sitting while studying or working. Maintaining an incorrect sitting posture for extended periods can contribute to neck and back discomfort.

Many existing posture monitoring approaches rely on limited sensing areas or single-sensor measurements. This project explores a low-cost multi-sensor approach for monitoring different aspects of sitting posture.

## 💡 Proposed Solution

The system uses multiple sensors to monitor the user's posture:

* **Flex Sensor 1** — monitors neck posture
* **Flex Sensor 2** — monitors back posture
* **FSR Sensor** — monitors pressure distribution on the seat
* **ESP32** — collects and processes sensor data
* **LED** — provides visual feedback
* **Buzzer** — provides audible feedback

The sensor readings are compared with predefined threshold values to classify the user's posture.

## ⚙️ How It Works

```text
        Neck Flex Sensor
               │
        Back Flex Sensor
               │
           FSR Sensor
               │
               ▼
            ESP32
               │
       Sensor Data Processing
               │
               ▼
      Posture Detection Logic
          ┌────┴────┐
          │         │
      Good Posture  Poor Posture
          │         │
          ▼         ▼
     Continue     Alert User
     Monitoring   ├── Buzzer
                  └── LED
               │
               ▼
        Posture Score
```

### Working Process

1. The sensors collect posture-related readings.
2. The ESP32 receives the sensor data.
3. Sensor readings are compared against predefined thresholds.
4. The system determines whether the posture is correct or incorrect.
5. If poor posture persists, corrective alerts are activated.
6. A posture score is generated to represent the quality of the user's posture.

## 🔧 Hardware Components

| Component               | Purpose                                  |
| ----------------------- | ---------------------------------------- |
| ESP32 Development Board | Main microcontroller and data processing |
| Flex Sensor ×2          | Neck and back posture monitoring         |
| FSR Sensor              | Seat pressure monitoring                 |
| Buzzer                  | Audible posture alert                    |
| LED                     | Visual posture indication                |
| Breadboard              | Circuit prototyping                      |
| Connecting Wires        | Electrical connections                   |
| Power Supply            | System power                             |

## 🧠 Sensor Configuration

The current implementation uses the following ESP32 pins:

| Sensor / Component | ESP32 Pin |
| ------------------ | --------: |
| Neck Flex Sensor   |   GPIO 34 |
| Back Flex Sensor   |   GPIO 35 |
| FSR Sensor         |   GPIO 32 |
| LED                |   GPIO 25 |
| Buzzer             |   GPIO 26 |

## 📊 Posture Scoring

The system uses a scoring mechanism to provide an easy-to-understand indication of posture quality.

| Posture Condition | Neck   | Back   | Seat Pressure | Score | Alert    |
| ----------------- | ------ | ------ | ------------- | ----: | -------- |
| Correct Posture   | Normal | Normal | Balanced      |    92 | No Alert |
| Slight Bend       | Medium | Medium | Balanced      |    72 | Warning  |
| Slouching         | High   | High   | Unbalanced    |    45 | Alert    |

These values are based on the testing documented in the project research paper.

## 🧪 Testing and Results

The system was tested under different sitting conditions, including:

* Correct sitting posture
* Slight bending
* Significant slouching

During testing, the flex sensor readings changed with neck and back bending, while the FSR detected changes in seating pressure.

The alert mechanism was tested using the buzzer, LED and vibration feedback described in the project documentation.

### Good Posture

![Good Posture](Results/GoodPosture.jpeg)

### Bad Posture

![Bad Posture](Results/BadPosture.png)

## 🔌 Circuit Diagram

![Circuit Diagram](Hardware/CircuitDiagram.jpeg)

## 🔄 System Block Diagram

![Block Diagram](Hardware/BlockDiagram.jpeg)

## 💻 Software

The main firmware was developed for the ESP32 using the Arduino development environment.

### Main software components

* ESP32 firmware
* Sensor data acquisition
* Threshold-based posture detection
* Posture scoring
* Alert control
* ESP32 web-server functionality

## 📁 Repository Structure

```text
Smart-Posture-Monitor/
│
├── Code/
│   └── ASEPCode2.0.ino
│
├── Hardware/
│   ├── BlockDiagram.jpeg
│   ├── CircuitDiagram.jpeg
│   └── Prototype.jpeg
│
├── Results/
│   ├── BadPosture.png
│   └── GoodPosture.jpeg
│
├── Documentation/
│   ├── Project Poster.pdf
│   └── Research Paper.pdf
│
└── README.md
```

## 🚀 Future Scope

The project can be further developed by adding:

* A dedicated mobile or web application
* Bluetooth/Wi-Fi based monitoring
* Cloud-based posture history
* A more compact wearable implementation
* Personalized posture recommendations
* AI-based posture analysis

These are proposed future enhancements and are not presented as currently implemented features.

## 👥 Team

**Group 14 — AIDS-E, B-3**
Vishwakarma Institute of Technology, Pune

* **Rudra Sharma** — Group Leader
* **Shams Baig** — Assistant Group Leader
* **Shaurya Shrivastava**
* **Abhishek Shelar**

**Project Guide:** Prof. Rajesh Dhake

## 📚 Documentation

Additional project documentation is available in the `Documentation` folder, including the project poster and research paper.

## 📌 Academic Project

This project was developed as part of the **Applied Science & Engineering Project 2 (ASEP2)** during the academic year 2025–26 at Vishwakarma Institute of Technology, Pune.
