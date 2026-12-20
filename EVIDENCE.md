\# Evidence Map (`HWA26-D6WX`)



| Requirement | Description | Code Location | Test / Verification | Screenshot | Video Timestamp |

| :--- | :--- | :--- | :--- | :--- | :--- |

| R1 | Live sensor reading (Soil, Temp, Humidity, optional LDR) | `readSensors()` | Serial output at `115200` baud \& `curl http://192.168.4.1/data` | `screenshots/r1\_sensors.png` | `00:XX` |

| R2 | OLED local display (128x64 I2C `0x3C`) | `updateDisplay()` | Visual check on OLED showing Temp, Soil %, Pump, Air Hum, IP | `screenshots/r2\_oled.png` | `01:XX` |

| R3 | ESP32 Wi-Fi AP \& live web dashboard | `handleRoot()`, `handleData()`, `INDEX\_HTML` | Connect to `SoilMonitor`, open `http://192.168.4.1/` | `screenshots/r3\_dashboard.png` | `02:XX` |

| R4 | Automated \& manual water pump control with safety timer | `updatePump()`, `handlePump()`, `setPump()` | Test `/pump?mode=auto`, `on`, `off`; confirm relay switches | `screenshots/r4\_pump.png` | `03:XX` |

| R5 | Dry-soil buzzer alert | `loop()` buzzer block (`ALARM\_PERCENT = 35`) | Lower soil moisture below 35%, verify 3 beeps every 10 s | `screenshots/r5\_buzzer.png` | `04:XX` |

| NFR | Reliability, safety shutoff \& CORS-enabled JSON API | `PUMP\_MAX\_RUN\_MS`, `isnan()` DHT fallback, `Access-Control-Allow-Origin` | Confirm NaN reads retain last good value; 5-min max run | `screenshots/nfr\_api.png` | `04:XX` |

