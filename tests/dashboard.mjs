import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import vm from 'node:vm';
import {setTimeout as wait} from 'node:timers/promises';
const html=readFileSync(new URL('../index.html',import.meta.url),'utf8');
const ids=Object.fromEntries([...html.matchAll(/ id="(\w+)"/g)].map(m=>[m[1],{classList:{toggle(){}}}]));
const lines=Array.from({length:6},()=>({setAttribute(k,v){this[k]=v}}));
const ctx=vm.createContext({document:{getElementById:id=>ids[id],querySelectorAll:()=>lines},
 location:{hostname:'localhost'},navigator:{},isSecureContext:true,confirm:()=>true,
 setTimeout,clearTimeout,setInterval:()=>{},Date,performance,AbortSignal});
vm.runInContext(html.split('<script>')[1].split('</script>')[0],ctx);
ids.demo.onclick();await ids.go.onclick();await wait(70);ids.hit.onclick();await wait(70);assert.equal(ids.hits.textContent,1);assert.equal(ids.pk0.textContent,780);ids.try.onclick();await wait(340);
assert.equal(ids.score.textContent,1);await ids.go.onclick();await wait(70);assert.equal(ids.phase.textContent,'Paused');
ids.clear.onclick();assert.equal(ids.score.textContent,0);assert.equal(ids.hits.textContent,0);
let sent;
ctx.fetch=async (u,o)=>{
 if(u==='/control'){sent=o.body;return {ok:true}}
 return {ok:true,arrayBuffer:async()=>Uint8Array.of(2,3,129,9,7,0,0,0,96,234,0,0,0,0,0,0,80,32,4,0,195,15,4,15,3,0,4,0,0,0,0,0,1,2,0,0,0,0,10,0).buffer}
};
ids.wifi.onclick();await wait(15);
assert.equal(ids.hits.textContent,4);assert.equal(ids.pk2.textContent,513);assert.equal(ids.bar2.value,160);assert.equal(ids.peak.textContent,'3.2 g');assert.equal(ids.score.textContent,7);assert.equal(ids.clock.textContent,'01:00');assert.equal(lines[0].class,'bad');
await ids.go.onclick();assert.equal(sent,'2');
const st=new EventTarget(),d=new EventTarget();
st.startNotifications=async()=>{st.value=new DataView(Uint8Array.of(1,2,...Array(16).fill(0)).buffer);st.dispatchEvent(new Event('characteristicvaluechanged'))};
d.gatt={connected:true,disconnect:()=>d.dispatchEvent(new Event('gattserverdisconnected')),connect:async()=>({getPrimaryService:async()=>({getCharacteristic:async k=>k.startsWith('bae10002')?st:{writeValueWithResponse:async v=>sent=v[0]}})})};
ctx.navigator.bluetooth={requestDevice:async()=>d};await ids.ble.onclick();
assert.equal(ids.phase.textContent,'Ready');await ids.go.onclick();assert.equal(sent,1);
st.value=new DataView(Uint8Array.of(195,15,4,15,3,0,4,0,0,0,0,0,1,2,0,0,0,0,10,0).buffer);st.dispatchEvent(new Event('characteristicvaluechanged'));assert.equal(ids.compare.hidden,false);assert.equal(ids.split.textContent,'IMU 3 · Piezo 4');
d.gatt.disconnect();assert.equal(ids.badge.textContent,'Offline');assert.equal(ids.go.disabled,true);
console.log('Demo, HTTP and BLE mock checks passed');
