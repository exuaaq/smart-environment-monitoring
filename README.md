# Smart Environment Monitoring & Access Control System (IoT)

An IoT-based monitoring and control system built using **ESP32**, **MQTT**, **Node-RED**, and **Wokwi** simulation. The project enables real-time environmental monitoring, cloud communication, remote actuator control, and data logging through a web dashboard.

## Overview

This project demonstrates the implementation of a complete IoT solution capable of collecting environmental data, transmitting it through MQTT, visualizing it on a web dashboard, and remotely controlling connected devices.

The system continuously monitors temperature and humidity using a DHT22 sensor while allowing users to remotely control a servo motor and LED indicator through a Node-RED dashboard. Sensor readings are timestamped and stored for future analysis. :contentReference[oaicite:0]{index=0}

---

## Features

### Real-Time Environmental Monitoring

- Temperature monitoring
- Humidity monitoring
- Automatic sensor readings every 3 seconds
- Continuous data acquisition

### IoT Connectivity

- Wi-Fi-enabled ESP32 communication
- MQTT publish/subscribe architecture
- Cloud-connected monitoring
- Real-time data exchange

### Remote Device Control

- LED status control
- Servo motor actuation
- Dashboard-based control interface
- Bidirectional communication between dashboard and ESP32

### Web Dashboard

Built using Node-RED and includes:

- Live temperature visualization
- Live humidity visualization
- Historical charts
- Device control widgets
- Interactive controls

### Data Logging

- Automatic timestamp generation
- CSV data export
- Historical measurement storage
- Data collection for future analysis

---

## System Architecture

```text
                ┌─────────────┐
                │  Node-RED   │
                │ Dashboard   │
                └──────┬──────┘
                       │
                    MQTT
                       │
                HiveMQ Broker
                       │
                       ▼
                ┌─────────────┐
                │    ESP32    │
                └─────┬───────┘
                      │
      ┌───────────────┼───────────────┐
      │               │               │
      ▼               ▼               ▼
   DHT22            LED           Servo
 Temperature      Status         Access
 & Humidity     Indicator       Control
```

---

## Hardware Components

| Component | Purpose |
|------------|----------|
| ESP32 | Main microcontroller |
| DHT22 | Temperature and humidity sensor |
| Servo Motor | Access control simulation |
| LED | Status indication |
| 1kΩ Resistor | LED protection |

The ESP32 acts as the central controller, handling sensor acquisition, MQTT communication, and actuator management. :contentReference[oaicite:1]{index=1}

---

## Software Stack

| Technology | Purpose |
|------------|----------|
| C++ (Arduino Framework) | Embedded firmware |
| MQTT | IoT messaging protocol |
| Node-RED | Dashboard and data processing |
| HiveMQ | MQTT broker |
| Wokwi | Hardware simulation |
| ESP32Servo | Servo control library |
| PubSubClient | MQTT communication |

---

## MQTT Communication

The system uses the MQTT protocol for lightweight and efficient communication between the ESP32 and the dashboard.

### Publish

ESP32 publishes:

- Temperature readings
- Humidity readings
- Device status information

### Subscribe

ESP32 receives:

- LED control commands
- Servo control commands
- Dashboard interactions

MQTT communication is handled through the public HiveMQ broker. :contentReference[oaicite:2]{index=2}

---

## GPIO Configuration

| Component | GPIO | Mode |
|------------|-------|-------|
| DHT22 Sensor | GPIO 13 | Input |
| LED | GPIO 16 | Output |
| Servo Motor | GPIO 18 | PWM Output |

:contentReference[oaicite:3]{index=3}

---

## Dashboard Features

The Node-RED dashboard provides:

### Monitoring

- Live temperature display
- Live humidity display
- Historical charts
- Real-time updates

### Control

- LED ON/OFF switch
- Servo position slider
- Device status indicators

### Data Visualization

- Interactive graphs
- Sensor history tracking
- Timestamped measurements

---

## Project Workflow

```text
DHT22 Sensor
      │
      ▼
    ESP32
      │
      ▼
 MQTT Publish
      │
      ▼
 HiveMQ Broker
      │
      ▼
 Node-RED Dashboard
      │
      ▼
 User Commands
      │
      ▼
 MQTT Subscribe
      │
      ▼
 ESP32 Actuators
 (LED & Servo)
```

---

## Simulation Environment

The project was developed and tested using:

- Wokwi IoT Simulator
- Node-RED Dashboard
- HiveMQ MQTT Broker

This setup enables full system testing without requiring physical hardware. :contentReference[oaicite:4]{index=4}

---

## Learning Outcomes

This project demonstrates practical experience with:

- Internet of Things (IoT)
- ESP32 Development
- MQTT Communication
- Publish/Subscribe Architecture
- Node-RED Dashboard Development
- Sensor Integration
- Real-Time Monitoring Systems
- Remote Device Control
- Data Logging and Visualization
- Embedded Systems Programming

---

## Future Improvements

Potential enhancements include:

- User authentication
- Cloud database integration
- Mobile application support
- Multiple sensor support
- Email and SMS alerts
- Home automation integration
- OTA firmware updates
- Secure MQTT (TLS/SSL)

---

## License

This project was developed for educational purposes as part of the **Programming Embedded Systems** course at the Polytechnic Faculty, University of Zenica.
