# ESP32 Smart Climate Data Logger 🌡️📊

![ESP32 Project Setup](ImagesProject_Setup.png)

A Wi-Fi-enabled temperature and humidity data logger built with ESP32, DHT11 sensor, and SSD1306 OLED display. It records readings every 5 seconds using LittleFS and provides a web dashboard with historical charts and CSV export.


## Features

- Temperature and relative humidity monitoring using DHT11
- Automatic data logging every 5 seconds
- CSV records stored in ESP32 LittleFS flash
- 128×64 SSD1306 OLED live display
- Mobile-friendly dashboard hosted by the ESP32
- Temperature and humidity history charts (latest 600 records)
- Download the stored log as a CSV file
- India Standard Time (IST) synchronization through NTP when internet is available
- Fallback Wi-Fi access point if the configured router cannot be reached
- Log file rotation when it reaches approximately 512 KB

### 🚀 PCB Design & Manufacturing with JLCPCB

If you're working on a similar sensor-based project and want a more compact hardware setup, you can consider [JLCPCB](https://jlcpcb.com/?from=techcurious) for PCB layout and fabrication services.

If you already have a circuit design but need help arranging components and routing connections, its PCB layout service can help prepare the design for manufacturing.

If you're reading this project and would like to try the service, you can use the **$105 PCB Layout Coupon** to get started:

**[Claim Your $105 PCB Layout Coupon](https://jlcpcb.com/promotion/1776849103?from=techcurious_coupon)**
## Hardware Required

| Component | Quantity |
|---|---:|
| ESP32 DevKit V1 | 1 |
| DHT11 temperature and humidity sensor | 1 |
| 0.96-inch 128×64 SSD1306 I2C OLED | 1 |
| Jumper wires | As required |
| USB data cable | 1 |

## Circuit Connections
## Circuit Wiring Diagram

![ESP32 Wiring Diagram](Wiring_Diagram.png)


### DHT11

| DHT11 Pin | ESP32 |
|---|---|
| VCC | 3.3V |
| DATA | GPIO 4 |
| GND | GND |

### SSD1306 I2C OLED

| OLED Pin | ESP32 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

**Note:** If using a bare 4-pin DHT11 sensor rather than a module, add the required pull-up resistor between DATA and VCC according to the sensor module/datasheet. All grounds must be common. Confirm your particular OLED is SSD1306 at I2C address `0x3C`; other controllers/addresses may need code changes.

## Software Requirements

- Arduino IDE
- ESP32 board support package
- Board selection: **ESP32 Dev Module**
- Upload speed and other settings may remain at their defaults initially.

### Required Libraries

Install these through Arduino IDE Library Manager:

1. DHT sensor library by Adafruit
2. Adafruit Unified Sensor
3. Adafruit GFX Library
4. Adafruit SSD1306

The following are provided by the ESP32 Arduino core and do not need separate Library Manager installation: `WiFi`, `WebServer`, `LittleFS`, and `time`.

## Setup and Installation

1. Download or clone this repository.
2. Open `Code/Smart_Climate_Data_Logger.ino` in Arduino IDE.
3. Install the libraries listed above.
4. In the sketch, replace the Wi-Fi placeholders:

   ```cpp
   const char* WIFI_SSID = "YOUR_WIFI_NAME";
   const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
   ```

5. Select **ESP32 Dev Module** and the correct COM port.
6. Upload the sketch.
7. Open Serial Monitor at **115200 baud**.
8. Wait for the ESP32 to connect and print its dashboard IP address.
9. Open that IP address in a phone or computer browser connected to the same network.

### Fallback Access Point

If the configured router connection is not available, the ESP32 starts its own access point:

| Setting | Value |
|---|---|
| Wi-Fi name | `TechCurious-Logger` |
| Password | `TClogger123` |
| Dashboard URL | `http://192.168.4.1` |

Connect your phone to this access point and open the dashboard URL. In fallback AP mode, internet-based NTP time synchronization will not be available; timestamps may show `Time not synced` until time is synchronized.

## Web Dashboard

![Climate Monitoring Dashboard](Dashboard.png)

## Dashboard

The dashboard provides:

- Current temperature and humidity
- Number of saved readings
- Logger/storage status
- Historical temperature chart
- Historical humidity chart
- CSV download button

The charts show up to the latest 600 stored records. The full currently retained CSV log can be downloaded using the **Download CSV** button or by visiting `/download`.

## Data Storage

Readings are appended to:

```text
/climate_log.csv
```

CSV columns:

```text
timestamp,temperature_c,humidity_percent
```

The log is stored in the ESP32's LittleFS partition. When the file reaches approximately 512 KB, the sketch clears the old log and starts a new one to prevent unbounded file growth. This means the device does not preserve an unlimited history. The number of days retained depends on the actual record size and flash partition.

At a 5-second interval, the logger attempts up to 17,280 readings per day. Actual storage duration depends on CSV row size and available LittleFS space.

## Troubleshooting

- **DHT read errors:** Check DATA on GPIO 4, power, ground, and sensor type. This sketch is configured for DHT11.
- **OLED blank:** Check SDA GPIO 21, SCL GPIO 22, power, ground, SSD1306 controller, and I2C address `0x3C`.
- **Dashboard not opening:** Check Serial Monitor for the IP address and ensure the phone and ESP32 are on the same Wi-Fi network.
- **No correct timestamps:** Ensure the ESP32 has internet access during NTP synchronization.
- **Wi-Fi credentials:** Use your own credentials locally; do not commit private passwords to a public repository.

## Project Structure

```text
ESP32-Smart-Climate-Data-Logger/
├── Code/
│   └── Smart_Climate_Data_Logger.ino
├── Images/
│   └── (add your project photos and wiring diagram here)
└── README.md
```

## Future Improvements

- Download selected date ranges
- Daily and weekly summary statistics
- Configurable sampling interval from the dashboard
- Sensor calibration and alert thresholds
- Cloud backup and remote access

## Developed By

**TechCurious**  
Turning Tech into Curiosity!

Website: https://www.techcurious.in/

If you find this project useful, consider giving the repository a ⭐ star and sharing your improvements.

**Happy Building! 🚀**
