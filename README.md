# lily

A point-cloud lily bouquet with a dominant golden-yellow palette. Three open blooms, an unopened bud, curved stems, leaves, raised petal veins, pollen-bearing stamens, and floating pollen are generated in C and compiled to WebAssembly.

The browser uses a small WebGL renderer to display the C-generated points. Petals and pollen shimmer subtly, and pointer movement gently changes the viewing angle. The page contains only the flower on a black background.

## Build

Requires Clang with the `wasm32-unknown-unknown` target and `wasm-ld`.

```sh
./scripts/build-wasm.sh
```

This compiles `src/flower.c` into `public/flower.wasm`.

## Test

```sh
cc -std=c11 -O2 scripts/native-smoke.c -o /tmp/lily-native-smoke
/tmp/lily-native-smoke
node scripts/wasm-smoke.mjs
```

## Deploy

Serve `public/` as a static site. The runtime files are `index.html` and `flower.wasm`.
