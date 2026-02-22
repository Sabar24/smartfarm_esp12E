#ifndef INDEX_H
#define INDEX_H

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Smart Irigasi</title>

<style>
body {
  margin: 0;
  font-family: 'Segoe UI', sans-serif;
  background: linear-gradient(135deg, #1e3c72, #2a5298);
  color: white;
  display: flex;
  justify-content: center;
  align-items: center;
  height: 100vh;
}

.container {
  background: rgba(255,255,255,0.1);
  backdrop-filter: blur(15px);
  padding: 25px;
  border-radius: 20px;
  width: 90%;
  max-width: 380px;
  box-shadow: 0 10px 25px rgba(0,0,0,0.3);
  text-align: center;
}

h2 {
  margin-bottom: 15px;
}

.status-box {
  background: rgba(255,255,255,0.15);
  padding: 15px;
  border-radius: 15px;
  margin-bottom: 15px;
}

.status {
  font-size: 20px;
  font-weight: bold;
}

.on { color: #00ff88; }
.off { color: #ff4c4c; }

button {
  width: 100%;
  padding: 12px;
  margin-top: 10px;
  border: none;
  border-radius: 12px;
  font-size: 16px;
  cursor: pointer;
  transition: 0.2s;
}

.btn-on { background: #00c853; color: white; }
.btn-off { background: #d50000; color: white; }
.btn-save { background: #2962ff; color: white; }

button:hover {
  opacity: 0.8;
  transform: scale(1.02);
}

input {
  width: 90%;
  padding: 8px;
  margin-top: 5px;
  border-radius: 8px;
  border: none;
  text-align: center;
}

.section-title {
  margin-top: 20px;
  font-size: 14px;
  opacity: 0.8;
}
</style>
</head>

<body>

<div class="container">
  <h2>Smart Irigasi </h2>

  <div class="status-box">
    <div>Kelembapan</div>
    <div class="status" id="moisture">0</div>
    <div>Status Relay</div>
    <div class="status off" id="relay">OFF</div>
  </div>

  <button class="btn-on" onclick="manualOn()">Manual ON</button>
  <button class="btn-off" onclick="manualOff()">Manual OFF</button>

  <div class="section-title">Pengaturan</div>

  Durasi (max 3 detik)
  <input type="number" id="durasi" min="1" max="3">

  Interval (jam)
  <input type="number" id="interval">

  <button class="btn-save" onclick="setConfig()">Simpan</button>
</div>

<script>
function updateStatus(){
  fetch("/status")
  .then(res => res.text())
  .then(data => {
    let parts = data.split(",");
    let relay = document.getElementById("relay");
    relay.innerText = parts[0];
    relay.className = "status " + (parts[0] === "ON" ? "on" : "off");
    document.getElementById("moisture").innerText = parts[1];
  });
}

function manualOn(){
  fetch("/manualon");
}

function manualOff(){
  fetch("/manualoff");
}

function setConfig(){
  let d = document.getElementById("durasi").value;
  let i = document.getElementById("interval").value;
  fetch("/set?durasi=" + d + "&interval=" + i);
}

setInterval(updateStatus, 2000);
updateStatus();
</script>

</body>
</html>
)rawliteral";

#endif
