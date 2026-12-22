
# EcoTrack — Smart Waste Management & Bin Level Detection System

An IoT-based Smart Waste Management System featuring an ESP32, ultrasonic sensor, automatic dustbin lid, MQTT communication, and a responsive web dashboard for real-time bin monitoring.

## 1. Project Overview

EcoTrack is designed to monitor dustbin fill levels and improve waste collection efficiency. The ESP32 collects sensor readings, calculates the bin fill percentage, and publishes information through MQTT. The web dashboard receives these readings and displays bin status and alerts.

## 2. Project Objectives

- Monitor dustbin fill levels using an ultrasonic sensor.
- Automatically open and close the dustbin lid using a PIR sensor and servo motor.
- Display sensor readings through a web dashboard.
- Send real-time sensor information using MQTT.
- Generate alerts when the bin reaches a high fill level.
- Support efficient waste collection.

## 3. System Architecture

1. The HC-SR04 ultrasonic sensor measures the distance between the sensor and waste.
2. The ESP32 calculates the bin fill percentage.
3. The PIR sensor detects nearby motion.
4. The servo motor opens the lid when motion is detected.
5. The ESP32 publishes sensor readings to the MQTT broker.
6. The browser dashboard receives and displays the information.
7. LEDs and a buzzer indicate when the bin is almost full.

## 4. Hardware Components

| Component | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| HC-SR04 | Ultrasonic distance measurement |
| PIR Sensor | Motion detection |
| SG90 Servo Motor | Automatic dustbin lid |
| Buzzer | Full-bin warning |
| Green LED | Normal bin status |
| Red LED | High fill-level warning |

## 5. Software and Technologies

- HTML5
- CSS3
- JavaScript
- MQTT
- HiveMQ Public MQTT Broker
- Wokwi ESP32 Simulator
- Visual Studio Code
- Live Server

## 6. Circuit Connections

| Component | ESP32 GPIO |
|---|---|
| Ultrasonic TRIG | GPIO 5 |
| Ultrasonic ECHO | GPIO 18 |
| PIR OUT | GPIO 27 |
| Servo Signal | GPIO 26 |
| Buzzer | GPIO 14 |
| Green LED | GPIO 25 |
| Red LED | GPIO 33 |

## 7. Ultrasonic Sensor Fill-Level Calculation

The project uses the following calibration:

- Empty distance: 30 cm
- Full distance: 5 cm

**Formula:**

Fill Level = ((30 - Distance) / (30 - 5)) × 100

The calculated value is limited to the range of 0–100%.

### Example Readings

| Distance | Fill Level |
|---|---:|
| 30 cm | 0% |
| 25 cm | 20% |
| 20 cm | 40% |
| 15 cm | 60% |
| 10 cm | 80% |
| 5 cm | 100% |

## 8. MQTT Communication

The ESP32 publishes sensor information using MQTT.

- **Broker:** broker.hivemq.com
- **ESP32 MQTT Port:** 1883
- **Dashboard WebSocket URL:** wss://broker.hivemq.com:8884/mqtt
- **Publishing Topic:** smartbin/node1/data
- **Dashboard Subscription:** smartbin/+/data

### Expected ESP32 JSON Payload

```json
{
  "level": 72.5,
  "distance": 11.9,
  "motion": 1
}
```

The dashboard receives and displays the level, distance and motion values.

## 9. Dashboard Features

- Responsive web interface.
- Real-time MQTT connectivity.
- Bin fill-level monitoring.
- Visual bin status indicators.
- Activity and alert monitoring.
- Demonstration data for dashboard testing.
- Analytics and monitoring charts.

## 10. Project Screenshots

### Dashboard Interface

![EcoTrack Dashboard](images/dashboard.png)

### Wokwi Circuit Simulation

![ESP32 Wokwi Circuit](images/wokwi-circuit.png)

### Simulation Output

![ESP32 Serial Monitor Output](images/simulation-output.png)

**Note:** Replace these example image filenames with the exact filenames in your images folder.

## 11. Installation and Execution

### Step 1: Clone the Repository

```bash
git clone https://github.com/vinodkuwar/Smart-Waste-Management-Bin-Level-Detection-System.git
```

### Step 2: Open the Project

Open the downloaded project folder in Visual Studio Code.

### Step 3: Run the Dashboard

Install the Live Server extension.

Right-click index.html and select Open with Live Server.

Alternatively, run:

```bash
python -m http.server 5500
```

Open the following URL in Chrome:

http://localhost:5500

### Step 4: Connect MQTT

Open the dashboard MQTT panel and configure:

- Broker URL: wss://broker.hivemq.com:8884/mqtt
- Topic: smartbin/+/data

Click Connect MQTT.

### Step 5: Run the ESP32 Simulation

Open the Wokwi simulation and start the ESP32 simulation. Ensure that the firmware publishes to the same HiveMQ broker and MQTT topic.

## 12. Project Folder Structure

```text
Smart-Waste-Management-Bin-Level-Detection-System/
│
├── index.html
├── styles.css
├── app.js
├── README.md
├── .gitignore
│
├── simulation/
│   ├── sketch.ino
│   ├── diagram.json
│   └── libraries.txt
│
└── images/
    ├── dashboard.png
    ├── wokwi-circuit.png
    └── simulation-output.png
```

## 13. Important Notes

- The Wokwi simulation runs separately from the web dashboard.
- Both ESP32 and dashboard must use the same MQTT broker and compatible topic.
- The public HiveMQ broker is intended for demonstration and testing, not production use.
- MQTT messages on a public broker may be visible to other users.
- Demo mode and live MQTT data are separate dashboard functions.

## 14. Future Improvements

- Add temperature and humidity sensors.
- Integrate GPS-based smart waste collection.
- Add cloud-based historical data storage.
- Develop mobile notifications.
- Support multiple dustbins across different locations.
- Implement automated waste collection route optimization.

## 15. Author Information

**Author:** Vinod Kuwar

**Project:** Smart Waste Management & Bin Level Detection System

**GitHub Repository:**

https://github.com/vinodkuwar/Smart-Waste-Management-Bin-Level-Detection-System

---

**EcoTrack — Towards Cleaner, Smarter and More Sustainable Cities.**
