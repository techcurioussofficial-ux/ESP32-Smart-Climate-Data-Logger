/*
  TechCurious - ESP32 Smart Climate Data Logger
  Hardware:
    ESP32 DevKit V1
    DHT11 DATA -> GPIO 4
    SSD1306 128x64 I2C OLED: SDA -> GPIO 21, SCL -> GPIO 22
    Sensor/OLED VCC -> 3.3V, GND -> GND

  Features:
    - DHT11 sampling and LittleFS CSV logging every 5 seconds
    - OLED live status
    - Mobile-friendly dashboard with temperature/humidity charts
    - CSV download
    - NTP time sync (India Standard Time)
    - Wi-Fi station mode with fallback access point

  Arduino IDE libraries:
    - DHT sensor library by Adafruit
    - Adafruit Unified Sensor
    - Adafruit GFX Library
    - Adafruit SSD1306

  Board: ESP32 Dev Module
*/

#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <Wire.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <time.h>

#define DHT_PIN       4
#define DHT_TYPE      DHT11
#define OLED_SDA      21
#define OLED_SCL      22
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1

// Enter your Wi-Fi details. Keep real credentials out of public GitHub.
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// Fallback AP is started if the router connection fails.
const char* AP_SSID = "TechCurious-Logger";
const char* AP_PASSWORD = "TClogger123";

const char* LOG_FILE = "/climate_log.csv";
const unsigned long SAMPLE_INTERVAL_MS = 5000;
const size_t MAX_LOG_BYTES = 512 * 1024; // Rotate log when it reaches 512 KB.

DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
WebServer server(80);

