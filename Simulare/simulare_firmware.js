// Ruleaza textul real din Motion_Sensor_Alarm.ino cu pini virtuali, la pas de 1 ms.
// Sintaxa C++ este tradusa automat in JavaScript; logica nu este rescrisa.
const fs=require('fs'),path=require('path');
let src=fs.readFileSync(path.join(__dirname,'../Cod/Motion_Sensor_Alarm/Motion_Sensor_Alarm.ino'),'utf8');
const st=[];
src=src.replace(/^\s*static\s+(?:unsigned long|int|bool)\s+(\w+\s*=\s*[^;]+);/gm,(m,a)=>(st.push('let '+a+';'),''))
 .replace(/\bconst\s+(?:uint8_t|unsigned long|int)\b/g,'const')
 .replace(/^(?:void|bool)\s+(\w+)\s*\(([^)]*)\)\s*\{/gm,(m,n,a)=>`function ${n}(${a.replace(/\b(?:bool|int)\s+/g,'')}){`)
 .replace(/\b(?:unsigned long|int|bool)\s+(\w+\s*=)/g,'let $1');
const D1=5,D2=4,D5=14,D6=12;
// Scenariu [de la, pana la] in secunde
const PIR=[[20,23],[65,68],[78,80],[83,85],[95,103],[110,112]];
const BTN=[[97,97.2],[106,106.2],[118,118.02]];          // ultimul: impuls de 20 ms (parazit)
const BOUNCE=[[97,.012],[106,.012]];                     // 12 ms de vibratie a contactului
function run(END=125,btn=BTN){
  let t=0; const out={[D5]:0,[D6]:0},ev=[],ser=[],mode={};
  const inn=(L,s)=>L.some(([a,b])=>s>=a&&s<b);
  const api={D1,D2,D5,D6,HIGH:1,LOW:0,INPUT:0,OUTPUT:1,INPUT_PULLUP:2,millis:()=>t,pinMode:(p,m)=>{mode[p]=m},
   digitalWrite:(p,v)=>{if(out[p]!==v){out[p]=v;ev.push([t,p===D5?'LED':'BUZZER',v])}},
   digitalRead:p=>{const s=t/1000;if(p===D1)return +inn(PIR,s);
     let low=inn(btn,s);for(const[a,d]of BOUNCE)if(s>=a&&s<a+d)low=(t%4)<2;return low?0:1},
   Serial:{begin(){},println:x=>x!==undefined&&ser.push([t,x])}};
  const f=new Function(...Object.keys(api),st.join('')+src+';return{setup,loop}')(...Object.values(api));
  f.setup(); for(;t<END*1000;t++)f.loop();
  return{ev,ser,mode,PIR,BTN:btn,END};
}
const r=run(),dez=run(70,[[10,10.2]]),bz=r.ev.filter(e=>e[1]==='BUZZER'),at=(n,ms)=>r.ev.filter(e=>e[1]===n&&e[0]<=ms).at(-1)?.[2]??0;
const T=[
 ['Pinii: D1 intrare, D2 pull-up, D5 si D6 iesiri',r.mode[5]===0&&r.mode[4]===2&&r.mode[14]===1&&r.mode[12]===1],
 ['Miscare in primele 60 s: ignorata',!bz.some(e=>e[0]<60000)],
 ['Miscare la 65 s: alarma porneste imediat',bz[0]?.[0]===65000&&bz[0][2]===1&&at('LED',66000)===1],
 ['Alarma se opreste la 5 s dupa ultima miscare',Math.abs(bz[1]?.[0]-73000)<=2],
 ['Miscare noua la 83 s: alarma se prelungeste',bz[2]?.[0]===78000&&Math.abs(bz[3]?.[0]-90000)<=2],
 ['Buton in timpul alarmei: oprire in cel mult 70 ms',bz[5]?.[0]>=97050&&bz[5]?.[0]<=97070],
 ['Dezarmat: miscarea nu porneste alarma',!bz.some(e=>e[0]>97100&&e[0]<106000)],
 ['Vibratia contactului: o singura comutare per apasare',r.ser.filter(e=>/ARMED/.test(e[1])).length===2],
 ['Rearmat: alarma functioneaza din nou',bz[6]?.[0]===110000&&Math.abs(bz[7]?.[0]-117000)<=2],
 ['LED: puls scurt la 3 s in asteptare',r.ev.some(e=>e[0]===63000&&e[1]==='LED'&&e[2]===1)&&r.ev.some(e=>e[0]===63050&&e[1]==='LED'&&e[2]===0)],
 ['Dezarmat in primele 60 s: ramane dezarmat si mesajul o spune',!dez.ev.some(e=>e[1]==='BUZZER'&&e[2]===1)&&dez.ser.some(e=>e[0]===60000&&/DISARMED/.test(e[1]))&&!dez.ser.some(e=>/Monitoring/.test(e[1]))]];
T.forEach(([n,ok])=>console.log(ok?'TRECUT ':'PICAT  ',n));
r.ser.forEach(([t,x])=>console.log((t/1000).toFixed(3).padStart(8),x));
r.teste=T; fs.writeFileSync(path.join(__dirname,'rezultate_firmware.json'),JSON.stringify(r));
process.exitCode=T.every(x=>x[1])?0:1;
