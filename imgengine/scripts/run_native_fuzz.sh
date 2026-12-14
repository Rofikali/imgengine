#!/usr/bin/env bash
# Bounded local/Docker campaigns. The separate timed CI campaigns stay randomized.
set -euo pipefail
build="${1:?expected fuzz build directory}"
source_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
validator="${IMGENGINE_FUZZ_RUNS:-10000}"
decoder="${IMGENGINE_FUZZ_RUNS:-50000}"
for count in "$validator" "$decoder"; do
    if [[ ! "$count" =~ ^[1-9][0-9]{0,5}$ ]] || (( count > 100000 )); then
        echo "IMGENGINE_FUZZ_RUNS must be 1..100000" >&2
        exit 64
    fi
done

# Never mutate the source fixtures or reuse a previous run's generated corpus.
corpus="$(mktemp -d "$build/decoder-corpus.XXXXXXXX")"
trap 'rm -rf -- "$corpus"' EXIT
camera="$source_dir/tests/fixtures/cc0_camera_landscape.jpg"
convert "$camera" -resize '16x16!' -strip "$corpus/rgb.jpg"
convert "$camera" -resize '32x32!' -strip -colorspace CMYK -interlace Plane "$corpus/cmyk.jpg"
convert "$camera" -resize '16x16!' -strip -interlace PNG "PNG8:$corpus/indexed.png"
printf '%s' 'iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAIAAACQd1PeAAAADElEQVR4nGP4z8AAAAMBAQDJ/pLvAAAAAElFTkSuQmCC' \
    | base64 --decode > "$corpus/red.png"
test "$(wc -c < "$corpus/red.png")" -eq 69

LLVM_PROFILE_FILE="$build/input-validator-%p.profraw" \
    "$build/fuzz_input_validator" -seed=194 -runs="$validator" -max_len=4096
LLVM_PROFILE_FILE="$build/decoder-%p.profraw" \
    "$build/fuzz_decoder" -seed=194 -runs="$decoder" -max_len=1048576 "$corpus"
