#!/usr/bin/env sh
set -eu
ROOT="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
CLANG="${CLANG:-clang}"
"$CLANG" --target=wasm32-unknown-unknown -Oz -flto -fno-builtin -nostdlib \
  -Wl,--no-entry -Wl,--export=build_scene -Wl,--export=get_points_ptr \
  -Wl,--export=get_points_count -Wl,--export=get_points_stride -Wl,--export-memory \
  -Wl,--initial-memory=16777216 -Wl,--max-memory=33554432 \
  -Wl,-z,stack-size=1048576 -Wl,--strip-all \
  "$ROOT/src/flower.c" -o "$ROOT/public/flower.wasm"
printf 'Built %s\n' "$ROOT/public/flower.wasm"
