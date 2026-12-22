# Hardware and MQTT Setup

## Hardware pin mapping

The pin mapping below is taken from the supplied `sketch.ino` and `diagram.json`.

| Component signal | ESP32 GPIO |
|---|---:|
| HC-SR04 TRIG | 5 |
| HC-SR04 ECHO | 18 |
| PIR OUT | 27 |
| Servo signal | 26 |
| Buzzer | 14 |
| Green LED | 25 |
| Red LED | 33 |

Use a suitable common ground and verify the voltage requirements of each module. Check the ESP32 board and sensor documentation before connecting hardware; do not assume every sensor signal is safe for a 3.3 V GPIO.

## Fill-level calculation

The firmware uses:

- `EMPTY_DISTANCE = 30.0` cm
- `FULL_DISTANCE = 5.0` cm

It maps the measured distance to a percentage and clamps the result to 0–100%. These values are example calibration points. Measure the actual bin and adjust them before relying on the readings.

## MQTT topics and payload

The firmware publishes to `smartbin/node1/data` using MQTT over TCP at `broker.hivemq.com:1883`.

Example current firmware payload:

```json
{"level":42.5,"distance":19.8,"motion":0}
```

The browser dashboard connects over MQTT/WebSockets at `wss://broker.hivemq.com:8884/mqtt` and subscribes to `smartbin/+/data`.

The dashboard expects a numeric `level`, `fillLevel`, or `fill_level` property. Optional `temp` and `hum` values can be displayed if a publisher sends them, but they are not sent by the current firmware.

## Demo and live modes

- Demo mode is the default and generates simulated readings in the browser.
- Live mode requires an accessible MQTT broker, a matching topic, and a publisher sending valid JSON.
- The browser MQTT connection uses WebSockets; the ESP32 firmware uses standard MQTT TCP. These are different transports to the same broker.

## Public broker safety

The configured HiveMQ public broker is for experimentation only. Messages/topics may be visible to others and availability is not guaranteed. Do not use it for sensitive information or production operation. A real deployment should use a broker with authentication, access control, TLS, monitoring, and a deliberate topic/QoS policy.
