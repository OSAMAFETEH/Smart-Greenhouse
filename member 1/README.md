# Smart Greenhouse – Member 1: IoT & Circuit Design

ESP32 sensor node that reads temperature, humidity, light intensity and soil moisture every 2 seconds and sends them to the Backend (`POST /api/v1/sensors/ingest`).

## 1. Components

| Component | Role | ESP32 Pin |
|---|---|---|
| ESP32 DevKit | Microcontroller + WiFi | – |
| DHT22 | Temperature (°C) + Humidity (%RH) | GPIO15 (DATA) |
| LDR module | Light intensity | GPIO34 (AO) |
| Potentiometer | Simulates soil moisture | GPIO35 (SIG) |

### Wiring

| Device | VCC | GND | Signal |
|---|---|---|---|
| DHT22 | 3V3 | GND | GPIO15 |
| LDR module | 3V3 | GND | GPIO34 (AO) |
| Potentiometer | 3V3 | GND | GPIO35 |

Notes:
- All sensors are powered from the 3V3 pin (ESP32 inputs are 3.3 V only).
- GPIO34 and GPIO35 are on ADC1 (input-only), so they keep working while WiFi is active.
- All GND pins of the ESP32 are connected internally; any GND pin can be used.

> Circuit diagram: add a screenshot of the Wokwi circuit here (`circuit.png`).

## 2. Setup (Wokwi)

1. Create a new **ESP32 + Arduino** project in Wokwi (not ESP-IDF).
2. Paste the code from `sketch.ino`.
3. Create `libraries.txt` with:
   ```
   DHTesp
   ```
4. Build the circuit as in the wiring table above.
5. Press **Start Simulation** and open the Serial Monitor (115200 baud).

Wokwi project link: `https://wokwi.com/projects/482216141448161281`

### Sending data to the Backend

In `sketch.ino`:
```cpp
const char* SERVER_URL = "https://<PUBLIC_BACKEND_URL>/api/v1/sensors/ingest";
const bool  SEND_TO_BACKEND = true;
```
- Wokwi runs in the cloud, so the Backend must be reachable by a public URL (e.g. ngrok or Cloudflare Tunnel).
- WiFi network in Wokwi: `Wokwi-GUEST` (no password).
- For a quick test without the Backend, use a temporary URL from https://webhook.site.

## 3. Data interface

The ESP32 sends an HTTP POST every **2 seconds** with `Content-Type: application/json`:

```json
{
  "temperature": 28.8,
  "humidity": 77.5,
  "light_intensity": 6.2,
  "soil_moisture": 34.1,
  "source": "hardware"
}
```

| Field | Unit | Range | Source |
|---|---|---|---|
| `temperature` | °C | – | DHT22 |
| `humidity` | %RH | 0–100 | DHT22 |
| `light_intensity` | % | 0–100 | LDR (converted) |
| `soil_moisture` | % | 0–100 | Potentiometer (converted) |
| `source` | – | `"hardware"` | constant |

If the DHT22 read fails, the reading is skipped (incomplete data is never sent).

## 4. Sensor calibration / conversion

The ESP32 ADC is configured to **12-bit resolution**, so raw values range from **0 to 4095** (0 V → 3.3 V).

```
percent = raw × 100 / 4095
```

| Sensor | Raw (example) | Calculation | Result |
|---|---|---|---|
| LDR | 255 | 255 × 100 / 4095 | 6.23 % |
| Potentiometer | 1397 | 1397 × 100 / 4095 | 34.11 % |

- **LDR:** the module output is used directly (more light → higher value in the Wokwi simulation), so no inversion is applied. If a physical module behaves the opposite way, use `lightPercent = 100.0 - lightPercent;`.
- **Potentiometer:** represents soil moisture for the project simulation; turning the knob from min to max gives 0 % → 100 %.
- **DHT22:** temperature and humidity are read directly from the sensor library (`DHTesp`) without conversion. The sensor needs about 2 seconds after power-up before the first valid reading.
- Values are rounded to one decimal place before sending.

## 5. Example readings (Serial Monitor)

```
-------------------------
Temperature: 28.8 C
Humidity: 77.5 %
Light Raw: 255 -> 6.2 %
Soil Raw: 1397 -> 34.1 %
POST 200
```

## 6. Test results

| Test | Result |
|---|---|
| DHT22 temperature/humidity reading | Pass |
| LDR raw → percentage (0–100) | Pass |
| Potentiometer raw → percentage (0–100) | Pass |
| Reading interval = 2 s | Pass |
| HTTP POST returns 200 | Pass |
| Backend stores reading in SensorReadings | `<fill after integration with Member 5>` |

Add screenshots: Serial Monitor output, webhook.site / Swagger receiving the JSON.

## 7. Files

- `sketch.ino` – Arduino C++ code
- `libraries.txt` – Wokwi libraries
- `diagram.json` – Wokwi circuit
- `README.md` – this file
