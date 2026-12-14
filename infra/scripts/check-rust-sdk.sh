#!/usr/bin/env bash
# Build only Rust against the verified installed SDK, then use the production
# runtime stage with the resulting binary. Never execute the C builder here.
set -euo pipefail
root=$(mktemp -d)
name="rust-sdk-${root##*/}"
cleanup() {
    docker rm "$name" >/dev/null 2>&1 || true
    rm -rf -- "$root"
}
trap cleanup EXIT
rust=(docker compose -f infra/docker-compose.native-rust.yml)
"${rust[@]}" build rust-only
"${rust[@]}" run --no-deps --pull never --name "$name" -T \
    -e IMGENGINE_NATIVE_SOURCE_SHA -e IMGENGINE_NATIVE_SHA256 -e IMGENGINE_BUILD_API=1 \
    --volume "$RUNNER_TEMP/native-sdk.tar.gz:/input/native-sdk.tar.gz:ro" rust-only
mkdir -p "$root/builder/opt/imgengine/lib" "$root/builder/build/cargo-target/release" "$root/backend"
docker cp "$name:/work/native-install/lib/." "$root/builder/opt/imgengine/lib/"
docker cp "$name:/work/cargo-target/release/imgengine-api-server" "$root/builder/build/cargo-target/release/"
cp backend/docker-entrypoint.sh "$root/backend/"
sed -n '/^FROM ubuntu:24.04 AS runtime$/,$p' backend/Dockerfile > "$root/Dockerfile"
test -s "$root/Dockerfile"
docker buildx build --load --build-context "builder=$root/builder" --tag imgengine-rust-api:ci "$root"
