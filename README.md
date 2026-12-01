# lily

## SOL — A Study in Light

A browser-based procedural sunflower. **The flower geometry is generated in C**, compiled to WebAssembly, and rendered as an animated point cloud with WebGL.

Live site: https://lily-yanmar.vercel.app

### What the C code creates

`src/sunflower.c` generates the scene geometry:

- Two layered rings of golden-yellow petals
- A dark, spiral-patterned seed disk
- A curved green stem and two veined leaves
- Fine petal veins and drifting pollen points

The C module exports point and line buffers through WebAssembly memory. The browser reads those buffers and sends them to WebGL. JavaScript is limited to the browser host: loading the module, setting up WebGL, handling pointer input, and running the animation loop.

### Run locally

The compiled WebAssembly module is in `public/`. Serve that directory with any static HTTP server:

```sh
python3 -m http.server 8080 --directory public
```

Open http://localhost:8080.

### Rebuild WebAssembly

You need Clang with the `wasm32-unknown-unknown` target and `wasm-ld`:

```sh
./scripts/build-wasm.sh
```

### Tests

```sh
node scripts/wasm-smoke.mjs
cc -std=c11 -O2 scripts/native-smoke.c -lm -o /tmp/lily-native-smoke
/tmp/lily-native-smoke
```

Both smoke tests check the vertex counts and reject non-finite geometry values.

### Deploy to Vercel

This is a static site with no backend, environment variables, or runtime functions. Configure Vercel to serve the `public/` directory with the **Other** framework preset. The C code is compiled before deployment; Vercel serves the HTML and `.wasm` output.

### Presentation

The page contains only the animated sunflower centered on a pure black background. It has no visible labels, buttons, or navigation.
