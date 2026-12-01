# lily

A point-cloud lily bouquet with a dominant golden-yellow palette. Three open blooms, an unopened bud, curved stems, leaves, raised petal veins, pollen-bearing stamens, and floating pollen are generated in C and compiled to WebAssembly.

Each bloom has a green calyx connecting its rear to a dedicated curved stalk. The petal model includes a raised cross-section, a separate shaded underside, and visible edges. The WebGL shader animates a slow continuous breeze from the lower stems through the flower heads.

Drag or swipe horizontally to rotate the bouquet through a full 360-degree view; vertical dragging changes the viewing angle. The motion has light inertia. The page contains only the flower on a black background.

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
