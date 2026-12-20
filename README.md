# HWA26-D6WX

\\# Smart IoT Soil Moisture Monitoring System (`HWA26-D6WX`)







An ESP32-based smart agriculture monitor that reads soil moisture, air temperature, humidity, and optional light intensity, displays live status on an SSD1306 OLED screen, triggers a buzzer alert when soil is dry, controls a water pump via a relay (Auto / Manual ON / Manual OFF), and serves a real-time web dashboard over its own Wi-Fi Access Point.







\\## Architecture



\\- \\\*\\\*Controller:\\\*\\\* ESP32 running a local HTTP `WebServer` on port `80` and Wi-Fi AP (`192.168.4.1`).



\\- \\\*\\\*Sensors \\\& Actuators:\\\*\\\*



\&#x20; - Soil Moisture Sensor (Analog) -> `GPIO 34`



\&#x20; - DHT11 Temperature \\\& Humidity Sensor -> `GPIO 4`



\&#x20; - LDR Light Sensor (optional, `USE\\\_LDR = false` by default) -> `GPIO 35`



\&#x20; - SSD1306 128x64 OLED Display (I2C, address `0x3C`) -> `GPIO 21` (SDA) / `GPIO 22` (SCL)



\&#x20; - Buzzer (dry-soil alert) -> `GPIO 5`



\&#x20; - 1-Channel Relay / Water Pump (`RELAY\\\_ACTIVE\\\_LOW = true`) -> `GPIO 26`



\\- \\\*\\\*Web Interface:\\\*\\\* Embedded HTML/CSS/JS dashboard (`INDEX\\\_HTML` in `PROGMEM`) polling `/data` every 2.5 s and sending pump control commands via `/pump?mode=auto|on|off`.







\\## Configuration / Environment Variables



There is no `.env` file; all configurable constants are at the top of `Soil\\\_Monitor/soil\\\_monitor.ino`:



\\- `AP\\\_SSID`: `"SoilMonitor"` (ESP32 Wi-Fi AP name)



\\- `AP\\\_PASS`: `"soil1234"` (AP password, min 8 characters)



\\- `AirValue`: `3500` (raw ADC reading in dry air)



\\- `WaterValue`: `1200` (raw ADC reading in water)



\\- `ALARM\\\_PERCENT`: `35` (dry-soil buzzer threshold)



\\- `PUMP\\\_ON\\\_PERCENT`: `35` / `PUMP\\\_OFF\\\_PERCENT`: `50` (auto hysteresis thresholds)



\\- `PUMP\\\_MAX\\\_RUN\\\_MS`: `300000` (5-minute safety shutoff)



\\- `USE\\\_LDR`: `false` (set `true` if LDR is wired to `GPIO 35`)



\\- `RELAY\\\_ACTIVE\\\_LOW`: `true` (set `false` for active-high relay modules)







\\## Required Libraries (Arduino IDE)



Install via Library Manager:



\\- `Adafruit GFX Library`



\\- `Adafruit SSD1306`



\\- `DHT sensor library` (by Adafruit)







Built-in ESP32 libraries used: `WiFi`, `WebServer`, `Wire`.







\\## Run Steps



1\\. Wire the sensors, OLED, buzzer, and relay to the GPIOs listed above.



2\\. Open `Soil\\\_Monitor/soil\\\_monitor.ino` in Arduino IDE and select your ESP32 board and COM port.



3\\. Click \\\*\\\*Upload\\\*\\\*. Open Serial Monitor at `115200` baud to verify boot logs and startup buzzer beep.



4\\. On your laptop or phone, connect to the Wi-Fi network `SoilMonitor` (password: `soil1234`).



5\\. Open `http://192.168.4.1/` in a browser to view the live dashboard and control the pump.







\\## Test Commands / Verification



\\- Health \\\& JSON API check:



\&#x20; `curl http://192.168.4.1/data`



\\- Pump control API check:



\&#x20; `curl "http://192.168.4.1/pump?mode=on"`



\&#x20; `curl "http://192.168.4.1/pump?mode=off"`



\&#x20; `curl "http://192.168.4.1/pump?mode=auto"`



\\- Serial verification: Confirm readings print every 2 seconds in Serial Monitor (`115200` baud).





