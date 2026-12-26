# EcoTrack — Smart Waste Management & Bin Level Detection System

**EcoTrack** is an IoT-based Smart Waste Management & Bin Level Detection System that combines an **ESP32 microcontroller**, **ultrasonic fill-level sensing**, **PIR motion-activated automatic lid control**, **local audio-visual alerts**, and a **real-time MQTT-over-WebSockets web dashboard**.

The system is designed and verified using a **Wokwi ESP32 simulation** paired with a responsive browser-based operations dashboard (`index.html`, `styles.css`, `app.js`).

---

## Table of Contents

1. [Introduction & Problem Statement](#introduction--problem-statement)
2. [Project Objectives & Proposed Solution](#project-objectives--proposed-solution)
3. [System Architecture](#system-architecture)
4. [Hardware Components & Pin Connections](#hardware-components--pin-connections)
5. [Sensor Logic & Mathematical Formulas](#sensor-logic--mathematical-formulas)
   - [Ultrasonic Sensor & Bin-Level Detection Formula](#ultrasonic-sensor--bin-level-detection-formula)
   - [PIR Motion Sensor & Automatic Lid Control](#pir-motion-sensor--automatic-lid-control)
   - [LEDs & Buzzer Alert Logic](#leds--buzzer-alert-logic)
6. [MQTT Communication & Topic Structure](#mqtt-communication--topic-structure)
7. [Web Dashboard Architecture & Features](#web-dashboard-architecture--features)
8. [Step-by-Step Working Procedure](#step-by-step-working-procedure)
9. [Wokwi Simulation Guide](#wokwi-simulation-guide)
10. [Setup & Execution Instructions (Windows)](#setup--execution-instructions-windows)
11. [Screenshots & Visual Walkthrough](#screenshots--visual-walkthrough)
12. [Project & Repository Folder Structure](#project--repository-folder-structure)
13. [Troubleshooting](#troubleshooting)
14. [Limitations & Future Enhancements](#limitations--future-enhancements)
15. [Acknowledgements & Author Information](#acknowledgements--author-information)

---

## Introduction & Problem Statement

Traditional urban and campus waste collection relies on fixed schedules rather than actual bin fill levels. This leads to two recurring operational inefficiencies:

- **Overflowing bins** in high-traffic areas when collection happens too late, causing hygiene hazards, foul odors, and littering.
- **Unnecessary collection trips** to half-empty bins, wasting fuel, labor, and operational budget.
- **Manual lid contact**, which reduces hygiene in public spaces such as campuses, hospitals, cafeterias, and office complexes.

Without real-time visibility into bin capacity, facility teams cannot prioritize pickups or respond promptly when a bin reaches critical capacity.

---

## Project Objectives & Proposed Solution

### Objectives

- Measure waste bin fill levels continuously and non-invasively using an ultrasonic distance sensor.
- Automate dustbin lid opening and closing using passive infrared (PIR) motion detection for touchless operation.
- Provide immediate local status feedback (normal vs. critical capacity) using status LEDs and an audible buzzer.
- Transmit live telemetry over Wi-Fi using the lightweight **MQTT** protocol.
- Present bin status, capacity trends, and collection alerts on a clean, responsive web dashboard.

### Proposed Solution

**EcoTrack** addresses these challenges with a two-part architecture:

1. **Smart Bin Edge Node (ESP32 Firmware — `sketch.ino`)**: Reads distance via an HC-SR04 ultrasonic sensor, computes percentage fill level, actuates a servo-driven lid via a PIR motion sensor, drives Red/Green LEDs and a piezo buzzer for local alerts, and publishes JSON telemetry every 2 seconds to a public HiveMQ MQTT broker.
2. **EcoTrack Operations Dashboard (`index.html`, `app.js`, `styles.css`)**: A browser-based client using `mqtt.js` over secure WebSockets (`wss://`) to subscribe to `smartbin/+/data`, dynamically render bin cards, plot historical average fill levels on an HTML5 Canvas chart, and raise actionable collection alerts when a bin exceeds 80% capacity.

---

## System Architecture

```text
+-------------------------------------------------------------------+
|                   SMART BIN EDGE NODE (ESP32)                     |
|                                                                   |
|  [HC-SR04 Ultrasonic] ---> GPIO 5 (TRIG), GPIO 18 (ECHO)          |
|  [PIR Motion Sensor]  ---> GPIO 27 (OUT)                          |
|  [Servo Motor (Lid)]  <--- GPIO 26 (PWM)                          |
|  [Green LED]          <--- GPIO 25                                |
|  [Red LED]            <--- GPIO 33                                |
|  [Piezo Buzzer]       <--- GPIO 14                                |
+---------------------------------+---------------------------------+
                                  |
                      Wi-Fi (Wokwi-GUEST, Ch 6)
                      MQTT over TCP (Port 1883)
                      Topic: smartbin/node1/data
                                  |
                                  v
+-------------------------------------------------------------------+
|                    HIVEMQ PUBLIC MQTT BROKER                      |
|                        broker.hivemq.com                          |
|         TCP Port: 1883 (ESP32)  |  WSS Port: 8884 (Browser)       |
+---------------------------------+---------------------------------+
                                  |
                 MQTT over WebSockets (wss://...:8884/mqtt)
                      Topic Filter: smartbin/+/data
                                  |
                                  v
+-------------------------------------------------------------------+
|                 ECOTRACK WEB DASHBOARD (Browser)                  |
|                                                                   |
|  - KPI Summary Cards (Total, Avg Fill, Needs Attention, Online)   |
|  - Live Bin Monitoring Grid & Status Filters                      |
|  - Activity Feed & Alert Acknowledgement                          |
|  - Fill-Level Analytics (HTML5 Canvas Time-Series Chart)          |
|  - Demo Mode / Live MQTT Switcher                                 |
+-------------------------------------------------------------------+
```

---

## Hardware Components & Pin Connections

All components and wiring match the Wokwi circuit definition in `diagram.json` and the pin definitions in `sketch.ino`.

### Component List

| Component | Wokwi Part Type (`diagram.json`) | Purpose |
| :--- | :--- | :--- |
| Microcontroller | `board-esp32-devkit-c-v4` | Central Wi-Fi & sensor/actuator controller |
| Ultrasonic Sensor | `wokwi-hc-sr04` | Measures distance from bin lid to waste surface |
| PIR Motion Sensor | `wokwi-pir-motion-sensor` | Detects nearby hand/user motion for lid opening |
| Servo Motor | `wokwi-servo` | Opens (`90°`) and closes (`0°`) the bin lid |
| Piezo Buzzer | `wokwi-buzzer` | Emits `1000 Hz` alert tone when bin is full (`>= 80%`) |
| Red LED | `wokwi-led` (`color: red`) | Indicates bin capacity is full/critical (`>= 80%`) |
| Green LED | `wokwi-led` (`color: green`) | Indicates normal bin capacity (`< 80%`) |

### ESP32 Pin Connection Table

| Peripheral | Component Pin | ESP32 GPIO / Pin | Firmware Constant (`sketch.ino`) | Signal / Role |
| :--- | :--- | :--- | :--- | :--- |
| **HC-SR04 Ultrasonic** | `TRIG` | `GPIO 5` | `TRIG_PIN` | Trigger pulse output (`10 µs`) |
| **HC-SR04 Ultrasonic** | `ECHO` | `GPIO 18` | `ECHO_PIN` | Echo pulse input |
| **HC-SR04 Ultrasonic** | `VCC` / `GND` | `5V` / `GND.2` | — | Power supply |
| **PIR Motion Sensor** | `OUT` | `GPIO 27` | `PIR_PIN` | Digital motion input (`HIGH` / `LOW`) |
| **PIR Motion Sensor** | `VCC` / `GND` | `5V` / `GND.1` | — | Power supply |
| **Servo Motor** | `PWM` | `GPIO 26` | `SERVO_PIN` | 50 Hz PWM control (`500–2400 µs`) |
| **Servo Motor** | `V+` / `GND` | `5V` / `GND.3` | — | Power supply |
| **Piezo Buzzer** | `bz1:1` / `bz1:2` | `GPIO 14` / `GND.1` | `BUZZER_PIN` | `1000 Hz` tone output |
| **Green LED** | `Anode (A)` / `Cathode (C)` | `GPIO 25` / `GND.3` | `GREEN_LED` | Normal status indicator |
| **Red LED** | `Anode (A)` / `Cathode (C)` | `GPIO 33` / `GND.1` | `RED_LED` | Full/critical status indicator |

---

## Sensor Logic & Mathematical Formulas

### Ultrasonic Sensor & Bin-Level Detection Formula

The HC-SR04 ultrasonic sensor measures the round-trip travel time (`duration`, in microseconds) of an ultrasonic pulse triggered by a `10 µs` `HIGH` pulse on `TRIG_PIN` (with a `30000 µs` timeout on `pulseIn`):

$$\text{Distance (cm)} = \frac{\text{duration} \times 0.0343}{2}$$

- `0.0343 cm/µs` is the speed of sound in air ($\approx 343\text{ m/s}$).
- Division by `2` accounts for the pulse traveling to the waste surface and reflecting back.
- Readings outside `2 cm` to `400 cm` (or `duration == 0`) are rejected as invalid (`validDistance = false`).

The firmware defines two calibration constants in `sketch.ino`:

- `EMPTY_DISTANCE = 30.0` cm (distance from sensor to the bottom of an empty bin)
- `FULL_DISTANCE = 5.0` cm (distance from sensor to waste when the bin is 100% full)

The fill percentage is calculated and constrained to `0%–100%`:

$$\text{Fill Level (\%)} = \text{constrain}\left(\frac{\text{EMPTY\_DISTANCE} - \text{distance}}{\text{EMPTY\_DISTANCE} - \text{FULL\_DISTANCE}} \times 100.0,\ 0,\ 100\right)$$

**Example Calculations:**
- At `distance = 30.0 cm` (empty): $((30.0 - 30.0) / 25.0) \times 100 = 0.0\%$
- At `distance = 17.5 cm` (half full): $((30.0 - 17.5) / 25.0) \times 100 = 50.0\%$
- At `distance = 5.0 cm` (full): $((30.0 - 5.0) / 25.0) \times 100 = 100.0\%$

### PIR Motion Sensor & Automatic Lid Control

The `controlLid()` function provides touchless lid operation using the PIR sensor (`GPIO 27`) and servo motor (`GPIO 26`, configured at `50 Hz` with pulse bounds `500–2400 µs`):

- When `digitalRead(PIR_PIN) == HIGH`:
  - Records `lastMotion = millis()`.
  - Sets `lidServo.write(90)` to open the lid (`90°`).
  - Logs `"Motion detected: Lid OPEN"` to the Serial Monitor.
- When no motion is detected and `millis() - lastMotion > 3000` (3-second hold window):
  - Sets `lidServo.write(0)` to close the lid (`0°`).

### LEDs & Buzzer Alert Logic

The `controlIndicators()` function updates local hardware indicators on every loop cycle:

| Condition (`sketch.ino`) | Red LED (`GPIO 33`) | Green LED (`GPIO 25`) | Piezo Buzzer (`GPIO 14`) |
| :--- | :--- | :--- | :--- |
| Invalid ultrasonic reading (`!validDistance`) | `LOW` (OFF) | `LOW` (OFF) | `noTone()` (Silent) |
| `fillLevel >= 80%` | `HIGH` (ON) | `LOW` (OFF) | `tone(BUZZER_PIN, 1000)` (`1000 Hz`) |
| `fillLevel < 80%` | `LOW` (OFF) | `HIGH` (ON) | `noTone()` (Silent) |

---

## MQTT Communication & Topic Structure

### Broker Configuration

| Parameter | ESP32 Firmware (`sketch.ino`) | Web Dashboard (`index.html` / `app.js`) |
| :--- | :--- | :--- |
| **Broker Host** | `broker.hivemq.com` | `wss://broker.hivemq.com:8884/mqtt` |
| **Protocol & Port** | MQTT over TCP (`1883`) | MQTT over Secure WebSockets (`8884`) |
| **Client ID** | `EcoTrack_Node1_<EfuseMacHex>` | `ecotrack_<randomHex>` |
| **Topic** | Publish: `smartbin/node1/data` | Subscribe: `smartbin/+/data` (QoS `0`) |
| **Publish / Keep-Alive** | Publish every `2000 ms`, Keep-Alive `30 s` | Reconnect period `3000 ms`, Timeout `10000 ms` |

### JSON Payload Structure

The ESP32 firmware publishes JSON payloads in the following format:

```json
{
  "level": 99.9,
  "distance": 5.0,
  "motion": 0
}
```

- `level`: Computed bin fill percentage (`0.0`–`100.0`).
- `distance`: Measured ultrasonic distance in centimeters (`cm`).
- `motion`: Digital PIR sensor state (`1` = motion detected, `0` = no motion).

**Dashboard Compatibility (`app.js`):**
- Extracts the bin ID from the second segment of the MQTT topic (`smartbin/<binId>/data`, e.g., `smartbin/node1/data` creates or updates card `node1`).
- Accepts `level`, `fillLevel`, or `fill_level` (clamped to `0–100%`).
- Optionally accepts `temp` / `temperature` and `hum` / `humidity` if published by an extended node.

> **Security Note:** `broker.hivemq.com` is a public testing broker. All topics are publicly accessible—do not publish sensitive or production data over this broker.

---

## Web Dashboard Architecture & Features

The **EcoTrack** web dashboard is built with **HTML5**, **CSS3** (custom properties, CSS Grid, Flexbox, responsive breakpoints at `1050px` and `720px`), and **vanilla JavaScript** using the `mqtt.min.js` CDN library and Google Fonts (`DM Sans` and `Manrope`).

### Core Features

1. **Dual Operating Modes**:
   - **Demo Mode (Default on Load)**: Pre-populates 4 simulated bins (`BIN-001` at `34%`, `BIN-002` at `86%`, `BIN-003` at `52%`, `BIN-004` at `21%`) and updates readings every `4500 ms` so the UI can be explored without hardware.
   - **Live MQTT Mode**: Connects to the configured WebSocket broker, subscribes to `smartbin/+/data`, and updates/creates bin cards in real time as messages arrive.
2. **KPI Overview Cards**:
   - **Total Smart Bins**: Total registered/connected devices.
   - **Average Fill Level**: Mean fill percentage across all monitored bins.
   - **Needs Attention**: Count of bins strictly above `80%` capacity.
   - **Online Devices**: Ratio of online bins to total bins.
3. **Bin Monitoring & Status Thresholds**:
   - **NORMAL** (Green): `< 50%`
   - **FILLING** (Amber): `50% – 80%`
   - **COLLECTION DUE** (Red): `> 80%`
   - Includes a dropdown filter (`All bins`, `Needs collection`, `Healthy`) and manual refresh button.
   - *Note on thresholds:* The ESP32 triggers local hardware alerts (Red LED + Buzzer) at `fillLevel >= 80%`, while the web dashboard marks a bin `COLLECTION DUE` and generates a notification when a reading crosses from `<= 80%` to `> 80%`.
4. **Live Activity Feed & Alert Management**:
   - Automatically logs an alert when a bin transitions above `80%`.
   - Supports per-alert acknowledgement (`ACK`), unread alert badge count, and clearing acknowledged alerts (retaining up to 30 recent alerts, showing the latest 8).
5. **Fill-Level Analytics Chart**:
   - Custom high-DPI HTML5 `<canvas>` area/line chart plotting the rolling average fill level across the last `32` network readings.
6. **MQTT Connection Panel**:
   - Editable **Broker WebSocket URL** and **Topic Subscription** fields with **Connect MQTT / Disconnect MQTT** and **Use demo data** controls, plus toast notifications (`#toast`) for status feedback.

---

## Step-by-Step Working Procedure

1. **System Boot**: The ESP32 initializes `Serial` at `115200` baud, configures GPIO pins, attaches the servo at `0°` (closed), and connects to `Wokwi-GUEST` Wi-Fi on channel `6`.
2. **Broker Handshake**: Once Wi-Fi is connected, the ESP32 connects to `broker.hivemq.com:1883` using a unique MAC-derived client ID (`EcoTrack_Node1_...`).
3. **Lid Automation**: In each `loop()` iteration (`100 ms` delay), `controlLid()` checks `PIR_PIN`. Any motion opens the servo to `90°` and resets the 3-second timer; after 3 seconds of no motion, the servo returns to `0°`.
4. **Fill-Level Sensing**: `updateFillLevel()` triggers the HC-SR04 sensor, converts echo duration to centimeters, validates the `2–400 cm` range, and maps `30.0 cm → 5.0 cm` to `0% → 100%`.
5. **Local Alerting**: `controlIndicators()` lights the Green LED if `fillLevel < 80%`, or lights the Red LED and sounds the `1000 Hz` buzzer if `fillLevel >= 80%`.
6. **Telemetry Publishing**: Every `2000 ms`, `publishSensorData()` sends `{"level":...,"distance":...,"motion":...}` to `smartbin/node1/data` and prints diagnostics to the Serial Monitor.
7. **Dashboard Visualization**: When the browser user clicks **Connect MQTT**, `app.js` receives the JSON payload via `wss://broker.hivemq.com:8884/mqtt`, creates/updates the `node1` card, updates the KPIs and Canvas chart, and triggers a collection alert if `level > 80%`.

---

## Wokwi Simulation Guide

The circuit and firmware are hosted on Wokwi:

- **Wokwi Project Link**: [https://wokwi.com/projects/484116608308125697](https://wokwi.com/projects/484116608308125697)

### Running & Testing in Wokwi

1. Open the Wokwi project link above (or import `sketch.ino`, `diagram.json`, and `libraries.txt` into a new Wokwi ESP32 project).
2. Click the green **Start Simulation** button.
3. Wait for the Serial Monitor to display `WiFi connected successfully!` and `Connecting to MQTT...Connected!`.
4. **Test Fill Level**: Click the **HC-SR04 Ultrasonic Sensor** in the simulation canvas and drag the **Distance** slider:
   - Set to **`> 10 cm`** (e.g., `25 cm` or `346 cm`) → Fill level stays below `80%`, **Green LED** turns ON, buzzer is silent.
   - Set to **`5 cm`** → Fill level reaches `99.9%–100%`, **Red LED** turns ON, and the **Piezo Buzzer** sounds.
5. **Test Automatic Lid**: Click the **PIR Motion Sensor** and click **Simulate motion** → The servo rotates to `90°` (`Motion detected: Lid OPEN`) and returns to `0°` after 3 seconds.

---

## Setup & Execution Instructions (Windows)

The web dashboard requires an HTTP server (or VS Code Live Server) and internet access to load `mqtt.min.js` and Google Fonts from CDNs.

### Option 1: Using VS Code Live Server

1. Open the project folder (`smart-waste-dashboard`) in **Visual Studio Code**.
2. Install the **Live Server** extension (`ritwickdey.LiveServer`).
3. Right-click `index.html` in the Explorer and select **Open with Live Server**.
4. Your default browser will open `http://127.0.0.1:5500/index.html` in **Demo Mode**.

### Option 2: Using Python HTTP Server (PowerShell / Command Prompt)

1. Open **PowerShell** and navigate to the folder containing `index.html`:
   ```powershell
   cd "D:\Ai projects\Smart-Waste-Management\smart-waste-dashboard\smart-waste-dashboard"
   ```
2. Start a local static server on port `5500`:
   ```powershell
   python -m http.server 5500
   ```
3. Open Chrome or Edge and navigate to:
   ```text
   http://localhost:5500
   ```

### Connecting Wokwi to the Live Dashboard

1. Start the Wokwi simulation and confirm `MQTT Published: ...` appears in the Wokwi Serial Monitor.
2. In the **EcoTrack** dashboard, scroll to the **MQTT connection** panel (bottom-right).
3. Verify the default settings:
   - **Broker WebSocket URL**: `wss://broker.hivemq.com:8884/mqtt`
   - **Topic Subscription**: `smartbin/+/data`
4. Click **Connect MQTT**.
5. The top-right status pill changes from `DEMO MODE` to `MQTT CONNECTED`, and a new **`node1`** bin card appears with live readings from Wokwi.

---

## Screenshots & Visual Walkthrough

### 1. Wokwi Simulation — Normal State vs. Critical Full State

| Normal Capacity (`0.00%` Fill, Green LED ON) | Critical Capacity (`99.90%` Fill, Red LED ON & MQTT Published) |
| :---: | :---: |
| ![Wokwi simulation at 346 cm distance showing 0.00% fill level and Green LED active](images/a1.png) | ![Wokwi simulation at 5 cm distance showing 99.90% fill level, Red LED active, and MQTT payload published](images/a9.png) |

### 2. EcoTrack Dashboard — Live MQTT Connection & Initial Overview

![EcoTrack dashboard overview in MQTT connected state showing KPI cards and bin grid](images/a2.png)

| Bin Monitoring Cards & Activity Feed | Fill-Level Analytics Chart & MQTT Panel |
| :---: | :---: |
| ![Bin monitoring cards and live activity feed](images/a3.png) | ![Fill-level analytics canvas chart and MQTT connection panel](images/a4.png) |

### 3. EcoTrack Dashboard — Live `node1` Critical Alert (`100%` Collection Due)

![EcoTrack dashboard overview updated with live node1 critical alert and KPIs](images/a11.png)

| `node1` Card at `100%` (`COLLECTION DUE`) | Live Trend Line & Active MQTT Link |
| :---: | :---: |
| ![Bin monitoring grid showing node1 at 100% collection due and alerts](images/a12.png) | ![Fill-level analytics chart rising with live node1 readings](images/a13.png) |

---

## Project & Repository Folder Structure

```text
Smart-Waste-Management/
└── smart-waste-dashboard/
    └── smart-waste-dashboard/
        ├── .gitignore           # Excludes .vscode/, node_modules/, .env, logs, OS files
        ├── README.md            # Project documentation
        ├── index.html           # EcoTrack dashboard HTML5 layout
        ├── styles.css           # Responsive styling, theme variables, and breakpoints
        ├── app.js               # Demo engine, MQTT WebSocket client, alerts, and canvas chart
        ├── sketch.ino           # ESP32 firmware (Wi-Fi, MQTT, HC-SR04, PIR, Servo, LEDs, Buzzer)
        ├── diagram.json         # Wokwi circuit schematic and wiring connections
        ├── libraries.txt        # Wokwi required Arduino libraries (ESP32Servo, PubSubClient)
        ├── wokwi-project.txt    # Reference link to the hosted Wokwi simulation
        └── images/              # Project screenshots
            ├── a1.png           # Wokwi normal state (0.00% fill, Green LED)
            ├── a2.png           # Dashboard overview (MQTT connected)
            ├── a3.png           # Bin monitoring & activity feed
            ├── a4.png           # Analytics chart & MQTT connection panel
            ├── a9.png           # Wokwi critical state (99.90% fill, Red LED)
            ├── a11.png          # Dashboard overview with live node1 alert
            ├── a12.png          # Bin monitoring showing node1 at 100%
            └── a13.png          # Live analytics chart with node1 readings
```

---

## Troubleshooting

- **Dashboard is blank or MQTT fails to connect**: Ensure the machine has active internet access. Both `mqtt.min.js` (`unpkg.com`) and Google Fonts load from external CDNs.
- **No `node1` card appears after clicking Connect MQTT**:
  - Verify the Wokwi simulation is actively running and printing `MQTT Published: ...` in the Serial Monitor.
  - Confirm the dashboard **Broker WebSocket URL** is `wss://broker.hivemq.com:8884/mqtt` and **Topic Subscription** is `smartbin/+/data`.
  - Open the browser Developer Console (`F12` → **Console**) to inspect any WebSocket or JSON parsing warnings.
- **Wokwi shows `Connecting to MQTT...Connection failed. State: -2`**: Temporary network latency or broker rate-limiting on the public HiveMQ broker. The ESP32 automatically retries every `5000 ms`.
- **Live Server unavailable**: Use `python -m http.server 5500` from the `smart-waste-dashboard/smart-waste-dashboard` directory.

---

## Limitations & Future Enhancements

### Current Limitations

- **Public MQTT Broker**: Uses `broker.hivemq.com` without TLS on the ESP32 side (`1883`) or authentication; suitable for simulation and prototyping, not production deployments.
- **In-Memory Dashboard State**: Bin history (`32` points) and alerts (`30` items) are stored in browser memory and reset on page reload.
- **Single Simulated Node**: The current `sketch.ino` publishes as a single node (`smartbin/node1/data`) without temperature/humidity sensors (DHT11/DHT22) wired in `diagram.json`.

### Future Enhancements

- Add a **DHT22 / MQ-135** sensor to the ESP32 node to monitor bin temperature, humidity, and odor/gas levels.
- Implement **TLS/SSL (`8883`)** and username/password authentication on a dedicated private MQTT broker.
- Add **backend persistence** (e.g., PostgreSQL, Firebase, or InfluxDB) for long-term waste analytics and collection route optimization.
- Deploy physical **ESP32 + waterproof ultrasonic sensor (JSN-SR04T)** units with solar/battery power management and deep-sleep cycles.

---

## Acknowledgements & Author Information

- **Simulation Platform**: [Wokwi](https://wokwi.com/) ESP32 Simulator
- **MQTT Broker & Client**: [HiveMQ Public Broker](https://www.hivemq.com/public-mqtt-broker/), `PubSubClient` (ESP32), and `MQTT.js` (Browser)
- **Hardware Libraries**: `ESP32Servo`, `WiFi` (ESP32 Arduino Core)
- **Author**: Project Owner / Developer — *Smart Waste Management & Bin Level Detection System (EcoTrack)*
