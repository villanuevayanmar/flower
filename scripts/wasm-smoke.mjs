import fs from 'node:fs';

const bytes = fs.readFileSync(new URL('../public/sunflower.wasm', import.meta.url));
const { instance } = await WebAssembly.instantiate(bytes, {});
const api = instance.exports;
const required = ['memory', 'build_scene', 'get_points_ptr', 'get_points_count', 'get_lines_ptr', 'get_lines_count'];
for (const name of required) {
  if (!(name in api)) throw new Error(`Missing WebAssembly export: ${name}`);
}

api.build_scene();
const pointsCount = api.get_points_count();
const linesCount = api.get_lines_count();
const pointsPtr = api.get_points_ptr() >>> 2;
const linesPtr = api.get_lines_ptr() >>> 2;
const memory = new Float32Array(api.memory.buffer);
const points = memory.subarray(pointsPtr, pointsPtr + pointsCount * 8);
const lines = memory.subarray(linesPtr, linesPtr + linesCount * 8);

if (pointsCount < 20000) throw new Error(`Unexpectedly few points: ${pointsCount}`);
if (linesCount < 1000 || linesCount % 2 !== 0) throw new Error(`Unexpected line vertex count: ${linesCount}`);
for (const [name, values] of [['points', points], ['lines', lines]]) {
  for (let i = 0; i < values.length; i++) {
    if (!Number.isFinite(values[i])) throw new Error(`${name} contains a non-finite value at ${i}`);
  }
}

console.log(`WASM smoke test passed: ${pointsCount.toLocaleString()} point vertices, ${linesCount.toLocaleString()} line vertices, ${(bytes.length / 1024).toFixed(1)} KiB module.`);
