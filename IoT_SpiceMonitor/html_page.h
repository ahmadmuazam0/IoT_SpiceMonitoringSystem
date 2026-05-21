#pragma once

const char index_html[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html>
<head>

<meta name="viewport" content="width=device-width, initial-scale=1">

<title>Kitchen Spice Monitor</title>

<style>

body{
font-family:Arial;
background:#f5f5f5;
padding:20px;
}

h1{
text-align:center;
}

.container{
display:grid;
grid-template-columns:repeat(auto-fit,minmax(280px,1fr));
gap:15px;
}

.card{
background:white;
padding:15px;
border-radius:12px;
box-shadow:0 2px 8px rgba(0,0,0,0.1);
}

.weight{
font-size:28px;
font-weight:bold;
}

.low{
background:#fff3cd;
padding:6px;
border-radius:6px;
}

.empty{
background:#f8d7da;
padding:6px;
border-radius:6px;
}

.normal{
background:#d4edda;
padding:6px;
border-radius:6px;
}

button{
padding:10px;
border:none;
border-radius:8px;
background:#007bff;
color:white;
margin-top:10px;
cursor:pointer;
}

input{
width:100%;
padding:8px;
margin-top:5px;
margin-bottom:10px;
}

.footer{
text-align:center;
margin-top:30px;
}

</style>
</head>

<body>

<h1>Kitchen Spice Monitor System</h1>

<div class="container" id="containerData"></div>

<div class="footer">
Developed By:<br>
Rana<br>
Ahmad<br>
Muazam
</div>

<script>

let editing = false;

// ==========================================
async function loadData(){

  if(editing) return;

  const response = await fetch('/data');
  const data = await response.json();

  let html='';

  for(let i=0;i<data.length;i++){

    let cls='normal';
    let txt='NORMAL';

    if(data[i].empty){
      cls='empty';
      txt='EMPTY';
    }
    else if(data[i].low){
      cls='low';
      txt='LOW STOCK';
    }

    let lidState =
      data[i].lid ? "OPEN" : "CLOSED";

    html += `
    <div class="card">

    <h2>${data[i].name}</h2>

    <div class="weight">
      ${data[i].weight} g
    </div>

    <div>
      Lid: <b>${lidState}</b>
    </div>

    <div class="${cls}">
      ${txt}
    </div>

    <label>Low Threshold</label>

    <input
      type="number"
      id="low${i}"
      value="${data[i].threshold}"
      onfocus="editing=true"
      onblur="editing=false"
    >

    <label>Empty Threshold</label>

    <input
      type="number"
      id="empty${i}"
      value="${data[i].emptyThreshold}"
      onfocus="editing=true"
      onblur="editing=false"
    >

    <button onclick="saveThreshold(${i})">
      Save
    </button>

    <button onclick="tare(${i})">
      Tare
    </button>

    <button onclick="toggleAlarm(${i})">
      ${data[i].alarmEnabled ? "Disable Alarm" : "Enable Alarm"}
    </button>

    </div>
    `;
  }

  document.getElementById(
    'containerData'
  ).innerHTML = html;
}

// ==========================================
async function tare(id){

  await fetch(`/tare?id=${id}`);

  alert("Tare Completed");
}

async function toggleAlarm(id){

  await fetch(`/toggle?id=${id}`);

  loadData();
}

// ==========================================
async function saveThreshold(id){

  editing = false;

  const low =
    document.getElementById(`low${id}`).value;

  const empty =
    document.getElementById(`empty${id}`).value;

  await fetch(
    `/threshold?id=${id}&value=${low}&empty=${empty}`
  );

  alert("Threshold Saved");

  loadData();
}

// ==========================================
setInterval(loadData,1500);

loadData();

</script>

</body>
</html>

)rawliteral";
