#!/usr/bin/env bash
set -euo pipefail

mode=all
if [[ $# -eq 1 && "$1" == c-only ]]; then
    mode=c-only
elif [[ $# -ne 0 ]]; then
    echo "Usage: verify_linux.sh [c-only]" >&2
    exit 64
fi

source_dir="${IMGENGINE_SOURCE_DIR:-$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)}"
build_root="${IMGENGINE_VERIFY_BUILD_ROOT:-${source_dir}/build-linux-verify}"
jobs="${IMGENGINE_VERIFY_JOBS:-$(nproc)}"
fuzz_runs="${IMGENGINE_FUZZ_RUNS:-5000}"

configure() {
    local build_dir="$1"
    shift
    cmake -S "$source_dir" -B "$build_dir" -G Ninja \
        -DCMAKE_BUILD_TYPE=Debug \
        -DIMGENGINE_BENCH=OFF \
        -DIMGENGINE_LTO=OFF \
        "$@"
}

run_ctest() {
    local build_dir="$1"
    cmake --build "$build_dir" --parallel "$jobs"
    ctest --test-dir "$build_dir" --output-on-failure
    cmake --build "$build_dir" --target regression_security regression_geometry regression_progressive regression_output_format
}

run_rust_ffi_smoke() {
    local build_dir="$1"
    LD_LIBRARY_PATH="$build_dir${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" \
    RUSTFLAGS="-L native=$build_dir" \
        cargo test --quiet --manifest-path "$source_dir/../backend/imgengine/Cargo.toml"
    LD_LIBRARY_PATH="$build_dir${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" \
    RUSTFLAGS="-L native=$build_dir" \
        cargo run --quiet --manifest-path "$source_dir/../backend/imgengine-ffi-smoke/Cargo.toml"
    LD_LIBRARY_PATH="$build_dir${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" \
    RUSTFLAGS="-L native=$build_dir" \
        cargo test --quiet --manifest-path "$source_dir/../backend/imgengine-ffi-smoke/Cargo.toml"
}

run_rust_supervisor() {
    local build_dir="$1"
    local workspace_root="$build_dir/supervisor-workspaces"
    local output="$build_dir/supervisor-smoke.jpg"
    LD_LIBRARY_PATH="$build_dir${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" \
    RUSTFLAGS="-L native=$build_dir" \
        cargo test --quiet --manifest-path "$source_dir/../backend/imgengine-supervisor/Cargo.toml"
    LD_LIBRARY_PATH="$build_dir${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" \
    RUSTFLAGS="-L native=$build_dir" \
        cargo run --quiet --manifest-path "$source_dir/../backend/imgengine-supervisor/Cargo.toml" \
        --bin imgengine-supervisor -- \
        "$source_dir/photo.jpg" "$output" "$workspace_root"
    identify -format '%m %wx%h' "$output"
    test -d "$workspace_root"
    test -z "$(find "$workspace_root" -mindepth 1 -print -quit)"
}

run_rust_api() {
    local build_dir="$1"
    LD_LIBRARY_PATH="$build_dir${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" \
    RUSTFLAGS="-L native=$build_dir" \
        cargo test --quiet --manifest-path "$source_dir/../backend/imgengine-api/Cargo.toml"
}

rm -rf "$build_root"
mkdir -p "$build_root"

configure "$build_root/normal"
cmake --build "$build_root/normal" --target format-check
run_ctest "$build_root/normal"
if [[ "$mode" == all ]]; then
    run_rust_ffi_smoke "$build_root/normal"
    run_rust_supervisor "$build_root/normal"
    run_rust_api "$build_root/normal"
fi
bash "$source_dir/tests/abi/real_image_verification.sh" "$build_root/normal" "$source_dir" "$mode"

# C17 is the release baseline. Keep the pre-M0 C11 core as a separate
# compatibility regression so C17-only language features cannot accidentally
# leak into the public ABI or portable core without an explicit decision.
configure "$build_root/c11-compat" -DIMGENGINE_C11_COMPATIBILITY=ON
run_ctest "$build_root/c11-compat"

configure "$build_root/asan" -DIMGENGINE_SANITIZE=ON
ASAN_OPTIONS="detect_leaks=1:halt_on_error=1" \
UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1" \
    run_ctest "$build_root/asan"
ASAN_OPTIONS="detect_leaks=1:halt_on_error=1" \
UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1" \
    bash "$source_dir/tests/abi/real_image_verification.sh" "$build_root/asan" "$source_dir" c-only

configure "$build_root/sandbox" -DIMGENGINE_SANDBOX=ON
cmake --build "$build_root/sandbox" --parallel "$jobs"
ctest --test-dir "$build_root/sandbox" -R '^sandbox_lifecycle$' --output-on-failure

CC=clang configure "$build_root/fuzz" \
    -DCMAKE_C_COMPILER=clang \
    -DIMGENGINE_FUZZ=ON \
    -DIMGENGINE_COVERAGE=ON
cmake --build "$build_root/fuzz" --target fuzz_input_validator fuzz_decoder --parallel "$jobs"
LLVM_PROFILE_FILE="$build_root/fuzz/input-validator-%p.profraw" \
    "$build_root/fuzz/fuzz_input_validator" -runs="$fuzz_runs" -max_len=4096
LLVM_PROFILE_FILE="$build_root/fuzz/decoder-%p.profraw" \
    "$build_root/fuzz/fuzz_decoder" -runs="$fuzz_runs" -max_len=1048576

echo "Linux verification passed: $build_root"
