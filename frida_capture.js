'use strict';
const OFFSET = 0x44d51;
const MODS = ['libAurumBladeEXNative.so','libmain.so','libaurum.so','libaurumblade.so'];
const seen = new Set();
let caps = 0;
function resolve() {
  for (const n of MODS) { const m = Process.findModuleByName(n); if (m) { console.log('[+] mod='+n+' base='+m.base); return m.base.add(OFFSET); } }
  const e = Module.findExportByName(null, 'drawNormalSizeUnit');
  if (e) { console.log('[+] export: '+e); return e; }
  return null;
}
setTimeout(function () {
  const tgt = resolve();
  if (!tgt) { console.log('[-] target no encontrado'); return; }
  Interceptor.attach(tgt, { onEnter: function (args) {
    try {
      const up=args[0], x=args[1].toInt32(), y=args[2].toInt32(), st=args[3].toInt32();
      const k=up.toString()+'_s'+st; if (seen.has(k)) return; seen.add(k);
      let counter=-999999; try { counter = up.add(0xac).readS16(); } catch(_){}
      const th=[]; for (let i=4;i<14;i++) th.push(args[i].toInt32());
      caps++;
      console.log('[CAP] '+JSON.stringify({unit_ptr:up.toString(),x:x,y:y,state:st,counter:counter,thresholds:th}));
      if (caps >= 8) console.log('[+] ya hay '+caps+' caps; Ctrl+C para salir');
    } catch(e){ console.log('[!] '+e.message); }
  }});
  console.log('[+] hook instalado, esperando caps...');
}, 1500);
