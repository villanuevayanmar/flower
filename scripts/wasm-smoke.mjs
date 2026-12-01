import fs from 'node:fs';
const bytes=fs.readFileSync(new URL('../public/flower.wasm',import.meta.url));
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
const invalid=[];for(let i=0;i<count;i++)if(points[i*stride+8]<0||points[i*stride+8]>9){invalid.push({i,tag:points[i*stride+8],tuple:Array.from(points.slice(i*stride,i*stride+stride))});if(invalid.length===3)break;}if(invalid.length){console.log('Point-tag diagnostics',invalid,'stride',stride,'pointer',api.get_points_ptr());throw Error('Invalid plant-part tags detected');}
console.log('WASM smoke test passed: '+count.toLocaleString()+' points, '+(bytes.length/1024).toFixed(1)+' KiB.');
