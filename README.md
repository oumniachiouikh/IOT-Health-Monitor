# IoT Health Monitor

**Real-time health monitoring system using ESP32 sensors, MQTT, Node-RED, InfluxDB, and Grafana.**

An end-to-end IoT pipeline that collects tremor (MPU6050 accelerometer) and skin conductance (GSR sensor) data from an ESP32 microcontroller, transmits it over MQTT, processes it through Node-RED, stores it in InfluxDB, and visualizes it with Grafana dashboards.

---

## Architecture

```
ESP32 (sensors)
  │  MQTT publish (every 2s)
  │  ─── iot/data/tremor      → { device, tremor_score }
  │  ─── iot/data/hydration   → { device, se_impedance }
  ▼
Mosquitto MQTT Broker (port 1883)
  │
  ▼
Node-RED (port 1880)
  │  ├─ Transform → InfluxDB Line Protocol
  │  ├─ Alert detection (tremor > 0.8, impedance < 9000)
  │  └─ Email notifications (Gmail SMTP)
  ▼
InfluxDB 1.x (port 8086) — database: heart_data
  │  ├─ measurement: tremor_data  → fields: tremor_score
  │  └─ measurement: hydration_data → fields: se_impedance
  ▼
Grafana (port 3000) — real-time dashboards
```

## Hardware

| Component | Purpose | Interface |
|-----------|---------|-----------|
| **ESP32** | Main microcontroller, WiFi + MQTT | Built-in WiFi |
| **MPU6050** | 6-axis accelerometer + gyroscope | I2C (SDA=21, SCL=22) |
| **GSR Sensor** | Galvanic Skin Response (skin conductance) | Analog (GPIO 34) |

## Getting Started

### Prerequisites

- Docker & Docker Compose
- ESP32 with PlatformIO or Arduino IDE
- (Optional) Python 3.x for ML notebooks

### 1. Clone and start the infrastructure

```bash
git clone https://github.com/oumniachiouikh/IOT-Health-Monitor.git
cd IOT-Health-Monitor
docker-compose up -d
```

This starts Mosquitto, Node-RED, InfluxDB, and Grafana.

### 2. Flash the ESP32 firmware

Open `esp32/esp32.ino` in Arduino IDE or PlatformIO.
Update WiFi credentials and MQTT broker IP, then upload to the board.

### 3. Access the services

| Service | URL | Credentials |
|---------|-----|-------------|
| Node-RED | http://localhost:1880 | — |
| InfluxDB | http://localhost:8086 | admin / admin1234 |
| Grafana | http://localhost:3000 | admin / admin |

### 4. Simulated data (no hardware?)

Use `data.csv` for testing — 30 minutes of realistic sensor readings at 2-second intervals, including two simulated movement events.

## Project structure

```
IOT-Health-Monitor/
├── docker-compose.yml       # Orchestrates all 4 containers
├── data.csv                 # Simulated sensor data (900+ rows)
├── esp32/
│   ├── esp32.ino            # Production firmware
│   └── esp32_sensors_test/  # Test firmware variant
├── mosquitto/config/
│   └── mosquitto.conf       # MQTT broker config (anonymous, port 1883)
├── node-red/data/
│   ├── flows.json           # Node-RED flow definitions
│   ├── settings.js          # Runtime configuration
│   └── package.json         # Node dependencies
├── influxdb/data/           # Time-series data (auto-created)
├── grafana/                 # Grafana config, plugins, dashboards
└── ML_Task1_IoT_Heart_Monitor.ipynb  # ML classification notebook
```

## Machine Learning

The repository includes a Jupyter notebook (`ML_Task1_IoT_Heart_Monitor.ipynb`) that applies supervised and unsupervised learning to detect movement events from the sensor data:

- **Binary classification** — Logistic Regression, Decision Tree, Random Forest, SVM, Gradient Boosting
- **Time-series forecasting** — Random Forest regressor for tremor score prediction
- **Clustering** — PCA + KMeans for unsupervised pattern discovery

## Alerting

Node-RED is configured to send email alerts via Gmail SMTP when:
- **Tremor score > 0.8** (possible fall or seizure)
- **SE impedance < 9000** (abnormal skin conductance)

## Technologies

- **C++** (ESP32 firmware with ArduinoJson)
- **Docker** — containerized microservices
- **Mosquitto** — MQTT message broker
- **Node-RED** — flow-based data processing and alerting
- **InfluxDB 1.x** — time-series database
- **Grafana** — metrics visualization
- **Python** — ML data analysis (scikit-learn, pandas, matplotlib)
- **Qt** — companion desktop tools

## Author

**Oumnia Chiouikh** — M1 IOT, Université Marie et Louis Pasteur

*Project supervised by Joseph Azar (LAS module — Réalisation et développement d'applications IoT).*
