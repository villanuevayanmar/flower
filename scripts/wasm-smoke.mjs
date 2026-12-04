import fs from 'node:fs';
import vm from 'node:vm';
const bytes=fs.readFileSync(new URL('../public/flower.wasm',import.meta.url));
const html=fs.readFileSync(new URL('../public/index.html',import.meta.url),'utf8');
const scriptStart=html.indexOf('<script>');
const scriptEnd=html.indexOf('</script>',scriptStart+8);
if(scriptStart<0||scriptEnd<0)throw Error('Missing inline renderer script');
new vm.Script(html.slice(scriptStart+8,scriptEnd),{filename:'public/index.html'});
if(!html.includes('id="music-stage"')||!html.includes('id="yt-player"'))throw Error('YouTube player stage is missing');
if(!html.includes('width:200px;height:200px')||!html.includes('width:200px;height:200px;border:0'))throw Error('YouTube player must remain at least 200x200');
if(!html.includes('top:218px')||!html.includes('height:calc(100% - 218px)'))throw Error('Flower canvas must stay below the music player');
if(!html.includes('window.onYouTubeIframeAPIReady=function()'))throw Error('YouTube IFrame API initialization is missing');
if(!html.includes('onAutoplayBlocked:function()'))throw Error('Autoplay-blocked handling is missing');
if(!html.includes('event.target.playVideo()'))throw Error('Player ready playback request is missing');
if(!html.includes('canvas.clientWidth*dpr')||!html.includes('canvas.clientHeight*dpr'))throw Error('Renderer must size its viewport to the reserved flower canvas');

const vertexShader=html.match(/const vs="([\s\S]*?)";\s*const fs=/)?.[1];
const fragmentShader=html.match(/const fs="([\s\S]*?)";/)?.[1];
if(!vertexShader||!fragmentShader)throw Error('Could not extract WebGL shaders');
function assertBalancedShader(source,name){
 const pairs={')':'(','}':'{',']':'['},stack=[];
 for(const ch of source){
  if(ch==='('||ch==='{'||ch==='[')stack.push(ch);
  else if(ch===')'||ch==='}'||ch===']'){
   if(stack.pop()!==pairs[ch])throw Error(name+' has an unmatched '+ch);
  }
 }
 if(stack.length)throw Error(name+' has an unclosed '+stack[stack.length-1]);
}
assertBalancedShader(vertexShader,'Vertex shader');
assertBalancedShader(fragmentShader,'Fragment shader');
if(!vertexShader.includes('gl_Position=')||!vertexShader.includes('gl_PointSize='))throw Error('Vertex shader outputs are incomplete');
if(!fragmentShader.includes('gl_FragColor='))throw Error('Fragment shader output is missing');

if(!html.includes('return{x:strength*direction*.074,z:strength*across*.050,strength}'))throw Error('Wind direction must be signed');
if(!html.includes('float petalMask=1.0-step(.5,abs(aKind-6.0));'))throw Error('Petal flex must be restricted to petals');
if(!html.includes('p=pivot+rotateAxis(rel,headAxis,ha)'))throw Error('Flower heads must tilt with the wind');
if(!html.includes('yaw+=velocityX*dt'))throw Error('Camera inertia must be frame-rate independent');
const {instance}=await WebAssembly.instantiate(bytes,{});
const api=instance.exports;
for(const n of ['memory','build_scene','get_points_ptr','get_points_count','get_points_stride'])if(!(n in api))throw Error('Missing export: '+n);
api.build_scene();
const count=api.get_points_count(),stride=api.get_points_stride();
if(stride<9||stride>12)throw Error('Unexpected Vertex stride: '+stride);
if(count<100000)throw Error('Unexpected point count: '+count);
const start=api.get_points_ptr()>>>0;
const points=new Float32Array(api.memory.buffer,start,count*stride);
for(let i=0;i<points.length;i++)if(!Number.isFinite(points[i]))throw Error('Non-finite point value at '+i);
const tagCounts=Array(10).fill(0);const invalid=[];for(let i=0;i<count;i++){const tag=points[i*stride+8];if(tag<0||tag>9||!Number.isInteger(tag)){invalid.push({i,tag,tuple:Array.from(points.slice(i*stride,i*stride+stride))});if(invalid.length===3)break;}else tagCounts[tag]++;}if(invalid.length){console.log('Point-tag diagnostics',invalid,'stride',stride,'pointer',api.get_points_ptr());throw Error('Invalid plant-part tags detected');}for(let tag=0;tag<tagCounts.length;tag++)if(!tagCounts[tag])throw Error('Missing plant-part tag '+tag);
console.log('WASM smoke test passed: '+count.toLocaleString()+' points, all 10 plant-part tags present, '+(bytes.length/1024).toFixed(1)+' KiB.');
