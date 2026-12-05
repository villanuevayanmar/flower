import fs from 'node:fs';
import vm from 'node:vm';
const bytes=fs.readFileSync(new URL('../public/flower.wasm',import.meta.url));
const html=fs.readFileSync(new URL('../public/index.html',import.meta.url),'utf8');
const scriptStart=html.indexOf('<script>');
const scriptEnd=html.indexOf('</script>',scriptStart+8);
if(scriptStart<0||scriptEnd<0)throw Error('Missing inline renderer script');
new vm.Script(html.slice(scriptStart+8,scriptEnd),{filename:'public/index.html'});
const lyricsHtml=fs.readFileSync(new URL('../public/Lyrics/index.html',import.meta.url),'utf8');
const lyricsJs=fs.readFileSync(new URL('../public/Lyrics/main.js',import.meta.url),'utf8');
const lyricsCss=fs.readFileSync(new URL('../public/Lyrics/style.css',import.meta.url),'utf8');
new vm.Script(lyricsJs,{filename:'public/Lyrics/main.js'});
if(!html.includes('id="viewport"')||!html.includes('id="audio-status"'))throw Error('Integrated lyrics layer is missing');
if(!html.includes('#viewport{position:fixed;inset:0;width:100%;height:100%;background:transparent'))throw Error('Lyrics layer must occupy the full viewport behind the flower');
if(!html.includes('canvas{position:absolute;inset:0;display:block;width:100%;height:100%;background:transparent'))throw Error('Flower canvas must remain centered over the full viewport');
if(!html.includes('href="./Lyrics/style.css"')||!html.includes('src="./Lyrics/main.js"'))throw Error('Integrated lyrics assets are not linked');
if(!html.includes('alpha:true')||!html.includes('gl.clearColor(0,0,0,0)'))throw Error('Flower canvas must preserve transparency for the lyric layer');
if(html.includes('youtube.com')||html.includes('yt-player'))throw Error('Obsolete YouTube embed remains in the flower page');
if(!lyricsHtml.includes('class="lyrics-standalone"')||!lyricsHtml.includes('src="./main.js"'))throw Error('Standalone Lyrics preview is incomplete');
if(!lyricsCss.includes('body.lyrics-standalone #viewport'))throw Error('Standalone Lyrics layout is missing');
if(!lyricsCss.includes('width: max-content;'))throw Error('Lyrics should remain a continuous horizontal backdrop');
if(!lyricsCss.includes('white-space: pre;'))throw Error('Lyric phrases must stay on a single line');
if(!lyricsCss.includes('flex-wrap: nowrap;'))throw Error('Lyric tokens must not wrap into extra rows');
if(!lyricsCss.includes('overflow-wrap: normal;'))throw Error('Long lyric phrases must pan horizontally, not break');
if(!lyricsCss.includes('opacity: 1;'))throw Error('Lyrics must render at full opacity');
if(lyricsCss.includes('opacity: 0.88;')||lyricsCss.includes('opacity: 0.76;')||lyricsCss.includes('opacity: 0.85;'))throw Error('Background lyric rows must not be dimmed');
if(!lyricsCss.includes('filter: none;'))throw Error('Background lyrics must not be blurred');
if(!lyricsJs.includes('const MAX_VISIBLE_LINE_CHARS = 20;'))throw Error('Mobile-safe lyric line limit is missing');
if(!lyricsJs.includes('item.text.length > MAX_VISIBLE_LINE_CHARS'))throw Error('Lyric line length guard is missing');
if(!lyricsJs.includes('const cursorScreenX = (cursorAbsX * targetCamScale) + baseCamX;'))throw Error('Camera must follow the typing cursor instead of scrolling text independently');
if(!lyricsJs.includes('if (cursorScreenX > rightLimit)'))throw Error('Camera cursor framing is missing');
if(lyricsJs.includes('activeCodeScroll')||lyricsJs.includes('CAMERA_X_ANCHORS'))throw Error('Independent lyric line scrolling should be removed');
if(!lyricsJs.includes('cameraGroup.typingTime'))throw Error('Grouped lyric lines must preserve their original zoom timing');
for(const phrase of ['Do you think I have', 'forgotten?', "something 'bout you", "that now I can't", 'I think about you', 'About you']){
 if(!lyricsJs.includes(phrase))throw Error('Missing lyric phrase: '+phrase);
}
if(!lyricsCss.includes('font-size: clamp(22px, 5vw, 46px)'))throw Error('Lyrics must use larger cinematic typography');
if(!lyricsCss.includes('display: none;'))throw Error('A full-screen black curtain must not hide the flower');
if(!lyricsJs.includes("new URL('./assets/about_you.mp3', document.currentScript.src)"))throw Error('Local MP3 path is not resolved from the Lyrics folder');
if(!lyricsJs.includes('TAP ANYWHERE FOR SOUND'))throw Error('Autoplay fallback hint is missing');
if(!lyricsJs.includes("window.addEventListener('pointerdown', unlockAudio"))throw Error('Touch-to-start audio fallback is missing');
if(!lyricsJs.includes('const CAMERA_ANCHORS = [')||!lyricsJs.includes('viewH * lyricAnchor'))throw Error('Lyric camera focus positions are missing');
if(!lyricsJs.includes('zoomIn * 0.28')||!lyricsJs.includes('zoomOut * 0.18'))throw Error('Cinematic zoom in/out pulse is missing');
if(!lyricsJs.includes('Math.exp(-dt * 4.0)'))throw Error('Camera zoom should use smooth easing');
for(const asset of ['about_you.mp3','css3.png','html5.png','js.png','mp3.jpeg']){
 const file=new URL('../public/Lyrics/assets/'+asset,import.meta.url);
 if(!fs.existsSync(file)||fs.statSync(file).size===0)throw Error('Missing Lyrics asset: '+asset);
}
if(fs.statSync(new URL('../public/Lyrics/assets/about_you.mp3',import.meta.url)).size<100000)throw Error('MP3 asset is unexpectedly small');

if(!html.includes('uniform vec3 uSceneCamera;'))throw Error('WebGL flower is not connected to the shared scene camera');
if(!html.includes('clipPos=clipPos*uSceneCamera.z+uSceneCamera.xy'))throw Error('Flower shader does not apply the shared camera transform');
if(!html.includes('gl.uniform3f(sceneCameraLoc,sceneCamera.x,sceneCamera.y,sceneCamera.scale)'))throw Error('Flower renderer does not receive the lyric camera transform');
if(!lyricsJs.includes('window.__flowerSceneCamera = { x: 0, y: 0, scale: 1 }'))throw Error('Shared camera state is not initialized');
if(!lyricsJs.includes('window.__flowerSceneCamera.x = (2 * finalCamX'))throw Error('Lyrics camera translation is not synchronized with the flower');
if(!lyricsJs.includes('flowerSafeLeft = viewW * 0.24')||!lyricsJs.includes('flowerSafeBottom = viewH * 0.78'))throw Error('Flower camera visibility bounds are missing');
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
