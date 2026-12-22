# EcoTrack — Smart Waste Management Dashboard

A responsive browser dashboard for the Smart Waste Management & Bin Level Detection project. It supports demonstration data and live MQTT-over-WebSockets sensor messages.

## Run in VS Code

1. Extract/open this folder in VS Code.
2. Install the **Live Server** extension (or use any static web server).
3. Right-click `index.html` → **Open with Live Server**.
4. The dashboard opens in Chrome. Demo mode is enabled by default.

You can also run a local server from the VS Code terminal:

```bash
python -m http.server 5500
```

Then open `http://localhost:5500` in Chrome.

## Connect Wokwi / ESP32 simulation

The dashboard's default broker is HiveMQ public broker over WebSockets:

- WebSocket URL: `wss://broker.hivemq.com:8884/mqtt`
- Topic subscription: `smartbin/+/data`
- Expected topic example: `smartbin/node1/data`
- Expected JSON payload: `{"level":72.5,"temp":29.1,"hum":61.0}`

In the dashboard's MQTT panel, press **Connect MQTT**. Configure the Wokwi ESP32 firmware to publish to the same broker and topic. For example, publishing to `smartbin/node1/data` creates a card named `node1`.

The dashboard accepts `level` (or `fillLevel` / `fill_level`), `temp` (or `temperature`) and `hum` (or `humidity`). Values are expected as numbers; fill level is clamped to 0–100%.

### Important integration notes

- This dashboard is a browser MQTT client. The Wokwi sketch must publish to the broker using a compatible MQTT client and the broker must allow the connection.
- The public HiveMQ broker is for testing/demo use, not production. Topics are public; do not publish private data or use this broker for a real deployment.
- Wokwi's ESP32 network access and library support depend on the selected simulator/sketch setup. If your Wokwi sketch currently uses a different broker, change the dashboard's broker URL and topic to match it.
- The project reference firmware publishes `smartbin/node1/data` and uses JSON keys `level`, `temp`, and `hum`, which match this dashboard.
- The simulator is separate; this dashboard does not start or control Wokwi.

## Thresholds

- Green: below 50%
- Amber: 50–80%
- Red / collection due: above 80%

An alert is generated when a bin reading crosses from 80% or below to above 80%. Alerts can be acknowledged in the activity feed.

## Files

- `index.html` — page structure
- `styles.css` — responsive dashboard styling
- `app.js` — demo readings, MQTT connection, bin cards, alerts and chart

## Troubleshooting

- If the page is blank or MQTT does not connect, check internet access: MQTT.js and Google Fonts load from CDNs.
- If Live Server is not available, use `python -m http.server 5500` from this folder.
- Check the browser developer console for MQTT/network errors.
- Confirm the Wokwi publisher and dashboard use exactly the same broker, port/protocol, topic and JSON shape.
