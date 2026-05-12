let ws;

function connectWS() {
  ws = new WebSocket(`ws://${window.location.hostname}/ws`);
  
  ws.onmessage = function(event) {
    const data = JSON.parse(event.data);
    document.getElementById('led1').textContent = data.led1 ? "ON" : "OFF";
    document.getElementById('led1').className = data.led1 ? "status on" : "status off";
    
    document.getElementById('led2').textContent = data.led2 ? "ON" : "OFF";
    document.getElementById('led2').className = data.led2 ? "status on" : "status off";
    
    document.getElementById('temp').textContent = data.temp.toFixed(1);
    document.getElementById('humi').textContent = data.humi.toFixed(1);
  };
}

function control(device, state) {
  fetch(`/led${device}/${state ? 'on' : 'off'}`)
    .then(() => console.log(`LED${device} ${state ? 'ON' : 'OFF'}`));
}

connectWS();