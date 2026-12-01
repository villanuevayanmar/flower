# lily

A point-cloud lily bouquet with a dominant golden-yellow palette. Three open blooms, an unopened bud, curved stems, leaves, raised petal veins, pollen-bearing stamens, and floating pollen are generated in C and compiled to WebAssembly.

The browser uses a small WebGL renderer to display the C-generated points. Drag or swipe horizontally to rotate the bouquet through a full 360-degree view; vertical dragging changes the viewing angle. The motion has light inertia. Petals and pollen have a restrained flowing wave. The page contains only the flower on a black background.

## Build

Requires Clang with the `wasm32-unknown-unknown` target and `wasm-ld`.

```sh
sh ./scripts/build-wasm.sh
```

This compiles `src/flower.c` into `public/flower.wasm`. The GitHub Actions workflow rebuilds and commits this file when the C geometry or build script changes.

## Test

```sh
cc -std=c11 -O2 scripts/native-smoke.c -o /tmp/lily-native-smoke
/tmp/lily-native-smoke
node scripts/wasm-smoke.mjs
```

## Deploy

Vercel serves `public/` as a static site. The precompiled WebAssembly file is committed to the repository, so Vercel does not need a C compiler.
