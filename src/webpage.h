#ifndef WEBPAGE_H
#define WEBPAGE_H

const char webpage_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>Ball & Beam PID</title>
<script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
</head>

<body>
<h2>Ball & Beam Control</h2>

<label>Setpoint (cm)</label>
<input type="range" min="0" max="40" value="20"
       oninput="sendSP(this.value)">
<span id="spval">20</span>

<canvas id="chart" width="400" height="200"></canvas>

<script>
let ws = new WebSocket('ws://' + location.hostname + ':81/');
let t = 0;

function sendSP(val){
  document.getElementById("spval").innerHTML = val;
  ws.send(val);
}

let chart = new Chart(document.getElementById('chart'),{
  type:'line',
  data:{
    labels:[],
    datasets:[
      {label:'Position', borderColor:'blue', data:[]},
      {label:'Setpoint', borderColor:'red', data:[]}
    ]
  }
});

ws.onmessage = function(evt){
  let pos = parseFloat(evt.data);
  chart.data.labels.push(t++);
  chart.data.datasets[0].data.push(pos);
  chart.data.datasets[1].data.push(document.getElementById("spval").innerHTML);
  if(chart.data.labels.length > 150){
    chart.data.labels.shift();
    chart.data.datasets[0].data.shift();
    chart.data.datasets[1].data.shift();
  }
  chart.update();
};
</script>
</body>
</html>
)rawliteral";

#endif