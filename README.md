# EcoTrack — Smart Waste Management & Bin Level Detection System

<p align="center">
  <strong>An ESP32-based smart waste-bin prototype with ultrasonic fill-level sensing, automatic lid control, local alerts, and a browser dashboard with MQTT support.</strong>
</p>

<p align="center">
  <a href="https://wokwi.com/projects/484116608308125697">Wokwi Simulation</a> ·
  <a href="https://github.com/vinodkuwar/Smart-Waste-Management-Bin-Level-Detection-System/issues">Report an issue</a>
</p>

## Overview

EcoTrack demonstrates how connected sensors can help monitor waste-bin capacity and support timely collection. An ESP32 reads an ultrasonic distance sensor to estimate the bin's fill percentage. A PIR sensor triggers an automatic lid, while LEDs and a buzzer provide local status feedback. A responsive web dashboard displays bin readings, activity alerts, a capacity chart, and an optional MQTT connection.

The dashboard starts in **demo mode**, so you can explore the interface without hardware. For live readings, connect an ESP32/Wokwi publisher to the MQTT broker and topic configured in the dashboard.

## Project screenshots

Explore the project interface and implementation through the screenshots stored in this repository's `images/` folder.

<p align="center">
  <img src="images/a1.png" alt="Smart Waste Management project screenshot 1" width="85%">
</p>

<p align="center">
  <em>Project preview</em>
</p>

<table>
  <tr>
    <td align="center" width="50%">
      <img src="images/a2.png" alt="Project screenshot 2" width="100%">
      <br><sub>Project view 2</sub>
    </td>
    <td align="center" width="50%">
      <img src="images/a3.png" alt="Project screenshot 3" width="100%">
      <br><sub>Project view 3</sub>
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="images/a4.png" alt="Project screenshot 4" width="100%">
      <br><sub>Project view 4</sub>
    </td>
    <td align="center">
      <img src="images/a9.png" alt="Project screenshot 5" width="100%">
      <br><sub>Project view 5</sub>
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="images/a11.png" alt="Project screenshot 6" width="100%">
      <br><sub>Project view 6</sub>
    </td>
    <td align="center">
      <img src="images/a12.png" alt="Project screenshot 7" width="100%">
      <br><sub>Project view 7</sub>
    </td>
  </tr>
</table>

<p align="center">
  <img src="images/a13.png" alt="Smart Waste Management project screenshot 8" width="75%">
  <br><sub>Additional project view</sub>
</p>

## Features

- Ultrasonic measurement and estimated bin fill level (0–100%).
- PIR-based automatic lid operation using a servo motor.
- LED and buzzer indication when the bin reaches the configured high-fill threshold.
- Browser dashboard with bin cards, summary metrics, activity feed, and chart.
- MQTT over WebSockets for receiving live sensor messages.
- Demo mode for exploring the dashboard without a connected device.
- Wokwi circuit diagram and ESP32 firmware included.

## System architecture

```text
HC-SR04 ultrasonic sensor ─┐
                           ├─> ESP32 ── MQTT/TCP ──> MQTT broker
PIR motion sensor ─────────┘                         │
                                                    MQTT/WebSocket
                                                         │
                                                         v
                                                EcoTrack web dashboard

ESP32 ──> Servo lid
     ├──> Red/green LEDs
     └──> Buzzer
```

## Hardware

| Component | Purpose |
|---|---|
| ESP32 development board | Reads sensors and controls outputs |
| HC-SR04 ultrasonic sensor | Measures distance to estimate fill level |
| PIR motion sensor | Detects a person near the bin |
| Servo motor | Opens and closes the bin lid |
| Red and green LEDs | Visual status indication |
| Buzzer | Audible high-fill warning |
| Jumper wires and suitable power source | Circuit connections |

The pin assignments and wiring are defined in `sketch.ino` and `diagram.json`.

## Software and libraries

- ESP32 Arduino core
- Arduino libraries: `PubSubClient`, `ESP32Servo`
- HTML, CSS, and JavaScript dashboard
- MQTT.js (loaded by the browser from a CDN)
- Wokwi (optional circuit simulation)

See [libraries.txt](libraries.txt) for the Wokwi library list.

## Run the dashboard

No Node.js build step is required; this is a static HTML/CSS/JavaScript dashboard.

1. Clone or download this repository.
2. Open the project folder in VS Code.
3. Start a local static server from the project root:

   ```bash
   python -m http.server 5500
   ```

