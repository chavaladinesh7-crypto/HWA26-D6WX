#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHT.h"

// --- ESP32 OWN WI-FI NETWORK (ACCESS POINT) ---
// The ESP32 creates this network. Connect your laptop to it, then open the dashboard.
const char* AP_SSID = "SoilMonitor";
const char* AP_PASS = "soil1234";   // at least 8 characters
WebServer server(80);

// The dashboard web page is stored inside the ESP32 and served at http://192.168.4.1/
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Soil Monitor | Smart Agriculture</title>
<style>
:root{--bg:#0b1110;--panel:#121c19;--panel2:#17231f;--line:#263831;--green:#7ee0a1;--green2:#35b875;--muted:#91a69b;--text:#eef7f0;--yellow:#f4c96b;--red:#ff7777}
*{box-sizing:border-box}body{margin:0;background:radial-gradient(circle at 80% 0%,#173329 0,transparent 28%),var(--bg);color:var(--text);font-family:Inter,Segoe UI,Arial,sans-serif}
.app{max-width:1440px;margin:auto;padding:28px}.top{display:flex;align-items:center;justify-content:space-between;gap:16px;margin-bottom:28px}.brand{display:flex;align-items:center;gap:12px}.logo{width:44px;height:44px;border-radius:14px;background:#1c4934;display:grid;place-items:center;font-size:24px}.brand h1{font-size:20px;margin:0;letter-spacing:.2px}.brand p{margin:4px 0 0;color:var(--muted);font-size:12px}.status{display:flex;align-items:center;gap:9px;color:#b7d9c3;background:#14251d;border:1px solid #294c39;padding:10px 14px;border-radius:30px;font-size:12px}.dot{width:8px;height:8px;background:var(--green2);border-radius:50%;box-shadow:0 0 12px var(--green2)}
.hero{display:flex;justify-content:space-between;align-items:flex-end;gap:20px;margin:24px 0}.eyebrow{color:var(--green);font-size:11px;text-transform:uppercase;letter-spacing:2px;font-weight:700}.hero h2{font-size:clamp(26px,4vw,38px);margin:8px 0}.hero p{color:var(--muted);margin:0;font-size:14px}.demo{font-size:11px;color:#d7c18a;border:1px solid #645331;background:#2a2415;border-radius:9px;padding:9px 12px;white-space:nowrap}
.grid{display:grid;grid-template-columns:repeat(4,1fr);gap:15px}.card{background:linear-gradient(145deg,var(--panel2),var(--panel));border:1px solid var(--line);border-radius:17px;padding:18px;min-width:0}.metric-head{display:flex;justify-content:space-between;align-items:center;color:var(--muted);font-size:12px}.metric-icon{width:34px;height:34px;border-radius:11px;background:#203a2c;display:grid;place-items:center;font-size:17px}.metric{font-size:31px;font-weight:700;margin:15px 0 5px;letter-spacing:-1px}.unit{font-size:15px;color:var(--muted);font-weight:500}.sub{font-size:11px;color:var(--muted)}.good{color:var(--green)}.warn{color:var(--yellow)}.bad{color:var(--red)}
.middle{display:grid;grid-template-columns:1.55fr 1fr;gap:15px;margin-top:15px}.card-title{display:flex;align-items:center;justify-content:space-between;margin-bottom:15px}.card-title h3{font-size:15px;margin:0}.card-title span{font-size:11px;color:var(--muted)}.chart-wrap{height:220px;position:relative}.chart-wrap canvas{width:100%;height:100%}.chart-legend{display:flex;gap:18px;color:var(--muted);font-size:11px;margin-top:8px}.legend-dot{display:inline-block;width:7px;height:7px;border-radius:50%;margin-right:6px}
.alert{display:flex;gap:12px;padding:13px;border:1px solid #51442a;background:#282416;border-radius:12px;margin-bottom:10px}.alert .symbol{font-size:18px}.alert strong{display:block;font-size:12px;margin-bottom:4px}.alert p{font-size:11px;color:#c2b998;margin:0;line-height:1.5}.alert.ok{border-color:#294c39;background:#14251d}.alert.ok p{color:#a9c8b4}
.bottom{display:grid;grid-template-columns:1fr 1fr;gap:15px;margin-top:15px}.device-list{display:grid;grid-template-columns:1fr 1fr;gap:10px}.device{display:flex;justify-content:space-between;align-items:center;background:#0e1714;border:1px solid var(--line);border-radius:11px;padding:12px;font-size:12px}.device small{display:block;color:var(--muted);margin-top:4px;font-size:10px}.pill{font-size:10px;padding:5px 8px;border-radius:20px;background:#173b29;color:var(--green)}.pill.off{background:#3b2020;color:#ff9999}
.ai{background:linear-gradient(130deg,#183a2a,#14221d);border-color:#315b41}.ai p{font-size:12px;line-height:1.7;color:#c0d8c8}.ai strong{color:var(--green)}.actions{display:flex;gap:9px;flex-wrap:wrap;margin-top:14px}button{border:0;border-radius:10px;padding:10px 13px;font-weight:700;cursor:pointer;font-size:11px;background:var(--green);color:#0a1a10}button.secondary{background:#25372f;color:#d8e9dd;border:1px solid #385346}
.footer{text-align:center;color:#60766b;font-size:10px;margin:24px 0 4px}
.connect{display:flex;gap:8px;flex-wrap:wrap;align-items:center}.connect input{background:#0e1714;border:1px solid var(--line);color:var(--text);border-radius:10px;padding:10px 12px;font-size:12px;width:210px}
@media(max-width:900px){.grid{grid-template-columns:repeat(2,1fr)}.middle{grid-template-columns:1fr}}
@media(max-width:600px){.app{padding:17px}.top{align-items:flex-start}.hero{align-items:flex-start;flex-direction:column}.grid{gap:10px}.card{padding:14px}.metric{font-size:26px}.bottom{grid-template-columns:1fr}.device-list{grid-template-columns:1fr 1fr}.status{font-size:10px;padding:8px 10px}}
</style>
</head>
<body>
<div class="app">
  <header class="top">
    <div class="brand"><div class="logo">🌱</div><div><h1>Soil Monitor</h1><p>SMART AGRICULTURE MONITOR</p></div></div>
    <div class="status"><span class="dot"></span><span id="connection">Demo mode · ESP32 not connected</span></div>
  </header>
  <section class="hero">
    <div><div class="eyebrow">Soil health overview</div><h2 id="greeting">Good afternoon, Grower.</h2><p>Here’s what’s happening with your soil right now.</p><p id="lastUpdated" style="margin-top:6px;font-size:12px">Last updated: --</p></div>
    <div><div class="demo" id="demoBanner" style="margin-bottom:8px">⚠ SAMPLE DATA — enter the ESP32 IP to go live</div>
    <div class="connect"><input id="espIp" value="192.168.4.1" placeholder="ESP32 IP, e.g. 192.168.4.1" inputmode="decimal"><button onclick="connectESP()">Connect</button><button class="secondary" onclick="disconnectESP()">Demo mode</button></div></div>
  </section>

  <section class="grid">
    <article class="card"><div class="metric-head"><span>Soil moisture</span><span class="metric-icon">💧</span></div><div class="metric" id="moisture">25<span class="unit">%</span></div><div class="sub warn" id="moistureStatus">Needs watering</div></article>
    <article class="card"><div class="metric-head"><span>Temperature</span><span class="metric-icon">🌡️</span></div><div class="metric" id="temperature">30<span class="unit">°C</span></div><div class="sub good" id="tempSub">Air temperature</div></article>
    <article class="card"><div class="metric-head"><span>Light intensity</span><span class="metric-icon">☀️</span></div><div class="metric" id="light">68<span class="unit">%</span></div><div class="sub good" id="lightSub">Light level: moderate</div></article>
    <article class="card"><div class="metric-head"><span>Soil status</span><span class="metric-icon">🌿</span></div><div class="metric" style="font-size:23px" id="plantStatus">Attention</div><div class="sub warn">Based on sample readings</div></article>
  </section>

  <section class="middle">
    <article class="card">
      <div class="card-title"><h3>Sensor activity</h3><span>Recent sample readings</span></div>
      <div class="chart-wrap"><canvas id="chart" aria-label="Sample soil moisture and temperature chart"></canvas></div>
      <div class="chart-legend"><span><i class="legend-dot" style="background:#7ee0a1"></i>Soil moisture</span><span><i class="legend-dot" style="background:#f4c96b"></i>Temperature (scaled)</span></div>
    </article>
    <article class="card">
      <div class="card-title"><h3>Alerts & recommendations</h3><span>Soil care</span></div>
      <div class="alert"><div class="symbol">🚿</div><div><strong>Water may be needed</strong><p>Soil moisture is below the example 35% threshold. Check the soil and water if it feels dry.</p></div></div>
      <div class="alert ok"><div class="symbol">☀️</div><div><strong>Light is looking okay</strong><p>The sample light reading is within a moderate range.</p></div></div>
      <div class="alert ok"><div class="symbol">🌡️</div><div><strong>Temperature recorded</strong><p>Keep monitoring changes throughout the day.</p></div></div>
    </article>
  </section>

  <section class="bottom">
    <article class="card">
      <div class="card-title"><h3>Hardware status</h3><span>Planned ESP32 components</span></div>
      <div class="device-list">
        <div class="device"><div>💧 Soil sensor<small>GPIO 34 · Analog</small></div><span class="pill sensorPill">Planned</span></div>
        <div class="device"><div>🌡️ DHT11<small>GPIO 4 · Digital</small></div><span class="pill sensorPill">Planned</span></div>
        <div class="device"><div>☀️ LDR<small>GPIO 35 · Analog</small></div><span class="pill sensorPill">Planned</span></div>
        <div class="device"><div>🖥️ OLED<small>GPIO 21 / 22 · I²C</small></div><span class="pill sensorPill">Planned</span></div>
        <div class="device"><div>🔔 Buzzer<small>GPIO 5</small></div><span class="pill sensorPill">Planned</span></div>
        <div class="device"><div>📶 Wi-Fi<small>ESP32 connection</small></div><span class="pill off" id="wifiPill">Not connected</span></div>
      </div>
    </article>
    <article class="card ai">
      <div class="eyebrow">Smart insights</div><h3 style="margin:8px 0 0;font-size:19px">AI Soil Assistant</h3>
      <p id="insight">Based on the sample soil moisture reading of 25%, the soil may need water. Verify the soil manually before watering. This is a rule-based demo insight, not a trained AI diagnosis.</p>
      <div class="actions"><button onclick="refreshData()">↻ Refresh demo readings</button><button class="secondary" onclick="showSetup()">How to connect ESP32</button></div>
    </article>
  </section>

  <section class="card" style="margin-top:15px">
    <div class="card-title"><h3>💦 Water pump</h3><span id="pumpMode">Mode: --</span></div>
    <div class="metric" id="pumpState" style="font-size:26px;margin:4px 0 12px">--</div>
    <div class="actions" style="margin-top:0"><button onclick="sendPump('auto')">Auto</button><button class="secondary" onclick="sendPump('on')">Pump ON</button><button class="secondary" onclick="sendPump('off')">Pump OFF</button></div>
    <div class="sub" style="margin-top:10px">Auto turns the pump on when soil is dry and off when it is wet enough.</div>
  </section>
  <footer class="footer">Soil Monitor · Student prototype · Values are simulated until you connect the ESP32.</footer>
</div>
<script>
const canvas=document.getElementById('chart'),ctx=canvas.getContext('2d');
let moisture=25,temp=30,light=68,hum=null;
let mHist=[42,38,35,31,29,27,25],tHist=[27,28.5,29.5,30.5,31,30,30];
let timer=null,live=false,failCount=0;

function drawChart(){
 const rect=canvas.getBoundingClientRect(),dpr=window.devicePixelRatio||1;
 canvas.width=rect.width*dpr;canvas.height=rect.height*dpr;ctx.setTransform(dpr,0,0,dpr,0,0);
 const w=rect.width,h=rect.height,pad=28,n=mHist.length;ctx.clearRect(0,0,w,h);
 ctx.strokeStyle='#293a33';ctx.lineWidth=1;ctx.fillStyle='#82988d';ctx.font='10px Arial';
 for(let i=0;i<5;i++){let y=pad+i*(h-pad*2)/4;ctx.beginPath();ctx.moveTo(pad,y);ctx.lineTo(w-8,y);ctx.stroke();ctx.fillText(100-i*25,2,y+3)}
 const x=i=>pad+i*(w-pad-12)/(n-1),y=v=>pad+(100-v)*(h-pad*2)/100;
 function line(data,color){ctx.beginPath();data.forEach((v,i)=>i?ctx.lineTo(x(i),y(v)):ctx.moveTo(x(i),y(v)));ctx.strokeStyle=color;ctx.lineWidth=2.5;ctx.stroke();data.forEach((v,i)=>{ctx.beginPath();ctx.arc(x(i),y(v),3,0,Math.PI*2);ctx.fillStyle=color;ctx.fill()})}
 line(mHist,'#7ee0a1');line(tHist.map(t=>Math.min(100,t*2)),'#f4c96b');
}

function updateGreeting(){
 const h=new Date().getHours();
 const g=h>=5&&h<12?'Good morning':h>=12&&h<17?'Good afternoon':h>=17&&h<21?'Good evening':'Good night';
 document.getElementById('greeting').textContent=g+', Grower.';
}

function render(){
 updateGreeting();
 document.getElementById('lastUpdated').textContent=(live?'Last updated: ':'Sample data refreshed: ')+new Date().toLocaleTimeString([],{hour:'2-digit',minute:'2-digit',second:'2-digit'});
 document.getElementById('moisture').innerHTML=moisture+'<span class="unit">%</span>';
 document.getElementById('temperature').innerHTML=temp+'<span class="unit">°C</span>';
 document.getElementById('light').innerHTML=light+'<span class="unit">%</span>';
 document.getElementById('tempSub').textContent=hum!==null?`Air temperature · Humidity ${hum}%`:'Air temperature';
 document.getElementById('lightSub').textContent=light<30?'Light level: low':light<75?'Light level: moderate':'Light level: bright';
 const dry=moisture<35,tag=live?'live':'sample';
 document.getElementById('moistureStatus').textContent=dry?'Needs watering':'Moisture looks okay';
 document.getElementById('moistureStatus').className='sub '+(dry?'warn':'good');
 document.getElementById('plantStatus').textContent=dry?'Attention':'Looking good';
 document.getElementById('insight').textContent=dry?`The ${tag} soil moisture reading is ${moisture}%. The soil may need water. Check the soil manually before watering.`:`The ${tag} soil moisture reading is ${moisture}%. It is above the 35% threshold. Continue monitoring the soil.`;
 drawChart();
}
function pushHist(){mHist.push(moisture);mHist.shift();tHist.push(temp);tHist.shift();}

function setStatus(connected,text){
 document.getElementById('connection').textContent=text;
 const p=document.getElementById('wifiPill');p.textContent=connected?'Connected':'Not connected';p.className='pill'+(connected?'':' off');
 document.querySelectorAll('.sensorPill').forEach(e=>e.textContent=connected?'Live':'Planned');
 const b=document.getElementById('demoBanner');
 b.textContent=connected?'● LIVE DATA from ESP32':'⚠ SAMPLE DATA — enter the ESP32 IP to go live';
}

async function poll(){
 const ip=document.getElementById('espIp').value.trim();
 const ctrl=new AbortController(),t=setTimeout(()=>ctrl.abort(),3000);
 try{
  const r=await fetch('http://'+ip+'/data',{signal:ctrl.signal});
  const d=await r.json();
  moisture=d.soil;if(typeof d.light==='number')light=d.light;
  if(typeof d.temp==='number')temp=d.temp;
  hum=typeof d.hum==='number'?d.hum:hum;
  if(typeof d.pump==='number')updatePumpCard(d.pump,d.mode);
  failCount=0;pushHist();render();setStatus(true,'Live · ESP32 at '+ip);
 }catch(e){
  failCount++;
  if(failCount>=2)setStatus(false,'ESP32 not reachable at '+ip);
 }finally{clearTimeout(t)}
}

function updatePumpCard(on,mode){
 const s=document.getElementById('pumpState');
 s.textContent=on?'Pump is ON':'Pump is OFF';
 s.className='metric '+(on?'good':'');
 document.getElementById('pumpMode').textContent='Mode: '+mode;
}
async function sendPump(mode){
 if(!live){alert('Connect to the ESP32 first.');return;}
 const ip=document.getElementById('espIp').value.trim();
 try{await fetch('http://'+ip+'/pump?mode='+mode);poll();}catch(e){}
}

function connectESP(){
 const ip=document.getElementById('espIp').value.trim();
 if(!ip){alert('Type the IP address shown on the ESP32 OLED / Serial Monitor first.');return;}
 try{localStorage.setItem('espIp2',ip)}catch(e){}
 live=true;failCount=0;clearInterval(timer);
 mHist=[moisture,moisture,moisture,moisture,moisture,moisture,moisture];
 tHist=[temp,temp,temp,temp,temp,temp,temp];
 poll();timer=setInterval(poll,2500);
}
function disconnectESP(){
 live=false;clearInterval(timer);setStatus(false,'Demo mode · ESP32 not connected');render();
}

function refreshData(){
 if(live){poll();return;}
 moisture=Math.max(10,Math.min(80,Math.round(moisture+(Math.random()*14-7))));
 temp=Math.max(22,Math.min(38,Math.round((temp+(Math.random()*2-1))*10)/10));
 light=Math.max(15,Math.min(95,Math.round(light+(Math.random()*16-8))));
 pushHist();render();
}
function showSetup(){alert('1) Upload the ESP32 code.\n2) On this device, connect to the Wi-Fi network SoilMonitor (password soil1234).\n3) Keep the address 192.168.4.1 above and press Connect.');}

updateGreeting();
window.addEventListener('resize',drawChart);
try{const saved=localStorage.getItem('espIp2');if(saved)document.getElementById('espIp').value=saved}catch(e){}
drawChart();
if(location.protocol.indexOf('http')===0&&location.host){
 document.getElementById('espIp').value=location.host;
 document.querySelector('.connect').style.display='none';
 connectESP();
}
</script>
</body>
</html>
)rawliteral";


// --- OLED DISPLAY SETTINGS ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64  // Change to 32 if you have the smaller 128x32 OLED screen version
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// --- PIN DEFINITIONS ---
#define SOIL_PIN    34  // Soil Sensor Analog Out (AO) connected to GPIO 34
#define LDR_PIN     35  // LDR + resistor middle joint (only used if USE_LDR is true)
#define DHTPIN      4   // DHT11 Sensor Data connected to GPIO 4
#define BUZZER_PIN  5   // Buzzer positive/signal wire connected to GPIO 5

#define RELAY_PIN   26  // Relay module IN pin connected to GPIO 26 (controls the water pump)

#define USE_LDR false   // set to true if the LDR is wired to GPIO 35

// Most 1-channel relay modules switch ON when the pin goes LOW. Set to false if yours is the opposite.
#define RELAY_ACTIVE_LOW true

#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// --- CALIBRATION DATA (Update these based on your dry/wet tests) ---
const int AirValue = 3500;   // Sensor reading in dry air
const int WaterValue = 1200; // Sensor reading submerged in water

// --- LATEST READINGS (shared with the web server) ---
int moisturePercent = 0;
int lightPercent = -1;       // -1 means "no LDR"
float temp = 0.0;
float humidity = 0.0;

const int ALARM_PERCENT = 35;   // buzzer + dashboard both treat soil below this as dry

unsigned long lastRead = 0;
unsigned long lastBeep = 0;

// --- PUMP CONTROL SETTINGS ---
const int PUMP_ON_PERCENT  = 35;                      // AUTO: pump turns ON below this soil %
const int PUMP_OFF_PERCENT = 50;                      // AUTO: pump turns OFF at or above this soil %
const unsigned long PUMP_MAX_RUN_MS = 5UL * 60UL * 1000UL;  // safety: stop after 5 minutes of running

enum PumpMode { PUMP_AUTO, PUMP_FORCE_ON, PUMP_FORCE_OFF };
PumpMode pumpMode = PUMP_AUTO;
bool pumpOn = false;
bool pumpLocked = false;          // set when the safety timer stopped the pump; cleared when soil is wet
unsigned long pumpStart = 0;

void driveRelay(bool on) {
  bool level = RELAY_ACTIVE_LOW ? !on : on;
  digitalWrite(RELAY_PIN, level ? HIGH : LOW);
}

void setPump(bool on) {
  if (on && !pumpOn) pumpStart = millis();
  pumpOn = on;
  driveRelay(on);
}

const char* pumpModeName() {
  if (pumpMode == PUMP_FORCE_ON) return "on";
  if (pumpMode == PUMP_FORCE_OFF) return "off";
  return "auto";
}

// Decides whether the pump should run (called after every sensor reading)
void updatePump() {
  if (pumpMode == PUMP_FORCE_ON) {
    pumpLocked = false;
    setPump(true);
    if (millis() - pumpStart >= PUMP_MAX_RUN_MS) {   // safety stop, then hand back to AUTO
      setPump(false);
      pumpMode = PUMP_AUTO;
      pumpLocked = true;
    }
  } else if (pumpMode == PUMP_FORCE_OFF) {
    pumpLocked = false;
    setPump(false);
  } else {  // AUTO
    if (moisturePercent >= PUMP_OFF_PERCENT) pumpLocked = false;
    if (pumpOn) {
      if (moisturePercent >= PUMP_OFF_PERCENT) {
        setPump(false);
      } else if (millis() - pumpStart >= PUMP_MAX_RUN_MS) {
        setPump(false);
        pumpLocked = true;
      }
    } else if (moisturePercent < PUMP_ON_PERCENT && !pumpLocked) {
      setPump(true);
    }
  }
}

// Sends the dashboard page to the phone / laptop
void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);
}

// Sends the readings as JSON to the dashboard
void handleData() {
  String json = "{";
  json += "\"soil\":" + String(moisturePercent);
  json += ",\"light\":" + (lightPercent < 0 ? String("null") : String(lightPercent));
  json += ",\"temp\":" + String(temp, 1);
  json += ",\"hum\":" + String(humidity, 0);
  json += ",\"pump\":" + String(pumpOn ? 1 : 0);
  json += ",\"mode\":\"" + String(pumpModeName()) + "\"";
  json += "}";
  server.sendHeader("Access-Control-Allow-Origin", "*");  // lets the dashboard page read this
  server.send(200, "application/json", json);
}

// Pump control from the dashboard: /pump?mode=auto, /pump?mode=on or /pump?mode=off
void handlePump() {
  String m = server.arg("mode");
  if (m == "on") {
    pumpMode = PUMP_FORCE_ON;
  } else if (m == "off") {
    pumpMode = PUMP_FORCE_OFF;
  } else if (m == "auto") {
    pumpMode = PUMP_AUTO;
    pumpLocked = false;
  }
  updatePump();
  String json = "{\"pump\":" + String(pumpOn ? 1 : 0) + ",\"mode\":\"" + String(pumpModeName()) + "\"}";
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", json);
}

void readSensors() {
  // 1. Read Soil Moisture
  int soilRaw = analogRead(SOIL_PIN);
  moisturePercent = map(soilRaw, AirValue, WaterValue, 0, 100);
  moisturePercent = constrain(moisturePercent, 0, 100);

  // 2. Read light (optional)
  if (USE_LDR) {
    lightPercent = map(analogRead(LDR_PIN), 0, 4095, 0, 100);
  }

  // 3. Read Temperature and Humidity from DHT11 (keep last good value if a read fails)
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t)) temp = t;
  if (!isnan(h)) humidity = h;

  // 4. Print values to Serial Monitor for debugging
  Serial.print("Moisture: "); Serial.print(moisturePercent);
  Serial.print("% | Temp: "); Serial.print(temp);
  Serial.print(" C | Hum: "); Serial.print(humidity);
  Serial.print("% | Pump: "); Serial.print(pumpOn ? "ON" : "OFF");
  Serial.print(" ("); Serial.print(pumpModeName()); Serial.println(")");
}

void updateDisplay() {
  display.clearDisplay();

  // Header Title
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(F("=== SOIL MONITOR ==="));

  // Temperature Line
  display.setCursor(0, 14);
  display.print(F("Temp: "));
  display.print(temp, 1);
  display.print((char)247); // Degree symbol
  display.print(F("C"));

  // Soil Moisture Line
  display.setCursor(0, 26);
  display.print(F("Soil: "));
  display.print(moisturePercent);
  display.print(F("%"));
  display.print(F(" Pump:"));
  display.print(pumpOn ? F("ON") : F("OFF"));

  // Air Humidity Line
  display.setCursor(0, 38);
  display.print(F("Air Hum: "));
  display.print(humidity, 1);
  display.print(F("%"));

  // Network line
  display.setCursor(0, 52);
  display.print(F("192.168.4.1 "));
  display.print(WiFi.softAPgetStationNum());
  display.print(F(" dev"));

  display.display(); // Push buffer to physical display screen
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  driveRelay(false);               // pump stays OFF at power-up
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  dht.begin();

  // Startup test beep: you should hear this once when the ESP32 powers on
  digitalWrite(BUZZER_PIN, HIGH); delay(500);
  digitalWrite(BUZZER_PIN, LOW);

  // Initialize OLED display (I2C address 0x3C)
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("Soil Monitor Ready!"));
  display.println(F("Starting WiFi..."));
  display.display();

  // Start the ESP32's own Wi-Fi network
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  Serial.print("Wi-Fi network: "); Serial.println(AP_SSID);
  Serial.print("Password: "); Serial.println(AP_PASS);
  Serial.print("Dashboard address: "); Serial.println(WiFi.softAPIP());  // 192.168.4.1

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.on("/pump", handlePump);
  server.begin();

  readSensors();
  updateDisplay();
  delay(1000);
}

void loop() {
  server.handleClient();   // answers requests from the dashboard

  // Read sensors and refresh the screen every 2 seconds
  if (millis() - lastRead >= 2000) {
    lastRead = millis();
    readSensors();
    updatePump();
    updateDisplay();
  }

  // Buzzer alert: 3 longer beeps when soil is dry, repeated every 10 seconds
  if (moisturePercent < ALARM_PERCENT && millis() - lastBeep > 10000) {
    lastBeep = millis();
    for (int i = 0; i < 3; i++) {
      digitalWrite(BUZZER_PIN, HIGH); delay(300);
      digitalWrite(BUZZER_PIN, LOW);  delay(200);
    }
  }
}