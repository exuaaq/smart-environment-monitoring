# Smart Environment Monitoring & Access Control System (IoT)

An IoT system built with an **ESP32**, **MQTT** and **Node-RED**, developed and tested in the **Wokwi** simulator. It reads temperature and humidity, publishes the readings over MQTT, shows them on a web dashboard and logs them to CSV. The same dashboard sends commands back to the ESP32 to switch an LED and position a servo that simulates a door lock.

Course project for **Programming Embedded Systems**, Faculty of Polytechnics, University of Zenica (May 2026).

![Full project: Wokwi simulation next to the Node-RED dashboard](images/full-project.png)

## Features

- **Monitoring:** a DHT22 sensor is read every 3 seconds; invalid readings are reported on the serial console instead of being published.
- **MQTT communication:** the ESP32 connects over Wi-Fi to the public HiveMQ broker and reconnects automatically if the connection drops.
- **Remote control:** an ON/OFF switch controls the LED, and a 0–180° slider positions the servo.
- **Dashboard:** gauges and line charts (last hour) for temperature and humidity, plus the two controls.
- **Logging:** every reading is timestamped and appended to a CSV file.

## Architecture

```mermaid
flowchart LR
    DHT[DHT22<br/>GPIO 13] --> ESP[ESP32]
    ESP -->|GPIO 16| LED[LED]
    ESP -->|GPIO 18, PWM| SERVO[Servo]
    ESP -- "publish: tempdata" --> B[(HiveMQ broker<br/>broker.hivemq.com:1883)]
    B -- "subscribe: lights, servo" --> ESP
    B -- "tempdata" --> NR[Node-RED]
    NR -- "publish: lights, servo" --> B
    NR --> DASH[Dashboard:<br/>gauges, charts, controls]
    NR --> CSV[(datalog.csv)]
```

![Block diagram](images/block-diagram.png)

### MQTT topics

| Topic | Direction | Payload | Description |
|---|---|---|---|
| `tempdata` | ESP32 → Node-RED | `temperature,humidity` (text, e.g. `10.8,5.0`) | Sensor readings |
| `lights` | Node-RED → ESP32 | `ON` / `OFF` | LED control |
| `servo` | Node-RED → ESP32 | `0`–`180` | Servo angle in degrees |

## Hardware (simulated in Wokwi)

| Component | Pin | Mode | Purpose |
|---|---|---|---|
| DHT22 | GPIO 13 | `INPUT_PULLUP` | Temperature and humidity |
| LED + 1 kΩ resistor | GPIO 16 | `OUTPUT` | Status indication |
| Servo motor | GPIO 18 | PWM output | Simulated door lock (0–180°) |

![Wokwi circuit](images/wokwi-circuit.png)

## Software

| Technology | Purpose |
|---|---|
| C++ (Arduino framework) on PlatformIO | ESP32 firmware |
| PubSubClient | MQTT client on the ESP32 |
| DHT sensor library, Adafruit Unified Sensor | DHT22 readings |
| ESP32Servo | Servo control |
| Node-RED + node-red-dashboard 3.6.6 | Data processing and dashboard |
| HiveMQ public broker | MQTT broker |
| Wokwi for VS Code | Hardware simulation |

### Firmware logic

After startup the firmware connects to Wi-Fi and the MQTT broker, then loops: it keeps the MQTT connection alive (reconnecting if needed), handles incoming messages on `lights` and `servo`, and periodically reads the DHT22 and publishes valid readings to `tempdata`.

![Application flowchart](images/application-flowchart.png)

## Node-RED Flow

The flow in [`node-red/flows.json`](node-red/flows.json) subscribes to `tempdata`, splits the payload into temperature and humidity for the gauges and charts, adds an ISO timestamp for the CSV log, and publishes the switch and slider values to `lights` and `servo`.

![Node-RED flow](images/node-red-flow.png)

![Dashboard](images/dashboard.png)

## Repository Structure

```text
.
├── firmware/            # PlatformIO project (ESP32 firmware + Wokwi simulation)
│   ├── src/main.cpp
│   ├── platformio.ini
│   ├── diagram.json     # Wokwi circuit
│   └── wokwi.toml
├── node-red/
│   └── flows.json       # Node-RED flow
├── docs/
│   └── SEMS.pdf         # Project report (Bosnian)
├── images/              # Figures used in this README
├── demo.mp4             # Demo video
└── README.md
```

## How to Run

**Requirements:** VS Code with the [PlatformIO](https://platformio.org/) and [Wokwi](https://docs.wokwi.com/vscode/getting-started) extensions (Wokwi for VS Code needs a free license), and Node-RED.

1. **Node-RED:** install the dashboard nodes (`npm install node-red-dashboard`, version 3.6.6 was used) and import [`node-red/flows.json`](node-red/flows.json) via *Menu → Import*.
2. **CSV path:** the *file* node writes to `C:\Users\Exuaaq-Dev\Documents\Data\datalog.csv`. Change it to a path that exists on your machine, then deploy.
3. **Firmware:** open the `firmware/` folder in VS Code and build it (`pio run`). The libraries are installed automatically from `platformio.ini`.
4. **Simulation:** press `F1` and run **Wokwi: Start Simulator**. The ESP32 connects through the simulator's `Wokwi-GUEST` network and then to `broker.hivemq.com`. `wokwi.toml` uses Windows-style paths; on Linux or macOS change the backslashes to forward slashes.
5. **Dashboard:** open `http://127.0.0.1:1880/ui`.

## Demo and Documentation

- Demo video: [`demo.mp4`](demo.mp4)
- Project report (in Bosnian): [`docs/SEMS.pdf`](docs/SEMS.pdf)

## Limitations

- Everything runs in simulation. The sensor values come from Wokwi's DHT22 model, not from real hardware.
- The public HiveMQ broker has no authentication or TLS, and the topic names are generic, so anyone who knows them could read the data or send commands. A real deployment needs a private broker with credentials and TLS, and unique topic names.
- The servo is only a slider-controlled actuator. There is no user authentication or access logic behind the "access control".
- The CSV log has no header row and the output path is hard-coded.

## Possible Improvements

- Secure MQTT (TLS) with username and password
- User authentication on the dashboard
- Database instead of CSV logging
- Multiple sensors and threshold alerts (email or SMS)
- OTA firmware updates