4. Open [http://localhost:5500](http://localhost:5500) in your browser.
5. The dashboard opens in demo mode. Use **Use demo data** to return to the simulated readings at any time.

You can also use the VS Code Live Server extension to serve `index.html`.

## Run the ESP32 / Wokwi simulation

1. Open the [Wokwi project](https://wokwi.com/projects/484116608308125697), or import the repository's `diagram.json`, `sketch.ino`, and `libraries.txt` into a compatible Wokwi project.
2. Confirm the ESP32 Wi-Fi and MQTT settings in `sketch.ino`.
3. Start the simulation and check the serial monitor for Wi-Fi/MQTT connection messages.
4. Open the dashboard in a browser and select **Connect MQTT**.
5. Make sure the firmware and dashboard use the same broker and topic.

### MQTT configuration

| Setting | Current firmware/dashboard value |
|---|---|
| Broker host | `broker.hivemq.com` |
| ESP32 MQTT port | `1883` (MQTT over TCP) |
| Dashboard WebSocket URL | `wss://broker.hivemq.com:8884/mqtt` |
| Publish topic | `smartbin/node1/data` |
| Dashboard subscription | `smartbin/+/data` |

The current firmware publishes a JSON message in this shape:

```json
{
  "level": 42.5,
  "distance": 19.8,
  "motion": 0
}
```

The dashboard reads `level` (also accepts `fillLevel` or `fill_level`). It can also display `temp`/`temperature` and `hum`/`humidity` if a publisher supplies those optional fields; the current `sketch.ino` does not publish temperature or humidity.

**Public broker warning:** the HiveMQ public broker is intended for testing and demonstrations. MQTT topics on a public broker are not private or access-controlled for this project. Do not send personal, confidential, or production data through it.

For more setup and troubleshooting details, see [docs/HARDWARE_AND_MQTT.md](docs/HARDWARE_AND_MQTT.md).

## Fill-level thresholds

The dashboard classifies readings as:

| Fill level | Dashboard status |
|---|---|
| Below 50% | Normal |
| 50–80% | Filling |
| Above 80% | Collection due |

The firmware activates its red LED and buzzer at 80% or higher. These are demonstration thresholds; calibrate the empty/full distances and collection threshold for the actual bin before real-world use.

## Repository layout

```text
Smart-Waste-Management-Bin-Level-Detection-System/
├── docs/
│   ├── HARDWARE_AND_MQTT.md
│   └── PROJECT_STRUCTURE.md
├── images/                 # Project screenshots / images
├── .gitignore
├── README.md
├── app.js                  # Dashboard logic, chart, alerts, MQTT client
├── diagram.json            # Wokwi circuit diagram
├── index.html              # Dashboard page
├── libraries.txt           # Wokwi Arduino library dependencies
├── sketch.ino              # ESP32 firmware
├── styles.css              # Dashboard styling
└── wokwi-project.txt       # Wokwi project reference
```

## Troubleshooting

- **Dashboard does not open:** run the local server from the repository root and visit `http://localhost:5500`.
- **MQTT does not connect:** verify internet access, the WebSocket broker URL, and that the public broker is reachable.
- **No live bin card appears:** check that the ESP32 publishes to `smartbin/node1/data` and that the JSON contains a numeric `level`.
- **ESP32 cannot connect:** verify the Wi-Fi credentials and MQTT host/port in `sketch.ino`; Wokwi uses the `Wokwi-GUEST` network in the supplied sketch.
- **Fill percentage is inaccurate:** measure the real empty and full distances and adjust `EMPTY_DISTANCE` and `FULL_DISTANCE` in the firmware.
- **Dashboard temperature/humidity show no values:** the current firmware does not send those fields; use a publisher that includes `temp` and `hum` if those readings are required.

## Current scope and limitations

This repository is a prototype/demo. The supplied firmware estimates fill level and controls the lid and local indicators. The dashboard can display demo readings or receive MQTT messages. It does not currently implement cloud storage, user authentication, route optimization, or a production fleet-management backend. The public MQTT broker is not suitable for production deployment.

## Contributing

Issues and pull requests are welcome. For a proposed change, describe the hardware/simulation setup and include reproduction steps or screenshots where useful.

## License

No license is currently specified. Unless a license is added, normal copyright restrictions apply to reuse and redistribution.
