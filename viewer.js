import * as T from 'three';
import { OrbitControls } from 'three/addons/controls/OrbitControls.js';
import { loadActor } from './shot.mjs';
const $ = id => document.getElementById(id);
const rows = window.shelfRows;
const variants = rows.flatMap(r=>[r,...(r.aliases||[])]);
const packs = [...new Set(variants.map(r=>r.pack))].sort();
const pretty = s=>s.replaceAll('-',' ');
$('totals').textContent = rows.length.toLocaleString('en-US')+' files · '+packs.length+' packs · CC0';
for (const pack of packs) $('pack').add(new Option(pretty(pack),pack));
const view=$('view'), scene=new T.Scene(), camera=new T.PerspectiveCamera(34,1,.01,100);
const renderer=new T.WebGLRenderer({antialias:true,alpha:true});
renderer.setPixelRatio(Math.min(devicePixelRatio,2));
view.append(renderer.domElement);
const controls=new OrbitControls(camera,renderer.domElement);
controls.enableDamping=true;
scene.add(new T.HemisphereLight(0xfffef8,0xbacbd8,1.75));
const key=new T.DirectionalLight(0xffefd6,2.1);
key.position.set(5,9,4);
scene.add(key);
const rim=new T.DirectionalLight(0xbecfff,1.1);
rim.position.set(-3,4,-4);
scene.add(rim);
new ResizeObserver(()=>{
  const w=Math.max(view.clientWidth,1),h=Math.max(view.clientHeight,1);
  renderer.setSize(w,h,false);
  camera.aspect=w/h;
  camera.updateProjectionMatrix();
}).observe(view);
let actor, current, elapsed=0, last=0, playing=true, token=0, queue=Promise.resolve(), packName;
function fetchModel(row) {
  const job=queue.then(async()=>{
    if(packName!==row.pack){
      const tag=document.createElement('script');
      tag.src='gallery/'+row.pack+'.js';
      await new Promise((resolve,reject)=>{
        tag.onload=resolve;tag.onerror=reject;document.head.append(tag);
      });
      tag.remove();packName=row.pack;
    }
    const data=window.modelData[row.id];
    if(!data)throw Error('Model is missing');
    return 'data:model/gltf-binary;base64,'+data;
  });
  queue=job.then(()=>{},()=>{});
  return job;
}
async function show(r, explicit){
  const seq=++token;
  actor?.dispose();actor=null;
  current=r;
  $('title').textContent=pretty(r.name);
  $('asset').textContent=r.id;
  $('meta').textContent=pretty(r.pack)+' · '+r.license+' · '+r.clips.length+' clips';
  $('source').href=r.source;$('file').href=r.path;
  $('status').textContent='Loading preview…';
  $('clip').replaceChildren(new Option('Rest pose',''));
  for (const c of r.clips) $('clip').add(new Option(c,c));
  const terms=$('q').value.toLowerCase().trim().split(/\s+/).filter(Boolean);
  const preferred=r.clips.find(c=>terms.some(s=>c.toLowerCase().includes(s))) ||
    r.clips.find(c=>/^(walk|idle|running_a)$/i.test(c)) || r.clips.find(c=>!/pose|static/i.test(c));
  $('clip').value=explicit??preferred??'';
  $('clip').disabled=!r.clips.length;
  $('play').disabled=!$('clip').value;
  $('play').textContent=$('play').disabled?'Play':'Pause';
  document.querySelectorAll('#results button').forEach(b=>b.classList.toggle('on',b.dataset.key===r.id));
  if(r.kind==='fbx'){$('status').textContent='FBX · Open in Blender to preview';return}
  try {
    const url=await fetchModel(r);
    if(seq!==token)return;
    const obj=await loadActor(url,{clip:$('clip').value||undefined});
    if(seq!==token){obj.dispose();return}
    actor=obj;scene.add(actor.group);elapsed=0;playing=true;
    const box=new T.Box3().setFromObject(actor.group,true);
    const length=box.getSize(new T.Vector3()).length();
    actor.group.scale.setScalar(3/(length||1));
    actor.group.position.y=-1.5*box.max.y/(length||1);
    camera.position.set(3.3,2.0,4.7).multiplyScalar(1/Math.min(1,camera.aspect));
    controls.target.set(0,0,0);controls.update();controls.saveState();
    $('status').textContent='';
  }catch(e){$('status').textContent='Preview unavailable · Open the source model in Blender';console.error(e)}
}
function filter(){
  const terms=$('q').value.toLowerCase().split(/\s+/).filter(Boolean);
  const kind=$('kind').value,pack=$('pack').value;
  const matches=rows.map(r=>[r,...(r.aliases||[])].find(x=>{
    const hay=(x.id+' '+x.clips.join(' ')).toLowerCase();
    return (!pack||x.pack===pack)&&(!kind||(kind==='animated'?x.kind==='model'&&x.clips.length:x.kind===kind))&&terms.every(w=>hay.includes(w));
  })).filter(Boolean);
  $('matches').textContent=matches.length.toLocaleString('en-US')+' results';
  const results=$('results');results.replaceChildren();results.scrollTop=0;
  let count=0;
  function next(){
    for(const r of matches.slice(count,count+80)){
      const b=document.createElement('button');
      b.dataset.key=r.id;b.classList.toggle('on',current?.id===r.id);
      const label=document.createElement('strong'),detail=document.createElement('small');
      if(r.clips.length){const i=document.createElement('i');i.textContent='▶ '+r.clips.length;b.append(i)}
      label.textContent=pretty(r.name);detail.textContent=pretty(r.pack);
      b.append(label,detail);b.onclick=()=>show(r);results.append(b);
    }
    count+=80;
  }
  next();
  results.onscroll=()=>{if(count<matches.length&&results.scrollTop+results.clientHeight>results.scrollHeight-350)next()};
  if(matches.length&&(!current||!matches.includes(current)))show(matches[0]);
}
$('q').oninput=filter;$('kind').onchange=filter;$('pack').onchange=filter;
$('clip').onchange=()=>show(current,$('clip').value);
$('reset').onclick=()=>controls.reset();
$('play').onclick=()=>{playing=!playing;$('play').textContent=playing?'Pause':'Play'};
$('copy').onclick=async()=>{
  try{await navigator.clipboard.writeText(current.id);$('copy').textContent='Copied';setTimeout(()=>$('copy').textContent='Copy ID',1200)}
  catch{window.prompt('Copy this asset ID',current.id)}
};
renderer.setAnimationLoop(now=>{
  if(playing&&actor?.duration){elapsed+=Math.min(.1,(now-last)/1000);actor.setTime(elapsed)}
  last=now;controls.update();renderer.render(scene,camera);
});
filter();
const dog=rows.find(r=>r.id==='kenney-cube-pets/animal-dog');
if(dog)show(dog,'walk');