float currentTemp = NAN;
float currentHumidity = NAN;
unsigned long lastSampleMillis = 0;
unsigned long totalReadings = 0;
bool oledReady = false;
bool fsReady = false;
bool timeReady = false;
bool apMode = false;
String deviceIP = "";

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="theme-color" content="#101827">
<title>TechCurious | Smart Climate Logger</title>
<style>
:root{color-scheme:dark;--bg:#0b1220;--panel:#131f32;--muted:#9aabc2;--line:#26364d;--cyan:#36c5f0;--orange:#ffb45c}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:#edf5ff;font:15px system-ui,Segoe UI,Arial}
header{padding:22px max(18px,calc((100% - 1100px)/2));background:#101b2d;border-bottom:1px solid var(--line)}
h1{font-size:22px;margin:0 0 5px}header p{margin:0;color:var(--muted);font-size:13px}
main{max-width:1100px;margin:auto;padding:18px}
.top{display:flex;justify-content:space-between;align-items:center;gap:12px;flex-wrap:wrap;margin-bottom:16px}
.status{color:#9ee7b4;font-size:13px}.grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:14px}
.card{background:var(--panel);border:1px solid var(--line);border-radius:15px;padding:17px;min-width:0}
.label{color:var(--muted);font-size:13px}.value{font-size:34px;font-weight:700;margin:8px 0}.unit{font-size:16px;color:var(--muted)}
.small{color:var(--muted);font-size:12px}.wide{grid-column:1/-1}
canvas{width:100%;height:210px;display:block}
button{border:1px solid #36516f;background:#1c304a;color:#fff;padding:10px 14px;border-radius:9px;cursor:pointer}
button:hover{background:#294566}.actions{display:flex;gap:9px;flex-wrap:wrap}
footer{text-align:center;color:var(--muted);font-size:12px;padding:22px}
@media(max-width:620px){.grid{grid-template-columns:1fr}.wide{grid-column:auto}.value{font-size:30px}}
</style>
</head>
<body>
<header><h1>Smart Climate Data Logger</h1><p>ESP32 · DHT11 · OLED · LittleFS historical records</p></header>
<main>
 <div class="top"><div><div class="status" id="connection">Connecting to ESP32…</div><div class="small" id="updated">Waiting for first update</div></div>
 <div class="actions"><button onclick="loadData()">Refresh</button><button onclick="location.href='/download'">Download CSV</button></div></div>
 <section class="grid">
  <div class="card"><div class="label">Temperature</div><div class="value" id="temp">--<span class="unit"> °C</span></div><div class="small" id="tempTime">Live sensor reading</div></div>
  <div class="card"><div class="label">Humidity</div><div class="value" id="hum">--<span class="unit"> %</span></div><div class="small">Relative humidity</div></div>
  <div class="card"><div class="label">Saved readings</div><div class="value" id="count">--</div><div class="small">Records stored in ESP32 flash</div></div>
  <div class="card"><div class="label">Logger status</div><div class="value" style="font-size:23px" id="logger">--</div><div class="small" id="clock">Device time</div></div>
  <div class="card wide"><div class="label">Temperature history</div><canvas id="tempChart"></canvas></div>
  <div class="card wide"><div class="label">Humidity history</div><canvas id="humChart"></canvas></div>
 </section>
</main>
<footer>Created by TechCurious · Keep building, keep experimenting.</footer>
<script>
function drawChart(id, values, color, suffix){
 const c=document.getElementById(id),ctx=c.getContext('2d'),w=c.clientWidth,h=210,dpr=window.devicePixelRatio||1;
 c.width=w*dpr;c.height=h*dpr;ctx.scale(dpr,dpr);ctx.clearRect(0,0,w,h);
 if(!values.length){ctx.fillStyle='#9aabc2';ctx.fillText('No saved readings yet',12,30);return}
 const nums=values.map(x=>x.v).filter(Number.isFinite);if(!nums.length)return;
 let min=Math.min(...nums),max=Math.max(...nums);if(min===max){min-=1;max+=1}
 const left=38,right=10,top=12,bottom=24,pw=w-left-right,ph=h-top-bottom;
 ctx.font='11px system-ui';ctx.strokeStyle='#26364d';ctx.fillStyle='#9aabc2';ctx.lineWidth=1;
 for(let i=0;i<4;i++){let y=top+i*ph/3;ctx.beginPath();ctx.moveTo(left,y);ctx.lineTo(w-right,y);ctx.stroke();ctx.fillText((max-(max-min)*i/3).toFixed(1)+suffix,2,y+4)}
 ctx.strokeStyle=color;ctx.lineWidth=2;ctx.beginPath();
 values.forEach((p,i)=>{let x=left+(values.length===1?0:i*pw/(values.length-1));let y=top+(max-p.v)*ph/(max-min);if(i===0)ctx.moveTo(x,y);else ctx.lineTo(x,y)});
 ctx.stroke();ctx.fillStyle='#9aabc2';ctx.fillText('Older',left,h-5);ctx.fillText('Latest',w-48,h-5);
}
async function loadData(){
 try{
  const r=await fetch('/api/data');if(!r.ok)throw Error('HTTP '+r.status);const d=await r.json();
  document.getElementById('connection').textContent='● Connected to ESP32';
  document.getElementById('temp').innerHTML=(d.temperature===null?'--':d.temperature.toFixed(1))+'<span class="unit"> °C</span>';
  document.getElementById('hum').innerHTML=(d.humidity===null?'--':d.humidity.toFixed(1))+'<span class="unit"> %</span>';
  document.getElementById('count').textContent=d.totalReadings;
  document.getElementById('logger').textContent=d.storageReady?'Recording':'Storage error';
  document.getElementById('clock').textContent=d.time;
  document.getElementById('updated').textContent='Last dashboard update: '+new Date().toLocaleTimeString();
  const h=await (await fetch('/api/history')).json();
  drawChart('tempChart',h.map(x=>({v:x.t})).filter(x=>Number.isFinite(x.v)),'#36c5f0','°');
  drawChart('humChart',h.map(x=>({v:x.h})).filter(x=>Number.isFinite(x.v)),'#ffb45c','%');
 }catch(e){document.getElementById('connection').textContent='● ESP32 not reachable — check Wi-Fi';}
}
loadData();setInterval(loadData,5000);window.addEventListener('resize',loadData);
</script>
</body></html>
)rawliteral";

String jsonFloat(float value) {
  if (isnan(value)) return "null";
  return String(value, 1);
}

String getTimeString() {
  struct tm timeInfo;
  if (getLocalTime(&timeInfo, 10)) {
    char buffer[24];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeInfo);
    return String(buffer);
  }
  return String("Time not synced");
}

void updateOLED() {
  if (!oledReady) return;
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("TECHCURIOUS LOGGER");
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);
  display.setCursor(0, 17);
  display.print("Temp: ");
  if (isnan(currentTemp)) display.println("--");
  else { display.print(currentTemp, 1); display.println(" C"); }
  display.setCursor(0, 30);
  display.print("Humidity: ");
  if (isnan(currentHumidity)) display.println("--");
  else { display.print(currentHumidity, 1); display.println(" %"); }
  display.setCursor(0, 44);
  display.print("Records: ");
  display.println(totalReadings);
  display.setCursor(0, 55);
  display.print(apMode ? "AP: " : "IP: ");
  display.print(deviceIP);
  display.display();
}

void createLogIfNeeded() {
  if (!LittleFS.exists(LOG_FILE)) {
    File file = LittleFS.open(LOG_FILE, FILE_WRITE);
    if (file) {
      file.println("timestamp,temperature_c,humidity_percent");
      file.close();
    }
  }
}

void countExistingRows() {
  totalReadings = 0;
  File file = LittleFS.open(LOG_FILE, FILE_READ);
  if (!file) return;
  while (file.available()) {
    String line = file.readStringUntil('\n');
    if (line.length() && !line.startsWith("timestamp")) totalReadings++;
  }
  file.close();
}

void rotateLogIfNeeded() {
  File file = LittleFS.open(LOG_FILE, FILE_READ);
  if (!file) return;
  size_t size = file.size();
  file.close();
  if (size >= MAX_LOG_BYTES) {
    LittleFS.remove(LOG_FILE);
    createLogIfNeeded();
    totalReadings = 0;
    Serial.println("Log reached 512 KB; started a fresh CSV file.");
  }
}

void saveReading(float temperature, float humidity) {
  if (!fsReady) return;
  rotateLogIfNeeded();
  File file = LittleFS.open(LOG_FILE, FILE_APPEND);
  if (!file) {
    Serial.println("ERROR: Could not open log file for append.");
    return;
  }
  String timestamp = getTimeString();
  file.print(timestamp);
  file.print(",");
  file.print(temperature, 1);
  file.print(",");
  file.println(humidity, 1);
  file.close();
  totalReadings++;
}

void handleRoot() {
  server.send_P(200, "text/html", INDEX_HTML);
}

void handleData() {
  String json = "{";
  json += "\"temperature\":" + jsonFloat(currentTemp) + ",";
  json += "\"humidity\":" + jsonFloat(currentHumidity) + ",";
  json += "\"totalReadings\":" + String(totalReadings) + ",";
  json += "\"storageReady\":" + String(fsReady ? "true" : "false") + ",";
  json += "\"time\":\"" + getTimeString() + "\"";
  json += "}";
  server.send(200, "application/json", json);
}

void handleHistory() {
  String json = "[";
  if (fsReady) {
    File file = LittleFS.open(LOG_FILE, FILE_READ);
    if (file) {
      // Keep the most recent 600 records in the dashboard response.
      const int MAX_POINTS = 600;
      String rows[MAX_POINTS];
      int count = 0;
      while (file.available()) {
        String line = file.readStringUntil('\n');
        line.trim();
        if (!line.length() || line.startsWith("timestamp")) continue;
        if (count < MAX_POINTS) rows[count++] = line;
        else {
          for (int i = 1; i < MAX_POINTS; i++) rows[i - 1] = rows[i];
          rows[MAX_POINTS - 1] = line;
        }
      }
      file.close();
      for (int i = 0; i < count; i++) {
        int first = rows[i].indexOf(',');
        int second = rows[i].indexOf(',', first + 1);
        if (first < 0 || second < 0) continue;
        String temp = rows[i].substring(first + 1, second);
        String hum = rows[i].substring(second + 1);
        if (json.length() > 1) json += ",";
        json += "{\"t\":" + temp + ",\"h\":" + hum + "}";
      }
    }
  }
  json += "]";
  server.send(200, "application/json", json);
}

void handleDownload() {
  if (!fsReady || !LittleFS.exists(LOG_FILE)) {
    server.send(500, "text/plain", "Log storage is not available.");
    return;
  }
  File file = LittleFS.open(LOG_FILE, FILE_READ);
  server.sendHeader("Content-Disposition", "attachment; filename=climate_log.csv");
  server.streamFile(file, "text/csv");
  file.close();
}

void startWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  unsigned long started = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - started < 15000) {
    delay(400);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    deviceIP = WiFi.localIP().toString();
    Serial.print("Wi-Fi connected. Dashboard: http://");
    Serial.println(deviceIP);
    configTime(19800, 0, "pool.ntp.org", "time.google.com");
    struct tm timeInfo;
    timeReady = getLocalTime(&timeInfo, 10000);
    Serial.println(timeReady ? "NTP time synchronized." : "NTP time not available yet.");
  } else {
    apMode = true;
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASSWORD);
    deviceIP = WiFi.softAPIP().toString();
    Serial.println("Router Wi-Fi unavailable. Started fallback access point.");
    Serial.print("Connect to Wi-Fi: "); Serial.println(AP_SSID);
    Serial.print("Password: "); Serial.println(AP_PASSWORD);
    Serial.print("Dashboard: http://"); Serial.println(deviceIP);
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\nTechCurious Smart Climate Data Logger");

  dht.begin();
  Wire.begin(OLED_SDA, OLED_SCL);
  oledReady = display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  if (!oledReady) Serial.println("WARNING: OLED not found at I2C address 0x3C.");

  fsReady = LittleFS.begin(true);
  if (fsReady) {
    createLogIfNeeded();
    countExistingRows();
    Serial.println("LittleFS ready.");
  } else {
    Serial.println("ERROR: LittleFS mount failed.");
  }

  startWiFi();

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/data", HTTP_GET, handleData);
  server.on("/api/history", HTTP_GET, handleHistory);
  server.on("/download", HTTP_GET, handleDownload);
  server.begin();
  Serial.println("Web server started.");

  currentTemp = dht.readTemperature();
  currentHumidity = dht.readHumidity();
  if (!isnan(currentTemp) && !isnan(currentHumidity)) {
    saveReading(currentTemp, currentHumidity);
  }
  updateOLED();
  lastSampleMillis = millis();
}

void loop() {
  server.handleClient();

  if (millis() - lastSampleMillis >= SAMPLE_INTERVAL_MS) {
    lastSampleMillis = millis();

    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    if (!isnan(temperature) && !isnan(humidity)) {
      currentTemp = temperature;
      currentHumidity = humidity;
      saveReading(currentTemp, currentHumidity);
      Serial.printf("Temperature: %.1f C | Humidity: %.1f %% | Records: %lu\n",
                    currentTemp, currentHumidity, totalReadings);
    } else {
      Serial.println("WARNING: Failed to read from DHT11. Check wiring.");
    }
    updateOLED();
  }
}
