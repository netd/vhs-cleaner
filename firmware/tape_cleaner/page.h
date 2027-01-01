#pragma once
// Made from page.html by ../make_page.py: change that, not this.
#include <Arduino.h>
static const char PAGE[] PROGMEM = R"PAGE(<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Tape cleaner</title>
<style>
:root{--bg:#f3f5f6;--card:#fff;--ink:#182126;--dim:#5a6870;--line:#d5dce0;--go:#0b6b78;--stop:#b3261e;--ok:#1f7a45;--warn:#8a5300;--warnbg:#fff3dc;--badbg:#fde8e6}
@media(prefers-color-scheme:dark){:root{--bg:#11171a;--card:#1b2327;--ink:#e8eef0;--dim:#9babb2;--line:#334046;--go:#2f93a1;--stop:#d9453b;--ok:#5fc98a;--warn:#f0bb61;--warnbg:#3a2d12;--badbg:#43201d}}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.45 system-ui,sans-serif;padding-bottom:104px}
main{max-width:560px;margin:0 auto;padding:12px 16px}
nav{display:flex;max-width:560px;margin:0 auto;padding:8px 16px 0;gap:4px}
nav button{flex:1;background:none;border:0;border-bottom:3px solid transparent;color:var(--dim);font:inherit;padding:10px 2px;min-height:44px}
nav button[aria-selected=true]{color:var(--ink);border-color:var(--go);font-weight:600}
section{display:none}section.on{display:block}
.card{background:var(--card);border:1px solid var(--line);border-radius:10px;padding:14px 16px;margin:0 0 12px}
h2{font-size:16px;margin:0 0 8px}p{margin:0 0 10px}.dim{color:var(--dim);font-size:14px}
#state{font-size:26px;font-weight:650;line-height:1.2}
#msg{margin:4px 0 0;color:var(--dim)}
.banner{border-radius:10px;padding:12px 16px;margin:0 0 12px;display:none}
.banner.on{display:block}.warn{background:var(--warnbg);color:var(--warn)}.bad{background:var(--badbg);color:var(--stop)}
@media(prefers-color-scheme:dark){.bad{color:#ffb4ac}}
#ask{border:2px solid var(--go);background:var(--card)}
#ask b{display:block;font-size:19px}
.btn{display:block;width:100%;min-height:52px;border-radius:10px;border:1px solid var(--line);background:var(--card);color:var(--ink);font:inherit;font-weight:600;padding:10px 14px;margin:0 0 8px;text-align:left}
.btn small{display:block;font-weight:400;color:var(--dim)}
.btn.go{background:var(--go);border-color:var(--go);color:#fff}.btn.go small{color:#fff}
.btn:disabled{opacity:.45}
.mid{text-align:center}
#stopbar{position:fixed;left:0;right:0;bottom:0;background:var(--bg);border-top:1px solid var(--line);padding:12px 16px}
#stop{display:block;width:100%;max-width:528px;margin:0 auto;min-height:64px;border:0;border-radius:10px;background:var(--stop);color:#fff;font:700 21px system-ui,sans-serif}
dl{display:grid;grid-template-columns:auto auto;gap:6px 12px;margin:0}dt{color:var(--dim)}dd{margin:0;text-align:right;font-variant-numeric:tabular-nums}
.good{color:var(--ok)}.poor{color:var(--warn)}
.bar{position:relative;height:14px;border-radius:7px;background:var(--line);margin:8px 0 4px}
.bar i{position:absolute;left:0;top:0;bottom:0;border-radius:7px;background:var(--go);width:0}
.bar u{position:absolute;top:-4px;bottom:-4px;width:3px;background:var(--ink)}
label{display:block;margin:0 0 14px}label span{display:block;font-weight:600}
input[type=number],input[type=text],input[type=password]{width:100%;min-height:46px;font:inherit;padding:8px 12px;border:1px solid var(--line);border-radius:8px;background:var(--bg);color:var(--ink);margin-top:4px}
.check{display:flex;gap:10px;align-items:center;min-height:44px}.check input{width:22px;height:22px}
details summary{min-height:44px;padding:10px 0;font-weight:600}
ol{margin:0 0 12px;padding-left:22px}li{margin-bottom:6px}
:focus-visible{outline:3px solid var(--go);outline-offset:2px}
</style></head><body>
<nav role="tablist"><button role="tab" data-t="run" aria-selected="true">Run</button><button role="tab" data-t="cal">Calibrate</button><button role="tab" data-t="set">Settings</button><button role="tab" data-t="net">Wi-Fi</button></nav>
<main>
<div id="lost" class="banner bad" role="alert">Can't reach the machine. If it's running, use the knob on it to stop.</div>
<div id="ask" class="banner" role="status"><b id="askt"></b><p>Press the knob on the machine to confirm. <span id="askl"></span></p><button class="btn mid" id="askc">Cancel</button></div>

<section id="run" class="on">
<div class="card"><div id="state">Connecting…</div><p id="msg"></p></div>
<div id="warns" class="banner warn"></div>
<div class="card" id="live"><dl id="nums"></dl><div id="tens"><div class="bar"><i id="tb"></i><u id="tg"></u></div><p class="dim" id="tt"></p></div></div>
<div id="acts">
<button class="btn go" data-ask="clean">Clean<small>Tape must be threaded round the rollers and pads</small></button>
<button class="btn" data-ask="rewind">Rewind through the pads<small>Not advised: it curled the tape. Use Wind back instead</small></button>
<h2 style="margin-top:18px">Tape inside the cassette, not threaded</h2>
<button class="btn" data-ask="windback">Wind back to the start<small>From the end, with the left reel nearly empty</small></button>
<button class="btn" data-ask="windmore">Carry on winding back<small>If the left reel is already part full. Slower and stronger</small></button>
<button class="btn" data-ask="windbit">Wind on 20 turns<small>Gets past the clear leader, ready to thread</small></button>
<button class="btn" data-ask="windon">Wind on to the end<small>From the start, with the right reel nearly empty</small></button>
<button class="btn" data-ask="windonmore">Carry on winding on<small>If the right reel is already part full. Slower and stronger</small></button>
</div></section>

<section id="cal">
<div class="card"><h2>Tension arm</h2><p>Take the tape off the rollers first.</p><dl id="arm"></dl>
<ol style="margin-top:12px"><li>Let the arm rest on its stop with nothing touching it.</li></ol><button class="btn" data-cmd="cal slack">Set as zero</button>
<ol start="2"><li>Push the roller inwards, the way tape would pull it, by about 15°. Hold it there.</li></ol><button class="btn" data-cmd="cal push">Set direction</button>
<ol start="3"><li>Let go. The angle should come back to about 0°.</li></ol><button class="btn go mid" data-cmd="save">Save calibration</button></div>
<div class="card"><h2>End sensors</h2><dl id="ends"></dl><p class="dim" style="margin-top:10px">Clear leader should read well over the threshold, and brown tape close to 0. If a sensor shows too much light, shade its tower or draw the curtains. With no cassette on, that's normal.</p></div>
<div class="card"><h2>Motor drivers</h2><dl id="drv"></dl></div>
</section>

<section id="set"><form id="sf" class="card"></form>
<div class="card"><h2>Update the firmware</h2><p class="dim">Choose the .bin file, then confirm on the machine. It restarts by itself.</p>
<label><span>Firmware file</span><input type="file" id="fw" accept=".bin"></label><button class="btn mid" id="up">Update</button><p id="upm" role="status"></p></div></section>

<section id="net"><div class="card"><h2>Connection</h2><p id="ns"></p></div>
<form class="card" id="nf"><h2>Join your Wi-Fi</h2><label><span>Network name</span><input type="text" id="nn" maxlength="32" autocomplete="off" autocapitalize="none"></label>
<label><span>Password</span><input type="password" id="np" maxlength="63" autocomplete="off"></label>
<p class="dim">It needs a 2.4 GHz network. If it can't join, the machine's own Wi-Fi comes back after about 15 seconds.</p>
<button class="btn go mid">Join</button><p id="nm" role="status"></p></form></section>
<p id="note" role="status" class="dim"></p>
</main>
<div id="stopbar"><button id="stop">STOP</button></div>
<script>
const $=i=>document.getElementById(i),H={'X-Tape-Cleaner':'1'};
let s=null,fails=0,waitUp=false,tab='run';
const post=(u,o)=>fetch(u,{method:'POST',headers:{...H,'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams(o||{})});
const say=t=>{$('note').textContent=t};
const cmd=async c=>{try{const r=await post('/api/cmd',{c});if(!r.ok)say('The machine didn\'t accept that.');return r.ok}catch(e){say('That didn\'t reach the machine. Try again.');return false}};
const rows=(el,a)=>{el.replaceChildren(...a.flatMap(([k,v,c])=>{const t=document.createElement('dt'),d=document.createElement('dd');t.textContent=k;d.textContent=v;if(c)d.className=c;return[t,d]}))};
const names={idle:'Ready',tensioning:'Taking up slack',running:'',stopping:'Stopping',winding:'',FAULT:'Stopped: fault'};
function show(){
 const wind=s.state=='winding',busy=!!s.busy;
 $('state').textContent=s.state=='running'||wind?s.doing:names[s.state]||s.state;
 $('msg').textContent=wind?'Tape is inside the cassette':s.state=='idle'&&s.msg=='ready'?'':s.msg;
 $('ask').classList.toggle('on',!!s.ask);$('askt').textContent=s.ask+'?';$('askl').textContent=s.left+' s left.';
 const w=[];
 if(!s.drv[0].ok||!s.drv[1].ok)w.push(s.drv[0].ok||s.drv[1].ok?'One motor driver isn\'t answering.':'The motor drivers aren\'t answering. Is the 24 V on?');
 s.drv.forEach((d,i)=>{if(d.bad)w.push((i?'Take-up':'Supply')+' motor driver overheated or has a short.');else if(d.hot)w.push((i?'Take-up':'Supply')+' motor driver is getting hot.')});
 if(!s.armok)w.push('Tension arm: '+s.arm+'.');else if(!s.cal)w.push('The tension arm needs calibrating before cleaning.');
 $('warns').classList.toggle('on',w.length>0);$('warns').replaceChildren(...w.map(t=>{const d=document.createElement('div');d.textContent=t;return d}));
 rows($('nums'),wind?[['Speed',s.rpm+' rpm'],['Turns so far',s.turns]]:busy?[['Tape speed',s.v.toFixed(2)+' m/s'],['Set speed',s.set.toFixed(2)+' m/s'],['Tape so far','about '+Math.round(s.m)+' m']]:[['Cleaning speed',s.set.toFixed(2)+' m/s']]);
 $('tens').hidden=wind;
 const pc=x=>Math.max(0,Math.min(100,x/s.max*100));
 $('tb').style.width=pc(s.defl)+'%';$('tg').style.left=pc(s.goal)+'%';
 $('tt').textContent='Tension arm at '+s.defl.toFixed(1)+'°'+(s.tension!==null?' ('+s.tension.toFixed(2)+' N)':'')+'. The mark is the target, '+s.goal.toFixed(0)+'°. Stops at '+s.max+'°.';
 document.querySelectorAll('[data-ask]').forEach(b=>b.disabled=busy||!!s.ask);
 document.querySelectorAll('[data-cmd]').forEach(b=>b.disabled=busy);
 rows($('arm'),[['Sensor',s.arm,s.armok?'good':'poor'],['Angle from zero',s.defl.toFixed(1)+'°'],['Raw reading',s.raw],['Calibrated',s.cal?'Yes':'No',s.cal?'good':'poor']]);
 const e=(v,a)=>v>s.end?['Clear leader, '+v+' mV','good']:a<s.lmin?['Too much light','poor']:['Tape, '+v+' mV',''];
 rows($('ends'),[['Left',...e(s.l,s.al)],['Right',...e(s.r,s.ar)],['Threshold',s.end+' mV'],['Lamp off, left / right',s.al+' / '+s.ar+' mV']]);
 const d=x=>!x.ok?['Not answering','poor']:x.bad?['Fault','poor']:x.hot?['Hot','poor']:[x.load?'OK, load '+x.load:'OK','good'];
 rows($('drv'),[['Supply (left)',...d(s.drv[0])],['Take-up (right)',...d(s.drv[1])]]);
 if(s.note)say(s.note);
 if(waitUp&&s.upd){waitUp=false;upload()}
}
async function poll(){
 const c=new AbortController(),t=setTimeout(()=>c.abort(),2500);
 try{const r=await fetch('/api/status',{signal:c.signal});s=await r.json();fails=0;$('lost').classList.remove('on');show()}
 catch(e){if(++fails>2){$('lost').classList.add('on');$('state').textContent='Not connected';document.querySelectorAll('[data-ask],[data-cmd]').forEach(b=>b.disabled=true)}}
 clearTimeout(t);setTimeout(poll,document.hidden?3000:500)}
$('stop').onclick=async()=>{for(let i=0;i<3;i++){try{if((await post('/api/stop')).ok){say('Stop sent.');return}}catch(e){}}$('lost').classList.add('on')};
$('askc').onclick=()=>{waitUp=false;cmd('cancel')};
document.querySelectorAll('[data-ask]').forEach(b=>b.onclick=()=>cmd('ask '+b.dataset.ask));
document.querySelectorAll('[data-cmd]').forEach(b=>b.onclick=()=>cmd(b.dataset.cmd));
document.querySelectorAll('nav button').forEach(b=>b.onclick=()=>{tab=b.dataset.t;document.querySelectorAll('nav button').forEach(x=>x.setAttribute('aria-selected',x==b));document.querySelectorAll('section').forEach(x=>x.classList.toggle('on',x.id==tab));if(tab=='set')loadSet();if(tab=='net')loadNet()});
const F=[['speed','Cleaning speed','m/s, 0.1 to 0.5. The knob changes this too.',.1,.5,.05],['deflect','Tape tension','How far the tape pulls the arm in, in degrees. More is tighter.',3,30,.5],['autorewind','Rewind automatically after cleaning','c'],
['+'],['current','Motor current','mA, 100 to 1500',100,1500,50],['endmv','Clear leader threshold','mV. About half of what clear leader reads.',30,2500,10],['tightlim','Stop if the arm goes past','degrees',15,85,1],['slacklim','Slack allowance','degrees below the target before it counts as slack',3,60,1],['kp','Tension control: kp','Lower it if the arm swings back and forth.',0,50,.5],['ki','Tension control: ki','',0,50,.5],['hub','Empty reel radius','mm',8,20,.5],['full','Full reel radius','mm',30,50,.5],['invs','Reverse the supply motor','c'],['invt','Reverse the take-up motor','c']];
let old={};
async function loadSet(){
 try{old=await(await fetch('/api/settings')).json()}catch(e){say('Couldn\'t load the settings. Open this tab again to retry.');return}
 const f=$('sf');f.replaceChildren();let box=f;
 for(const[k,n,h,a,b,st]of F){
  if(k=='+'){box=document.createElement('details');const q=document.createElement('summary');q.textContent='Advanced';box.append(q);f.append(box);continue}
  const l=document.createElement('label'),t=document.createElement('span'),i=document.createElement('input');t.textContent=n;i.id='f_'+k;
  if(h=='c'){l.className='check';i.type='checkbox';i.checked=!!old[k];l.append(i,t)}
  else{i.type='number';i.min=a;i.max=b;i.step='any';i.inputMode='decimal';i.required=true;i.value=old[k];const d=document.createElement('small');d.className='dim';d.textContent=h;l.append(t,d,i)}
  box.append(l)}
 if(old.weighed){const p=document.createElement('p');p.className='dim';p.textContent='Tension was calibrated with a weight, so the machine uses newtons and ignores the tape tension angle above.';f.prepend(p)}
 const b=document.createElement('button');b.className='btn go mid';b.textContent='Save settings';f.append(b)}
$('sf').addEventListener('invalid',()=>{$('sf').querySelector('details').open=true;say('One of the settings is out of range.')},true);
$('sf').onsubmit=async e=>{e.preventDefault();if(s&&s.busy){say('Stop the machine first.');return}
 for(const[k,n,h]of F){if(k=='+')continue;const i=$('f_'+k),v=h=='c'?+i.checked:+i.value;if(v!=old[k]&&!await cmd('set '+k+' '+v))return}
 if(await cmd('save'))setTimeout(loadSet,500)};
async function loadNet(){try{const n=await(await fetch('/api/wifi')).json();$('ns').textContent=n.up?'Connected to '+n.home+'. Address: http://tapecleaner.local or http://'+n.ip:n.home?'Not connected to '+n.home+'. Using the machine\'s own Wi-Fi.':'Using the machine\'s own Wi-Fi.';if(!$('nn').value)$('nn').value=n.home}catch(e){$('ns').textContent='Can\'t reach the machine.'}}
$('nf').onsubmit=async e=>{e.preventDefault();$('nm').textContent='Saving…';try{const r=await post('/api/wifi',{name:$('nn').value,pass:$('np').value});if(r.ok){$('np').value='';$('nm').textContent='Saved. The machine is joining now. Connect your phone to the same Wi-Fi and open http://tapecleaner.local.'}else $('nm').textContent=await r.text()}catch(x){$('nm').textContent='That didn\'t reach the machine. Try again.'}};
$('up').onclick=async()=>{if(!$('fw').files[0]){$('upm').textContent='Choose a .bin file first.';return}if(await cmd('ask update')){waitUp=true;$('upm').textContent='Press the knob on the machine to confirm.'}};
async function upload(){$('upm').textContent='Sending. Keep this page open…';const d=new FormData();d.append('f',$('fw').files[0]);try{const r=await fetch('/update',{method:'POST',headers:H,body:d});$('upm').textContent=r.ok?'Done. The machine is restarting.':'Update failed: '+await r.text()}catch(e){$('upm').textContent='The connection dropped. If the machine doesn\'t come back, load it by USB.'}}
poll();
</script></body></html>
)PAGE";
