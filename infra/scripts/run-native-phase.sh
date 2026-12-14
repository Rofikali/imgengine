#!/usr/bin/env bash
# Local, bounded verification lanes. Each invocation uses a fresh container.
set -euo pipefail
umask 022
source_dir=/src/imgengine
build_dir=/work/native-build
stage=/work/native-install
archive=/work/native-sdk.tar.gz
fixture=/src/imgengine/tests/fixtures/cc0_camera_landscape.jpg

require_sha() {
    [[ "$1" =~ ^[0-9a-f]{40}$ ]] || { echo "Expected a full source commit SHA" >&2; exit 64; }
}

case "${1:-}" in
    c-only)
        require_sha "${IMGENGINE_SOURCE_SHA:-}"
        if command -v cargo >/dev/null || command -v rustc >/dev/null; then
            echo "C-only lane unexpectedly contains a Rust toolchain" >&2
            exit 1
        fi
        test ! -e "$build_dir"
        test ! -e "$stage"
        test ! -e "$archive"
        cmake -S "$source_dir" -B "$build_dir" -G Ninja \
            -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_LIBDIR=lib \
            -DIMGENGINE_PORTABLE_BASELINE=ON -DIMGENGINE_LTO=OFF \
            -DIMGENGINE_BENCH=OFF -DIMGENGINE_ENABLE_DSL_CODEGEN=OFF \
            -DBUILD_TESTING=ON
        cmake --build "$build_dir" --target format-check
        cmake --build "$build_dir" --parallel 2
        ctest --test-dir "$build_dir" --output-on-failure
        cmake --build "$build_dir" --target regression_security regression_geometry regression_progressive regression_output_format
        bash "$source_dir/tests/abi/real_image_verification.sh" "$build_dir" "$source_dir" c-only
        cmake --install "$build_dir" --prefix "$stage"
        test -f "$stage/include/imgengine/api/v1/imgengine.h"
        test -f "$stage/lib/libimgengine.so"
        ldd "$stage/lib/libimgengine.so"
        ! ldd "$stage/lib/libimgengine.so" | grep -q 'not found'
        printf '%s\n' "$IMGENGINE_SOURCE_SHA" > "$stage/source-revision.txt"
        tar -czf "$archive" -C "$stage" .
        sha256sum "$archive"
        echo "C-only verification complete; local test artifact (not a release)."
        ;;
    rust-only)
        require_sha "${IMGENGINE_NATIVE_SOURCE_SHA:-}"
        [[ "${IMGENGINE_NATIVE_SHA256:-}" =~ ^[0-9a-f]{64}$ ]] || {
            echo "A reviewed native artifact SHA-256 is required" >&2
            exit 64
        }
        test -f /input/native-sdk.tar.gz
        test ! -e "$stage"
        printf '%s  %s\n' "$IMGENGINE_NATIVE_SHA256" /input/native-sdk.tar.gz | sha256sum --check --strict
        # Only accept an owner-reviewed archive exported by the C lane.
        mkdir "$stage"
        tar -xzf /input/native-sdk.tar.gz -C "$stage" --no-same-owner
        test "$(cat "$stage/source-revision.txt")" = "$IMGENGINE_NATIVE_SOURCE_SHA"
        test -f "$stage/include/imgengine/api/v1/imgengine.h"
        test -f "$stage/lib/libimgengine.so"
        grep -Eq '^#define IMGENGINE_ABI_VERSION 1u[[:space:]]*$' "$stage/include/imgengine/api/v1/imgengine.h"
        readelf -d "$stage/lib/libimgengine.so" | grep -F '(SONAME)' | grep -F '[libimgengine.so.1]'
        export LD_LIBRARY_PATH="$stage/lib"
        export RUSTFLAGS="-L native=$stage/lib"
        ldd "$stage/lib/libimgengine.so"
        ! ldd "$stage/lib/libimgengine.so" | grep -q 'not found'
        # No C source or CMake build in this image. The same reviewed library is
        # consumed by all Rust tests, even if the Rust checkout changes later.
        test ! -e "$source_dir/CMakeLists.txt"
        for crate in imgengine imgengine-ffi-smoke imgengine-supervisor imgengine-api; do
            cargo test --locked --offline --manifest-path "/src/backend/$crate/Cargo.toml"
        done
        cargo run --locked --offline --manifest-path /src/backend/imgengine-ffi-smoke/Cargo.toml -- "$fixture" /work/rust-smoke.jpg 1
        test -s /work/rust-smoke.jpg
        if [[ "${IMGENGINE_BUILD_API:-}" == 1 ]]; then
            cargo build --locked --offline --release --manifest-path /src/backend/imgengine-api/Cargo.toml \
                --bin imgengine-api-server
        fi
        echo "Rust-only consumer verification complete against supplied C artifact."
        ;;
    integrated)
        # Rebuild from the current C/Rust checkout and exercise the existing full
        # Linux verifier rather than introducing a competing acceptance suite.
        IMGENGINE_SOURCE_DIR="$source_dir" IMGENGINE_VERIFY_BUILD_ROOT=/work/integration \
            IMGENGINE_VERIFY_JOBS=2 IMGENGINE_VERIFY_C23=ON \
            bash "$source_dir/scripts/verify_linux.sh"
        ;;
    *)
        echo "Usage: run-native-phase {c-only|rust-only|integrated}" >&2
        exit 64
        ;;
esac
