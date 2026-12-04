# flower

A point-cloud bouquet with a dominant golden-yellow palette. Three open blooms, an unopened bud, curved stems, leaves, raised petal veins, pollen-bearing stamens, and floating pollen are generated in C and compiled to WebAssembly.

The browser renderer supports a full 360-degree drag view. Wind animation uses a slowly changing gust field driving damped spring responses: the stalk bends from its anchored base, flower heads lag and tilt with the wind direction, and leaves flutter and rotate independently. Petal edges flex slightly in the airflow. The motion is intentionally irregular and restrained rather than a repeating wave.

The movement model is inspired by plant biomechanics research on wind-induced bending, stem vibration and damping, flower reorientation, and the separate motion of leaves relative to supporting stems. It is a visual approximation, not a species-calibrated simulation.

## Lyrics scene

The uploaded code-typing animation is organized in `public/Lyrics/`. The Flower page renders the full-screen lyric camera behind a transparent WebGL canvas. The bouquet is fixed at the center of the virtual scene. The WebGL renderer shares the lyric camera's pan and zoom, so the flower moves across the screen naturally as the camera follows each phrase. Camera bounds keep the bouquet in frame. The local MP3 and tab icons are stored in `public/Lyrics/assets/`. The standalone animation can be opened at `/Lyrics/`.

Audio attempts to autoplay. Mobile browsers may block autoplay until the first tap or key press; the page then shows a small prompt. The audio file is served as a public asset with this public repository.

## Build

Requires Clang with the `wasm32-unknown-unknown` target and `wasm-ld`.

```sh
sh ./scripts/build-wasm.sh
```

This compiles `src/flower.c` into `public/flower.wasm`. GitHub Actions rebuilds and commits the compiled module when the C source, build script, or smoke tests change.

## Test

```sh
cc -std=c11 -O2 scripts/native-smoke.c -o /tmp/flower-native-smoke
/tmp/flower-native-smoke
node scripts/wasm-smoke.mjs
```

## Deploy

Vercel serves `public/` as a static site. The precompiled WebAssembly file is committed to the repository, so Vercel does not need a C compiler.
