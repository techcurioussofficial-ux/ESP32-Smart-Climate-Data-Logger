# ESP32 Smart Climate Data Logger 🌡️

A smart IoT-based climate monitoring and data logging system using **ESP32, DHT11, and a 0.96-inch OLED Display**. This project measures temperature and humidity, displays live readings on an OLED screen, and automatically saves sensor data to the ESP32's internal flash storage using LittleFS.

It also provides a mobile-friendly web dashboard where you can monitor live climate readings, view temperature and humidity charts, and download recorded data as a CSV file.

---

## 🚀 Features

- 🌡️ Real-time temperature monitoring.
- 💧 Real-time humidity monitoring.
- 📟 Live readings on a 0.96-inch OLED display.
- 💾 Automatic data logging using ESP32 LittleFS.
- ⏱️ Configurable logging interval (default: 5 seconds).
- 🌐 Mobile-friendly web dashboard.
- 📊 Temperature and humidity charts.
- 📥 Download sensor history as a CSV file.
- 📡 Wi-Fi connectivity with automatic Access Point fallback.
- 🕒 Timestamp support using NTP time synchronization.
- 🔄 Automatic log file rotation to manage storage space.

---

## 🧰 Components Required

| Component | Quantity |
|---|---:|
| ESP32 DevKit V1 | 1 |
| DHT11 Temperature & Humidity Sensor | 1 |
| 0.96-inch OLED Display (SSD1306, I2C, 128×64) | 1 |
| Jumper Wires | As required |
| Breadboard | 1 |

---

## 🔌 Circuit Connections

Connect all components to the ESP32 according to the following wiring table.

### 1. DHT11 Sensor Connections

| DHT11 Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| DATA | GPIO 4 |
| GND | GND |

### 2. OLED Display Connections

**Display:** SSD1306 128×64 I2C OLED

| OLED Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

**OLED I2C Address:** `0x3C`

### 📌 Complete Wiring Summary

| ESP32 Pin | Connected Component |
|---|---|
| 3.3V | DHT11 VCC + OLED VCC |
| GND | DHT11 GND + OLED GND |
| GPIO 4 | DHT11 DATA |
| GPIO 21 | OLED SDA |
| GPIO 22 | OLED SCL |

**Important:** Make sure all GND connections are connected together. Check the pin labels on your sensor module before powering the circuit.

---

## 📷 Project Images

Add your project images inside the `Images` folder using these filenames:

### Project Setup
`Images/Project_Setup.png`

### Wiring Diagram
`Images/Wiring_Diagram.png`

### Web Dashboard
`Images/Dashboard.png`

---

## 💻 Software Requirements

- Arduino IDE
- ESP32 Board Package
- USB Data Cable
- Wi-Fi Network

### Required Arduino Libraries

Install these libraries from Arduino IDE Library Manager:

1. Adafruit DHT Sensor Library
2. Adafruit Unified Sensor
3. Adafruit GFX Library
4. Adafruit SSD1306

The ESP32 LittleFS, WiFi, WebServer, and time functionality are provided by the ESP32 Arduino core.

---

## ⚙️ Installation & Setup

### Step 1: Install ESP32 Board Support

Open Arduino IDE and install the ESP32 board package using Boards Manager.

### Step 2: Install Required Libraries

Install all four libraries listed in the Software Requirements section.

### Step 3: Download the Project

Clone this repository or download it as a ZIP file.

### Step 4: Open the Arduino Code

Open:

`Code/Smart_Climate_Data_Logger.ino`

### Step 5: Configure Wi-Fi

Find the Wi-Fi configuration section in the code and enter your network credentials:

```cpp
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
```

Replace the placeholders with your Wi-Fi name and password.

**Security:** Do not upload your private Wi-Fi credentials to a public GitHub repository.

### Step 6: Select Board and Port

In Arduino IDE, select:

- Board: ESP32 Dev Module (or the appropriate ESP32 DevKit V1 board option)
- Port: Your ESP32 COM port

### Step 7: Upload the Code

Connect your ESP32 to the computer and upload the sketch.

Open Serial Monitor at **115200 baud** to view connection information and system messages.

---

## 🌐 Accessing the Web Dashboard

After uploading the code, the ESP32 will attempt to connect to your configured Wi-Fi network.

### Wi-Fi Mode

When connected successfully, open the ESP32's IP address in a browser on a device connected to the same network.

Example:

`http://192.168.1.100`

Use the actual IP address printed in Serial Monitor.

### Access Point Mode

If the ESP32 cannot connect to the configured Wi-Fi network, it starts its own Wi-Fi Access Point.

Default Access Point details:

| Setting | Value |
|---|---|
| Wi-Fi Name | `TechCurious-Logger` |
| Password | `TClogger123` |
| Dashboard URL | `http://192.168.4.1` |

Connect your phone or computer to this Wi-Fi network and open the dashboard URL.

---

## 📊 How It Works

1. The DHT11 sensor measures temperature and humidity.
2. ESP32 reads the sensor values through GPIO 4.
3. Live readings are displayed on the OLED screen.
4. Every 5 seconds, sensor readings are saved to a CSV file in LittleFS.
5. The ESP32 web server provides live readings and historical data.
6. The dashboard displays temperature and humidity charts.
7. Users can download the stored sensor data as a CSV file.

### Data Storage

The project stores recorded data in:

`/climate_log.csv`

Example CSV format:

```csv
timestamp,temperature_c,humidity_percent
2026-12-22 10:00:00,28.5,65.0
2026-12-22 10:00:05,28.6,64.8
2026-12-22 10:00:10,28.7,64.5
```

*The values above are illustrative examples, not actual measured readings.*

### Download CSV Data

Open the following URL in your browser:

`http://ESP32_IP_ADDRESS/download`

Replace `ESP32_IP_ADDRESS` with your ESP32's actual IP address.

---

## 📁 Project Structure

```text
ESP32-Smart-Climate-Data-Logger/
│
├── Code/
│   └── Smart_Climate_Data_Logger.ino
│
├── Images/
│   ├── Project_Setup.png
│   ├── Wiring_Diagram.png
│   └── Dashboard.png
│
├── README.md
└── LICENSE
```

---

## 🔧 Troubleshooting

| Problem | Possible Solution |
|---|---|
| OLED not displaying | Check SDA, SCL, VCC, GND and I2C address `0x3C`. |
| DHT11 reading error | Check DATA connection to GPIO 4 and sensor power. |
| ESP32 not connecting to Wi-Fi | Verify Wi-Fi name and password. |
| Dashboard not opening | Check the ESP32 IP address and network connection. |
| CSV download not working | Check LittleFS initialization and stored log file. |
| ESP32 not detected | Check the USB data cable and COM port. |

---

## 🔮 Future Improvements

- Add support for DHT22 and other sensors.
- Add an SD card storage option.
- Add cloud data monitoring.
- Add temperature and humidity alerts.
- Add historical data filtering and export options.

---

## 👨‍💻 Developed By

**TechCurious**

Turning Tech into Curiosity!

🌐 Website: https://www.techcurious.in/

📺 YouTube: TechCurious

💡 Explore electronics, Arduino, ESP32, IoT, robotics, and DIY technology projects.

---

⭐ If you like this project, consider giving this repository a star on GitHub!

**#ESP32 #Arduino #IoT #DHT11 #LittleFS #OLED #TechCurious**
