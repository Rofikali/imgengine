#!/usr/bin/env bash
# Run on the Docker orchestration host from a clean CI checkout.
set -euo pipefail
phase=${1:-}
case "$phase" in
    c-only|c-then-rust) ;;
    *) echo "Expected c-only or c-then-rust" >&2; exit 64 ;;
esac

revision=$(git rev-parse HEAD)
c=(docker compose -f infra/docker-compose.native-c.yml)
"${c[@]}" build c-only
if [[ "$phase" == c-only ]]; then
    "${c[@]}" run --rm --no-deps -e IMGENGINE_SOURCE_SHA="$revision" c-only
    exit 0
fi

evidence=$(mktemp -d)
name="imgengine-c-check-${evidence##*/}"
cleanup() {
    docker rm "$name" >/dev/null 2>&1 || true
    rm -rf -- "$evidence"
}
trap cleanup EXIT
"${c[@]}" run --no-deps --name "$name" -e IMGENGINE_SOURCE_SHA="$revision" c-only
docker cp "$name:/work/native-sdk.tar.gz" "$evidence/native-sdk.tar.gz"
native_hash=$(sha256sum "$evidence/native-sdk.tar.gz" | cut -d ' ' -f 1)
if [[ "${IMGENGINE_TEST_SDK_API:-}" == 1 ]]; then
    RUNNER_TEMP="$evidence" IMGENGINE_NATIVE_SOURCE_SHA="$revision" IMGENGINE_NATIVE_SHA256="$native_hash" \
        bash infra/scripts/check-rust-sdk.sh
    exit 0
fi
docker compose -f infra/docker-compose.native-rust.yml build rust-only
docker compose -f infra/docker-compose.native-rust.yml run --rm --no-deps \
    -e IMGENGINE_NATIVE_SOURCE_SHA="$revision" -e IMGENGINE_NATIVE_SHA256="$native_hash" \
    --volume "$evidence/native-sdk.tar.gz:/input/native-sdk.tar.gz:ro" rust-only
