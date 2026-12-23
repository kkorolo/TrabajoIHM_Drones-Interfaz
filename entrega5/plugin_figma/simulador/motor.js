// Ejecuta la 3.1 como lo hará la persona: «Continuar» hasta «Hecho». Puede matar el plugin en la pausa número k
const fs=require('fs'),vm=require('vm');const m=require('./fixture.js'),{figma,pg}=m;const P=__dirname+'/../';
let src=fs.readFileSync(P+'e5_final.js','utf8');
exports.nPausas=0;exports.usa=f=>{src=f(src);};
exports.corre=async(cmd,o={})=>{figma._cerrado=null;figma.command=cmd;figma.skipInvisibleInstanceChildren=false;let out='',k=0,muerto=false;
 // muerto: las promesas pendientes no se resuelven nunca, como al caer la pestaña
 const st=(f,ms)=>{exports.nPausas++;k++;if(o.muere&&k===o.muere){muerto=true;return;}setImmediate(f);};
 const c={figma,setTimeout:st,console:{log:x=>{out+=x+'\n';}}};vm.createContext(c);vm.runInContext(o.siempre?src.replace('const LIMITE = 150','const LIMITE = -1'):src,c);
 while(!figma._cerrado&&!muerto)await new Promise(r=>setImmediate(r));return{out,msj:muerto?'(CORTADO en la pausa '+k+')':figma._cerrado,muerto,pausas:k};};
exports.hasta=async(o={})=>{let u,n=0;const L=[];do{u=await exports.corre('seguir',o);L.push(u);if(++n>12)throw new Error('no acaba: '+u.msj);}while(!/^(Hecho|ERROR)/.test(u.msj));return L;};
exports.crear=async(modo)=>{await m.crear();await figma.loadFontAsync({family:'Inter',style:'Regular'});const t=figma.createText();t.characters='Informe del plugin · 12/16/2026';pg.appendChild(t);t.x=100;t.y=5100;figma._protegida=pg;figma._modoClon=modo||{comp:'instancia',rx:'nuevas'};};
exports.nueva=()=>figma.root.children.find(p=>p.name==='E5 · Alta fidelidad');
// Volcado sin identificadores: sirve para comparar dos páginas
exports.vuelca=(p,m2)=>{const o=[],cod=n=>{while(n&&n.parent&&n.parent.type!=='PAGE')n=n.parent;return n?n.name:'?';};const w=(n,r)=>{const q=r+'/'+n.name;const f=k=>JSON.stringify((n[k]||[]).map(z=>z.type==='IMAGE'?'IMG':z.color?[Object.values(z.color).map(v=>v.toFixed(2)).join(),z.opacity,!!z.boundVariables]:0));
 const rx=(n.reactions||[]).map(z=>JSON.stringify(z.trigger)+z.actions.map(a=>a.type+(a.navigation||'')+(a.destinationId?(m.ids.get(a.destinationId)?(a.navigation==='CHANGE_TO'?m.ids.get(a.destinationId).name:cod(m.ids.get(a.destinationId))):'ROTO'):'')).join()).join();
 o.push([q,n.type,n.visible,Math.round(n.x),Math.round(n.y),Math.round(n.width),Math.round(n.height),f('fills'),f('strokes'),n.strokeWeight,n.type==='TEXT'?n.characters+'|'+n.fontSize+'|'+n.fontName.style:'',rx].join(' ~ '));for(const c of n._ch||[])w(c,q);};
 for(const n of p.children.filter(n=>!/^E5 Informe/.test(n.name)).sort((a,b)=>a.name<b.name?-1:1))w(n,'');o.push('flujos '+(p.flowStartingPoints||[]).map(q=>q.name+cod(m.ids.get(q.nodeId))).join());return o;};
exports.m=m;
