#!/bin/bash
set -eu
cd "$(dirname "$0")/.."
test_dir=$(mktemp -d "${TMPDIR:-/tmp}/nuvio-detail-tv-cast.XXXXXX")
trap 'rm -rf "$test_dir"' EXIT
export NUVIO_DADOS="$test_dir/data"
mkdir -p "$NUVIO_DADOS"
sources=()
for source in src/*.c src/dts/*.c; do
  if [ "$source" != src/main.c ] && [ "$source" != src/detail.c ]; then sources+=("$source"); fi
done
cc "${sources[@]}" tests/detail_tv_cast.c -Isrc -o "$test_dir/test" -O0 \
  $(pkg-config --cflags --libs sdl2 SDL2_image SDL2_ttf glesv2 egl zlib) \
  -lm -lpthread -ldl
xvfb-run -a "$test_dir/test"
