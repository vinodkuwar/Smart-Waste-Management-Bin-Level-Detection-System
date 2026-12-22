# Project Structure

This document explains the repository layout and the reason the hardware/simulation and browser files currently remain at the project root.

```text
.
├── docs/
│   ├── HARDWARE_AND_MQTT.md
│   └── PROJECT_STRUCTURE.md
├── images/                 # Existing project images/screenshots
├── .gitignore
├── README.md
├── app.js                  # Dashboard behavior, demo data, MQTT and chart
├── diagram.json            # Wokwi circuit wiring
├── index.html              # Dashboard entry point
├── libraries.txt           # Wokwi library dependencies
├── sketch.ino              # ESP32 Arduino firmware
├── styles.css              # Dashboard styles
└── wokwi-project.txt       # Wokwi project URL/reference
```

## Organization notes

- `docs/` contains supporting setup and maintenance documentation.
- `images/` retains the images already present in the repository.
- The dashboard files stay together at the root because `index.html` references `styles.css` and `app.js` using relative paths.
- `sketch.ino`, `diagram.json`, and `libraries.txt` stay at the root to keep the supplied Wokwi project files easy to import and use.
- No source files or image assets were moved or deleted as part of this documentation cleanup.

## Suggested future growth

If the project grows beyond this prototype, consider introducing these folders only when there is a real need:

- `firmware/` for multiple board targets or reusable firmware modules.
- `web/` for a larger frontend with its own build tooling.
- `tests/` for automated firmware/dashboard checks.
- `docs/images/` for documentation-specific diagrams and screenshots.

If files are moved later, update the HTML asset paths and Wokwi project configuration at the same time, then test both the dashboard and simulator.
