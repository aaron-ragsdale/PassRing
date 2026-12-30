#pragma once
static const char DASHBOARD[] PROGMEM = R"PRHTML(<!doctype html>
<html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>PassRing · OpenSportSense</title>
<style>
*{box-sizing:border-box}body{margin:0;background:#eff4f2;color:#122f32;font:16px system-ui,sans-serif}main{max-width:1000px;margin:auto;padding:26px 20px 50px}header,nav,.row{display:flex;align-items:center;justify-content:space-between;gap:10px;flex-wrap:wrap}header{margin-bottom:28px}strong{letter-spacing:-.6px;font-size:20px}strong i{display:inline-block;border:5px solid #009377;width:22px;height:22px;clip-path:polygon(30% 0,70% 0,100% 30%,100% 70%,70% 100%,30% 100%,0 70%,0 30%);margin-right:9px;vertical-align:-4px;background:#009377;box-shadow:inset 0 0 0 6px #eff4f2}#badge{background:#dce8e6;padding:7px 14px;border-radius:22px;font-size:14px}h1{font-size:clamp(34px,6vw,54px);margin:0 0 5px;letter-spacing:-2px}button{font:inherit;font-weight:650;font-size:15px;color:#123f41;background:white;border:1px solid #becfcc;border-radius:12px;min-height:46px;padding:10px 17px;cursor:pointer}button:hover{border-color:#068974}button:disabled{opacity:.45;cursor:default}button.active,#go{background:#007965;color:white;border-color:transparent}#hint{min-height:45px;font-size:15px;color:#3c595a;line-height:1.5;margin:14px 0 8px}.grid{display:grid;grid-template-columns:1fr 1fr;gap:16px}section{background:white;border-radius:22px;padding:24px;box-shadow:0 4px 10px #163d3608}section:first-child{background:#103739;color:white;display:flex;flex-direction:column;justify-content:space-between}.eyebrow{letter-spacing:2px;font-size:12px;font-weight:750}#phase{color:#92f4cc}#score{font-size:clamp(82px,13vw,134px);line-height:1.15;letter-spacing:-4px;font-weight:700}.metrics{display:flex;gap:30px;margin:16px 0 26px}.metrics span{display:block;color:#b1ceca;font-size:14px;margin-bottom:4px}.metrics b{font-size:28px;font-variant-numeric:tabular-nums}#go{background:#99f4c0;color:#0b4030;flex:1}#clear{background:transparent;color:white}#try{width:100%;margin-top:12px}svg{width:100%;height:232px;display:block}svg text{font:600 10px system-ui;fill:#365354}line{stroke:#99aead;stroke-width:4;stroke-linecap:round}line.good{stroke:#00836a}line.bad{stroke:#d86523;stroke-dasharray:6 7}#detail{font-size:14px;min-height:42px;line-height:1.5}small{color:#56716e}details{padding:18px 0;line-height:1.6}summary{cursor:pointer;font-weight:650}#last{margin:18px 0 0;font-size:14px;color:#496562}nav{justify-content:start}nav button{flex:1;white-space:nowrap}button:focus-visible{outline:3px solid #fca753} @media(max-width:740px){.grid{grid-template-columns:1fr}main{padding:16px 14px}header{margin-bottom:14px}nav{width:100%}nav button{padding:9px 5px}section{padding:18px}.metrics{margin:6px 0 16px}.row{gap:6px}#hint{min-height:0;margin-bottom:16px}}
#hit{margin-top:8px;width:100%;background:#ffe8d4;color:#8d3613}#hits{color:#b34716}#imu{font-size:14px}
#compare{margin:18px 0;display:block}#compare[hidden]{display:none}
#compare .row{font-size:15px}.channels{display:grid;grid-template-columns:repeat(auto-fit,minmax(112px,1fr));gap:10px;margin:18px 0}
.channels div{background:#f0f6f4;border-radius:12px;padding:12px}.channels b{display:block;font-size:22px}
.channels progress{display:block;width:100%;height:10px;margin:9px 0;accent-color:#00886e}
#compare p{font-size:14px;margin:7px 0}#compare small{font-size:12px}
#flight{margin-top:16px}#flight input{font:inherit;width:100px;border-radius:9px;border:1px solid #9cbcba;padding:10px;background:#f5faf8;color:inherit}
#flight label{font-size:14px}#velocity{font-size:clamp(24px,5vw,36px);display:block;margin:10px 0 3px;color:#006a58;font-variant-numeric:tabular-nums}
#flight small{display:block;line-height:1.5}#flight p{font-size:14px;margin-bottom:0}
</style>
<main>
<header><strong><i></i>OpenSportSense</strong><span id="badge">Offline</span></header>
<div class="row"><h1>PassRing</h1><nav><button id="wifi">Ring Wi-Fi</button><button id="ble">Connect BLE</button><button id="demo">Try demo</button></nav></div>
<div id="hint" role="status">Connect to your ring, or try a simulated session.</div>
<div class="grid">
<section>
<div class="row"><span class="eyebrow">PASSES</span><b id="phase">Disconnected</b></div>
<div id="score">0</div>
<div class="metrics"><div><span>Session</span><b id="clock">00:00</b></div><div><span>Passes / min</span><b id="rate">0</b></div></div>
<div class="metrics"><div><span>Rim misses (est.)</span><b id="hits">0</b></div><div><span>Peak impact</span><b id="peak">—</b></div></div>
<p id="imu">IMU offline</p>
<div><div class="row"><button id="go" disabled>Start</button><button id="clear" disabled>Reset</button></div><button hidden id="try">Simulate a pass</button><button hidden id="hit">Simulate a rim miss</button></div>
</section>
<section>
<div class="row"><span class="eyebrow">BEAM CHECK</span><small id="scan">6 channels</small></div>
<svg viewBox="0 0 300 235" role="img" aria-label="Three horizontal and three vertical infrared beams">
<path d="M110 25H190L242 77V157L190 209H110L58 157V77Z" stroke="#183e43" stroke-width="9" fill="#f0f7f5"/>
<line x1="62" x2="238" y1="80" y2="80"/><line x1="62" x2="238" y1="117" y2="117"/><line x1="62" x2="238" y1="154" y2="154"/>
<line y1="29" y2="205" x1="187" x2="187"/><line y1="29" y2="205" x1="150" x2="150"/><line y1="29" y2="205" x1="113" x2="113"/>
<text x="10" y="83">Top</text><text x="10" y="120">Mid V</text><text x="10" y="157">Bottom</text>
<text x="113" y="13" text-anchor="middle">Left</text><text x="150" y="13" text-anchor="middle">Mid H</text><text x="187" y="13" text-anchor="middle">Right</text>
</svg>
<div id="detail">Waiting for sensor data.</div>
</section></div>
<section id="flight">
<div class="row"><span class="eyebrow">LAST PASS · ESTIMATED SPEED</span><label>Beam spacing <input id="spacing" type="number" inputmode="decimal" step="any" min="0" placeholder="Set gap" aria-describedby="gapHelp"> mm</label></div>
<b id="velocity">—</b><small id="timing">Enter your beam spacing to enable speed.</small>
<p id="gapHelp">Measure the perpendicular gap between the front and back IR beams. Leave blank for a single layer. Saved separately for each site in this browser.</p>
</section>
<p id="last">No passes recorded.</p>
<section id="compare" hidden>
<div class="row"><span class="eyebrow">IMPACT CHECK</span><strong id="split"></strong></div>
<p id="tripped"></p>
<div class="channels"><div>Top<progress id="bar0" max="2048" value="0"></progress><b id="pk0">0</b><small>J19 · peak</small></div><div>Bottom<progress id="bar1" max="2048" value="0"></progress><b id="pk1">0</b><small>J20 · peak</small></div><div>Right<progress id="bar2" max="2048" value="0"></progress><b id="pk2">0</b><small>J21 · peak</small></div><div>Left<progress id="bar3" max="2048" value="0"></progress><b id="pk3">0</b><small>J22 · peak</small></div></div>
<p>Bars show recent movement. Peaks are ADC counts above or below rest. Reset between throws to compare strikes.</p>
<p>One strike can trigger several discs. The channels show vibration, not an exact hit location. The score merges overlapping detections.</p>
</section>
<details><summary>How to connect</summary>
<p><b>Wi-Fi</b> · Join PassRing-XXXX using the password from Serial Monitor (115200 baud). Open http://192.168.4.1 on that network. Stay connected even without internet.</p>
<p><b>Bluetooth</b> · Open the hosted page via HTTPS or localhost in a Web Bluetooth browser. Choose Connect BLE and select your ring.</p>
<p>With the ESP32 already running, hold BOOT for two seconds and release to switch modes and restart. Tap BOOT to enable a five-minute scan window. Keep the ring clear until Start is available. Tapping again stops scanning. Re-arming starts a new session.</p>
</details></main>
<script>
const $=id=>document.getElementById(id),service='bae10001-e682-4fec-87c2-0ae54bcfb102';
const labels=['Top','Mid V','Bottom','Right','Mid H','Left'];
const names=m=>labels.filter((_,i)=>m&(1<<i)).join(', ');
const time=ms=>[Math.floor(ms/60000),Math.floor(ms/1000)%60].map(x=>String(x).padStart(2,'0')).join(':');
let epoch=0,mode='',device,ctrl,timer,seen=0,phase=-1,sim,busy=false;
function hint(s){$('hint').textContent=s}
let eventCount=0,eventAt=0,flight=null;
const gapKey='passring.frontBackMM';
try{$('spacing').value=localStorage.getItem(gapKey)||''}catch{}
function drawSpeed(){
 const mm=Number($('spacing').value),note=$('timing');
 $('velocity').textContent='—';
 if(!Number.isFinite(mm)||mm<=0){note.textContent='Set a positive beam spacing in millimeters to enable speed.';return}
 if(!eventCount){note.textContent='Waiting for a pass through both layers.';return}
 if(!flight || flight.n!==eventCount || flight.at!==eventAt){note.textContent='No timing for this pass yet.';return}
 const {q,us,err}=flight;
 if(q!==1||!us||us<=2*err){
   note.textContent=({2:'Only one beam layer detected.',3:'Inconsistent beam timing.',4:'Transit too short for the current scan rate.'})[q]||'Timing unavailable.';
   return
 }
 const v=mm*1000/us;
 $('velocity').textContent=(mode==='demo'?'Demo · ':'≈ ')+(v*2.23693629).toFixed(1)+' mph · '+v.toFixed(1)+' m/s';
 note.textContent='Transit '+(us/1000).toFixed(1)+' ms · Scan timing alone allows '+(mm*1000/(us+err)).toFixed(1)+'–'+(mm*1000/(us-err)).toFixed(1)+' m/s. Assumes a straight pass.';
}
$('spacing').oninput=()=>{
 const x=Number($('spacing').value);
 try{if(x>0&&Number.isFinite(x))localStorage.setItem(gapKey,String(x));else localStorage.removeItem(gapKey)}catch{}
 drawSpeed()
};
drawSpeed();
function render(p=-1,mask=0,last=0,count=0,ms=0,at=0,us=0,hits=0,online=false,peak=0){
 $('hits').textContent=hits;
 $('peak').textContent=online?peak.toFixed(1)+' g':'—';
 $('imu').textContent=p<0?'IMU offline':mode==='demo'?'Simulated IMU · Only impacts register as misses.':online?'IMU connected · Only impacts can register as misses.':'IMU offline';
 eventCount=count;eventAt=at;if(!count)flight=null;drawSpeed();
 phase=p;seen=Date.now();
 $('score').textContent=count;$('clock').textContent=time(ms);$('rate').textContent=ms>=1000?(count*60000/ms).toFixed(1):'0';
 $('phase').textContent=['Disarmed','Aligning','Ready','Counting','Held','Paused','Sensor fault'][p]||'Disconnected';
 $('go').disabled=![2,3,4,5].includes(p);$('go').textContent=p===5?'Resume':p===3||p===4?'Pause':'Start';
 $('clear').disabled=p<=0||p===6;$('try').hidden=mode!=='demo';$('try').disabled=p!==3||!!mask;
 $('hit').hidden=$('try').hidden;$('hit').disabled=$('try').disabled;
 const active=p>0&&p<6;
 document.querySelectorAll('line').forEach((l,i)=>l.setAttribute('class',!active?'':mask&(1<<i)?'bad':'good'));
 $('scan').textContent=active&&us?(us/1000).toFixed(1)+' ms / scan':'6 channels';
 $('detail').textContent=p<0?'Waiting for sensor data.':p===0?'Tap BOOT on the powered board to arm.':p===6?'Output error. Check board configuration and restart.':mask?'Blocked or missing: '+names(mask):p===1?'Keep the ring clear for half a second.':'All six beams clear.';
 $('last').textContent=count?'Last pass at '+time(at)+' · '+names(last):'No passes recorded.';
}
const sides=['Top','Bottom','Right','Left'];
function showDiscs(valid,last,imu,discs,peaks,recent,enabled){
 $('compare').hidden=false;
 $('split').textContent='IMU '+imu+' · Piezo '+discs;
 $('tripped').textContent=last?'Last triggered discs · '+sides.filter((_,i)=>last&(1<<i)).join(', '):'No disc triggers yet.';
 for(let i=0;i<4;i++){
   $('bar'+i).value=recent[i];
   $('pk'+i).textContent=(valid&(1<<i))?peaks[i]:(enabled&(1<<i))?'Check':'Off';
 }
}
function decode(v){
 if(v.byteLength===60){
   decode(new DataView(v.buffer,v.byteOffset,40));
   return decode(new DataView(v.buffer,v.byteOffset+40,20));
 }
 if(v.byteLength===20&&v.getUint8(0)===209){
   flight={q:v.getUint8(1),n:v.getUint32(4,true),at:v.getUint32(8,true),us:v.getUint32(12,true),err:v.getUint32(16,true)};
   drawSpeed();return
 }
 if(v.byteLength===40){
   decode(new DataView(v.buffer,v.byteOffset,20));
   return decode(new DataView(v.buffer,v.byteOffset+20,20));
 }
 if(v.byteLength===20 && v.getUint8(0)===195){
   const a=[0,1,2,3];
   return showDiscs(v.getUint8(1),v.getUint8(2),v.getUint16(4,true),v.getUint16(6,true),
     a.map(i=>v.getUint16(8+2*i,true)),a.map(i=>16*v.getUint8(16+i)),v.getUint8(3));
 }
 const b=v.byteLength===20&&v.getUint8(0)===2;
 if((!b&&(v.byteLength!==18||v.getUint8(0)!==1))||v.getUint8(1)>6)throw Error('Incompatible firmware');
 render(v.getUint8(1),v.getUint8(2)&63,v.getUint8(3),...[4,8,12].map(i=>v.getUint32(i,true)),b?v.getUint8(16)*100:v.getUint16(16,true),
   b?v.getUint16(18,true):0,b&&!!(v.getUint8(2)&128),b?v.getUint8(17)/10:0);
}
function select(m=''){
 $('compare').hidden=true;epoch++;clearTimeout(timer);busy=false;mode=m;ctrl=null;
 if(device?.gatt.connected)device.gatt.disconnect();device=null;
 for(const k of ['demo','ble','wifi'])$(k).classList.toggle('active',m===k);
 $('ble').textContent=m==='ble'?'Disconnect':'Connect BLE';
 $('badge').textContent=m?'Connecting':'Offline';render();return epoch
}
function fail(e){select();hint(e.message||String(e))}
function wifi(){
 const id=select('wifi');hint('Looking for the local PassRing server…');
 async function poll(){
  try{
   const r=await fetch('/state',{cache:'no-store',signal:AbortSignal.timeout(2400)});
   if(!r.ok)throw Error();const v=new DataView(await r.arrayBuffer());if(id!==epoch)return;
   decode(v);$('badge').textContent='Wi-Fi · Live';hint('Connected directly to PassRing. Tap BOOT to arm or disarm.');
   timer=setTimeout(poll,130)
  }catch(e){if(id===epoch)fail(Error('Join the ring network and open http://192.168.4.1 there. This page cannot reach the ring.'))}
 }poll()
}
async function ble(){
 if(mode==='ble'){select();hint('Disconnected.');return}
 const id=select('ble');
 if(!isSecureContext||!navigator.bluetooth)return fail(Error('BLE needs Chrome with Web Bluetooth on HTTPS or localhost. On iPad use Ring Wi-Fi.'));
 hint('Choose your PassRing in the Bluetooth picker.');
 try{
  const d=await navigator.bluetooth.requestDevice({filters:[{services:[service]}]});if(id!==epoch)return;
  device=d;d.addEventListener('gattserverdisconnected',()=>{if(id===epoch)fail(Error('Bluetooth disconnected. Select Connect BLE to rejoin.'))});
  const g=await d.gatt.connect();if(id!==epoch){g.disconnect();return}
  const s=await g.getPrimaryService(service),st=await s.getCharacteristic(service.replace('0001','0002')),control=await s.getCharacteristic(service.replace('0001','0003'));
  if(id!==epoch)return;ctrl=control;
  st.addEventListener('characteristicvaluechanged',e=>{if(id===epoch)try{decode(e.target.value)}catch(err){fail(err)}});
  await st.startNotifications();if(id!==epoch)return;
  $('badge').textContent='BLE · Live';hint('Connected to '+(d.name||'PassRing')+'. Tap BOOT to arm or disarm.');seen=Date.now()
 }catch(e){if(id===epoch)fail(e)}
}
setInterval(()=>{if(mode==='ble'&&ctrl&&Date.now()-seen>4500)fail(Error('No status updates. Reconnect to the ring.'))},1000);
function demo(){
 select('demo');$('badge').textContent='Demo · Simulated';hint('Press Start, then simulate a pass or rim miss. No hardware is connected.');
 sim={peaks:[0,0,0,0],lastP:0,until:0,hits:0,p:2,n:0,ms:0,at:0,last:0,mask:0,prev:performance.now()};
 function tick(){
  const t=performance.now();if(sim.p===3)sim.ms+=t-sim.prev;sim.prev=t;
  if(sim.mask&&t>=sim.end){sim.last=sim.mask;sim.mask=0;sim.n++;sim.at=sim.ms;flight={q:1,n:sim.n,at:sim.at,us:20000+4000*((sim.n-1)%4),err:4000}}
  showDiscs(15,sim.lastP,sim.hits,sim.hits,sim.peaks,sim.peaks.map((x,i)=>t<sim.until&&(sim.lastP&(1<<i))?x:0),15);
  render(sim.p,sim.mask,sim.last,sim.n,sim.ms,sim.at,8000,sim.hits,true,sim.hits?3.2:0);timer=setTimeout(tick,50)
 }tick()
}
async function command(c){
 if(busy)return;
 if(mode==='demo'){if(c===3)return demo();sim.p=c===1?3:5;sim.mask=0;sim.prev=performance.now();return}
 const id=epoch;busy=true;
 try{
  if(mode==='wifi'){
   const r=await fetch('/control',{method:'POST',headers:{'X-PassRing':'1'},body:String(c),signal:AbortSignal.timeout(2000)});
   if(!r.ok)throw Error('Command rejected')
  }else if(ctrl)await ctrl.writeValueWithResponse(Uint8Array.of(c))
 }catch(e){if(id===epoch)fail(e)}finally{if(id===epoch)busy=false}
}
$('hit').onclick=()=>{if(mode==='demo'&&sim.p===3&&!sim.mask){
 const i=sim.hits%4;sim.peaks[i]=780+180*i;sim.lastP=1<<i;sim.until=performance.now()+400;sim.hits++
}};
$('try').onclick=()=>{sim.mask=[18,9,36,26][sim.n%4];sim.end=performance.now()+250;$('try').disabled=true};
$('go').onclick=()=>command(phase===3||phase===4?2:1);
$('clear').onclick=()=>{if(confirm('Clear the session count and timer?'))command(3)};
$('wifi').onclick=wifi;$('ble').onclick=ble;$('demo').onclick=demo;
if(location.hostname==='192.168.4.1')wifi();
</script></html>
)PRHTML";
