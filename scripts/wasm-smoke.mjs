import fs from 'node:fs';
const bytes=fs.readFileSync(new URL('../public/flower.wasm',import.meta.url));
const {instance}=await WebAssembly.instantiate(bytes,{});
const api=instance.exports;
for(const n of ['memory','build_scene','get_points_ptr','get_points_count'])if(!(n in api))throw Error('Missing export: '+n);
api.build_scene();
const count=api.get_points_count();
if(count<100000)throw Error('Unexpected point count: '+count);
const start=api.get_points_ptr()>>>2;
const points=new Float32Array(api.memory.buffer,start,count*9);
for(let i=0;i<points.length;i++)if(!Number.isFinite(points[i]))throw Error('Non-finite point value at '+i);
const invalid=[];for(let i=0;i<count;i++)if(points[i*9+8]<0||points[i*9+8]>9){invalid.push({i,tag:points[i*9+8],tuple:Array.from(points.slice(i*9,i*9+9))});if(invalid.length===3)break;}if(invalid.length){console.log('Point-tag diagnostics',invalid);throw Error('Invalid plant-part tags detected');}
console.log('WASM smoke test passed: '+count.toLocaleString()+' points, '+(bytes.length/1024).toFixed(1)+' KiB.');
