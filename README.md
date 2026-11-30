# Sensor-based-Gesture-Controlled-Assistive-Mobility-and-Communication-System

**An IoT-Based Assistive Technology Solution for Gesture Recognition, Wheelchair Mobility and Communication Assistance**

## Demo Video

---

## 📌 About the Project

The **Sensor-Based Gesture Controlled Assistive Mobility and Communication System** is an assistive technology solution designed to improve independence, mobility and communication for individuals with physical disabilities and speech impairments.

The system uses a wearable smart glove equipped with five self-built resistive flex sensors and an MPU6050 accelerometer and gyroscope to capture finger movements and hand orientation.

An ESP32 microcontroller processes the sensor data and performs threshold-based gesture classification to recognize **29 static gestures and 5 dynamic gestures**. The recognized gestures are mapped to predefined wheelchair movement commands or communication messages.

The system integrates two primary functionalities:

- **Assistive Mobility:** Controls a prototype wheelchair using predefined hand gestures.
- **Assistive Communication:** Converts recognized gestures into speech through an Android application using Text-to-Speech (TTS), with additional support for sending messages to a saved mobile number.

The project aims to provide an affordable, wearable and intuitive alternative to conventional joystick-based wheelchair control and communication methods.

---

## 🎯 Objectives

1. To develop a wearable glove using five self-built resistive flex sensors, an MPU6050 and an ESP32 for gesture detection.
2. To recognize 29 static and 5 dynamic hand gestures using finger-bending and hand-motion data.
3. To implement gesture-based wheelchair control and communication assistance through speech output and mobile message transmission.
4. To integrate mobility and communication modules into a unified assistive system.
5. To investigate the functionality, gesture recognition consistency and response time of the prototype.

---

## ⚙️ System Architecture

The proposed system consists of five major modules:

### 1. Wearable Glove Module
- Five self-built resistive flex sensors detect finger bending.
- MPU6050 accelerometer and gyroscope capture hand orientation and movement.
- Sensor readings are connected to the ESP32 through voltage-divider circuits.

### 2. ESP32 Processing Module
- Acquires sensor readings from the wearable glove.
- Performs threshold-based gesture classification.
- Recognizes 29 static and 5 dynamic gestures.
- Maps recognized gestures to predefined mobility and communication commands.

### 3. Mobility Module
- Uses an L298N motor driver and DC motors.
- Controls the prototype wheelchair.
- Supports predefined movement commands such as forward, backward, left, right and stop.

### 4. Android Communication Module
- Developed using Kotlin.
- Receives recognized communication gestures.
- Converts recognized gestures into speech using Android Text-to-Speech.
- Supports sending predefined messages to a saved mobile number.

### 5. Power Module
- Uses a rechargeable battery supply.
- Provides power to the system components.

---

## 🛠️ Technologies and Components Used

### Hardware Components

| Component | Purpose |
|---|---|
| ESP32 Microcontroller | Sensor acquisition and gesture classification |
| MPU6050 | Accelerometer and gyroscope-based motion detection |
| 5 Self-Built Flex Sensors using LED and LDR | Detecting finger bending |
| L298N Motor Driver | Controlling wheelchair motors |
| DC Motors | Prototype wheelchair movement |
| Voltage Divider Circuits | Sensor interfacing |
| Rechargeable Battery | Power supply |
| Android Smartphone | Communication and speech output |

### Software and Tools

| Technology | Application |
|---|---|
| Embedded C/C++ | Microcontroller programming |
| Arduino IDE | ESP32 development |
| Kotlin | Android application development |
| Android Text-to-Speech (TTS) | Converting recognized messages into speech |
| Threshold-Based Classification | Predefined gesture recognition |
| USB Serial Communication | Sensor data transmission and debugging |

---

## 🔄 Working Principle

The system operates through the following sequence:

1. The user wears the sensor-integrated glove.
2. Flex sensors detect finger bending, while the MPU6050 captures hand orientation and movement.
3. Sensor readings are transmitted to the ESP32.
4. The ESP32 processes the readings and identifies predefined gestures using threshold-based classification.
5. The recognized gesture is mapped to its corresponding command.
6. Depending on the gesture category:
   - Mobility commands are sent to the wheelchair motor-control module.
   - Communication messages are sent to the Android application for speech output or mobile message transmission.

This integration enables users to interact with both mobility and communication functionalities through hand gestures.

---

## 📷 Project Gallery

### 1. Wearable Gesture Recognition Glove

The wearable glove integrates self-built resistive flex sensors and an MPU6050 sensor to capture finger movements and hand orientation.

![Wearable Gesture Recognition Glove]
<img width="821" height="1280" alt="wearable-glove" src="https://github.com/user-attachments/assets/cbd6a099-5558-42bf-bebf-07b2c059b969" />

### 2. Assistive Wheelchair Prototype

The wheelchair prototype incorporates DC motors and a motor driver to enable gesture-based mobility control.

![Assistive Wheelchair Prototype]<img width="1280" height="1280" alt="wheelchair-prototype" src="https://github.com/user-attachments/assets/f371b4e1-1943-44a2-8a33-846c81180f29" />

### 3. Integrated Assistive System

The wearable glove and wheelchair form the two major components of the proposed assistive mobility and communication system.

![Integrated Glove and Wheelchair]<img width="1200" height="1600" alt="glove-and-wheelchair" src="https://github.com/user-attachments/assets/874384a6-108b-44c2-9126-14a579f1f643" />

### 4. Android Communication Application - GestureSMS

The Android-based communication interface developed as a part of assistive communication module

![Andriod App]<img width="782" height="1600" alt="WhatsApp Image 2026-10-29 at 11 41 12 AM" src="https://github.com/user-attachments/assets/02816c4c-e48c-4f71-89db-453d3fda214d" />

### 5. Circuit Diagram

The circuit diagram illustrates the hardware connections and sensor interfacing used in the system.

![Project Circuit Diagram]<img width="1600" height="950" alt="circuit diagram" src="https://github.com/user-attachments/assets/6985124c-8fe9-40cd-897f-17b5663cd753" />

---

## 🚀 Expected Outcomes

- A wearable gesture recognition glove integrating five flex sensors and an MPU6050.
- ESP32-based sensor acquisition and gesture recognition.
- Recognition of 29 static and 5 dynamic gestures.
- Gesture-controlled prototype wheelchair movement.
- Android-based communication with speech output.
- Mobile message transmission using recognized gestures.
- An integrated assistive mobility and communication prototype.

---

## 🌍 Social Impact

The project aims to contribute towards accessible healthcare and assistive technology by providing an affordable solution for individuals with mobility and communication difficulties.

It aligns with the following United Nations Sustainable Development Goals:

- **SDG 3:** Good Health and Well-being
- **SDG 9:** Industry, Innovation and Infrastructure
- **SDG 10:** Reduced Inequalities

---

## 📌 Future Scope

- Improving gesture recognition accuracy under different operating conditions.
- Expanding the gesture vocabulary.
- Enhancing wheelchair safety and obstacle detection.
- Improving wearable glove ergonomics and portability.
- Optimizing power consumption and system response time.
- Extending communication capabilities with additional customizable messages.
