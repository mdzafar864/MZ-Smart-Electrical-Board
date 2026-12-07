#pragma once
#include <pgmspace.h>

// Mobile-first control page served by WebUI.
static const char WEB_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
<meta name="theme-color" content="#0f1b2d">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-title" content="MZ Board">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<link rel="manifest" href="/manifest.webmanifest">
<link rel="icon" type="image/png" href="/icon-192.png">
<link rel="apple-touch-icon" href="/icon-192.png">
<title>MZ Tech Smart Board</title>
<style>
body{font-family:Arial,sans-serif;background:#0f1b2d;color:#fff;margin:0;padding:16px;text-align:center}
h1{font-size:22px;margin:6px 0}h3{margin:0 0 14px;color:#7fb2ff;font-weight:normal}
.card{background:#1b2c47;border-radius:14px;padding:14px;margin:10px auto;max-width:380px;display:flex;justify-content:space-between;align-items:center}
.btn{border:0;border-radius:20px;padding:10px 22px;font-size:16px;color:#fff;cursor:pointer}
.on{background:#16a34a}.off{background:#6b7280}
.led{display:inline-block;width:14px;height:14px;border-radius:50%;margin:0 6px;background:#333}
.g{background:#22c55e}.y{background:#facc15}.r{background:#ef4444}
.small{font-size:13px;color:#9db4d6}
#inst{display:none;background:#2563eb;margin:6px 0}
#pwa{max-width:380px;margin:8px auto;font-size:13px;color:#9db4d6}
@media (display-mode:standalone){body{padding-top:max(16px,env(safe-area-inset-top))}}
</style></head><body>
<h1>MZ TECH SOLUTION</h1><h3>Smart Devices | Better Tomorrow</h3>
<button id="inst" class="btn" onclick="inst()">Install App</button>
<div id="pwa"></div>
<div class="card"><span>MAIN</span><button id="b_main" class="btn off" onclick="t('main')">--</button></div>
<div class="card"><span>LIGHT</span><button id="b_0" class="btn off" onclick="t('0')">--</button></div>
<div class="card"><span>FAN</span><button id="b_1" class="btn off" onclick="t('1')">--</button></div>
<div class="card"><span>SOCKET</span><button id="b_2" class="btn off" onclick="t('2')">--</button></div>
<div class="card" style="display:block">
 <div><span class="led g"></span>POWER
 <span class="led" id="l_l"></span>LOAD
 <span class="led" id="l_f"></span>FAULT</div>
 <p>Current: <b id="amp">0.00</b> A / 16 A</p>
 <p class="small" id="msg"></p>
 <button class="btn off" onclick="t('reset')">Reset Fault</button>
</div>
<script>
function t(k){fetch('/api/toggle?ch='+k).then(load).catch(down);}
function down(){document.getElementById('msg').innerText='Board not reachable';}
function setb(id,v){var b=document.getElementById(id);b.className='btn '+(v?'on':'off');b.innerText=v?'ON':'OFF';}
function load(){fetch('/api/status').then(r=>r.json()).then(s=>{
 setb('b_main',s.main);setb('b_0',s.light);setb('b_1',s.fan);setb('b_2',s.socket);
 document.getElementById('l_l').className='led '+(s.load?'y':'');
 document.getElementById('l_f').className='led '+(s.fault?'r':'');
 document.getElementById('amp').innerText=s.current.toFixed(2);
 document.getElementById('msg').innerText=s.fault?('FAULT: '+s.reason+' - outputs cut off'):'System OK';
}).catch(down);}
load();setInterval(load,2000);
var dp=null;
window.addEventListener('beforeinstallprompt',function(e){e.preventDefault();dp=e;document.getElementById('inst').style.display='inline-block';});
window.addEventListener('appinstalled',function(){document.getElementById('inst').style.display='none';});
function inst(){if(dp){dp.prompt();dp=null;document.getElementById('inst').style.display='none';}}
if('serviceWorker' in navigator&&window.isSecureContext){navigator.serviceWorker.register('/sw.js').catch(function(){});}
(function(){
 var sa=window.matchMedia('(display-mode: standalone)').matches||navigator.standalone;
 if(sa)return;
 var h=document.getElementById('pwa');
 if(/iphone|ipad|ipod/i.test(navigator.userAgent)){h.innerText='Install: tap Share, then Add to Home Screen';}
 else if(!window.isSecureContext){h.innerText='To get the Install button, allow this address in browser flags (see README: Install as app)';}
})();
</script></body></html>
)rawliteral";
