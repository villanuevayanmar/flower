#!/usr/bin/env sh
set -eu

ROOT="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
CLANG="${CLANG:-clang}"

"$CLANG" \
  --target=wasm32-unknown-unknown \
  -Oz -flto -fno-builtin \
  -nostdlib \
  -Wl,--no-entry \
  -Wl,--export=build_scene \
  -Wl,--export=get_points_ptr \
  -Wl,--export=get_points_count \
  -Wl,--export=get_lines_ptr \
  -Wl,--export=get_lines_count \
  -Wl,--export-memory \
  -Wl,--initial-memory=8388608 \
  -Wl,--max-memory=16777216 \
  -Wl,-z,stack-size=65536 \
  -Wl,--strip-all \
  "$ROOT/src/sunflower.c" \
  -o "$ROOT/public/sunflower.wasm"

printf 'Built %s\n' "$ROOT/public/sunflower.wasm"
