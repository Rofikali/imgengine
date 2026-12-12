# Native phase infrastructure — local Docker only

## Local C verification on 11 December 2026

Source `0d974638a1a597b00d73dc3bd076d2ba78fbc7a4` passed the portable Release build, formatting, 16 CTests (including installed ABI consumer and exports), four regression targets, real-image verification and installation. Docker Desktop ran the C-only service on Ubuntu 24.04.5 as UID/GID 10001. The repeat build reused the package layer. A separate Ubuntu container rehashed the exported archive as `965c251f251cc7eb7e302098b916c409286c513452875a07d393689377be1273` and read back the same source revision. The archive is a local regression input. Existing Rust consumer regression can run before C-EXIT. New Rust features require C-EXIT.

The [PR #178 phase check](https://github.com/Rofikali/imgengine/actions/runs/48739278253) passed C-only and Rust consumption and skipped manual combined integration. The CI host invokes `bash infra/scripts/check-native-handoff.sh c-only` or `c-then-rust` to use the same Compose producer and consumer.

Status: configuration candidate, not runtime acceptance. Owner requests separate native C and Rust environments, followed by integration after C acceptance. Scope follows [native-first ADR](../docs/ADR_NATIVE_FIRST_2026-12-11.md). Existing Free frontend, P7 mixed frontend/Rust, P8 simulation and P14 production YAML remain unchanged. The existing imgengine/Dockerfile.verify installs both C and Rust tooling; it is still the authoritative combined verification image, not C-only. The existing backend/Dockerfile builds C + Rust API runtime; do not use it as a C-only dev environment.

| Phase | Compose file / service | Prerequisite | Test |
| --- | --- | --- | --- |
| C only | docker-compose.native-c.yml / c-only | Current reviewed C checkout | Portable C17 Release, format, CTest, ABI consumer, four regression targets, real-image C-only, installed archive |
| Rust consumer | docker-compose.native-rust.yml / rust-only | Previously accepted local C archive, independently recorded full SHA-256 and source SHA | Offline locked Cargo tests for four actual crates, real fixture FFI smoke; no C engine rebuild |
| C + Rust | docker-compose.native-integration.yml / integrated | C-only and Rust consumer gates accepted | Existing verify_linux.sh full normal/C11/ASan/UBSan/sandbox/fuzz/FFI/supervisor/API verification |
| Frontend integration | Future Product Platform | NATIVE-EXIT and separate owner approval | Versioned HTTP or portable WASM contracts, no changes now |

Run only from a clean reviewed repository checkout in Ubuntu on Docker Desktop, not Windows host. Use committed synthetic fixtures; no credentials or customer files. Build steps fetch Ubuntu packages and locked Cargo dependencies, test containers run without external network, non-root UID 10001, all capabilities dropped, no ports or persistent host mounts by default. The writable container layer stores build/test outputs, not production data. The limits (4 GiB, 2 CPUs, 256 PIDs) are initial developer bounds, not measured deployment capacity. Existing Python3 is needed by CMake/test tooling, not a production backend. Rust-only contains a linker driver (GCC) but not native engine C source or CMake; fixtures required by Rust tests are copied. No new Python scripts, Node, Nuxt, Redis, DB, Caddy or paid service.

## Phase 1: C-only
From repository root in Ubuntu shell (Docker CLI/Compose already available):
```sh
git status --short
git rev-parse HEAD
docker compose -f infra/docker-compose.native-c.yml build c-only
docker compose -f infra/docker-compose.native-c.yml run --no-deps --name imgengine-c-check -e IMGENGINE_SOURCE_SHA="$(git rev-parse HEAD)" c-only
# Only after successful exit, export to a fresh directory outside repository:
mkdir -p "$HOME/imgengine-native-evidence"
out="$(mktemp -d "$HOME/imgengine-native-evidence/c-only.XXXXXX")"
docker cp imgengine-c-check:/work/native-sdk.tar.gz "$out/native-sdk.tar.gz"
sha256sum "$out/native-sdk.tar.gz"
docker rm imgengine-c-check
```
Record successful exit, exact checkout SHA, archive checksum and tool/container environment in evidence. Source SHA is supplied by the operator; it is not independently attested by the archive. Do not export on failed tests. Do not reuse a stale container; inspect and remove only the named stopped test container if needed. The archive is an installed local verification input, NOT a release candidate, signature, SBOM or approved redistribution.

## Phase 2: Rust-only against verified C
New Rust feature implementation requires C-EXIT per the [roadmap](../docs/NATIVE_FIRST_ENGINEERING_ROADMAP.md). Existing Rust consumer regression and CI checks may run earlier; they are not a phase-transition authorization.
After C acceptance, record the original C source SHA and expected checksum outside the archive. Set NATIVE_ARCHIVE to the absolute path of that approved file, NATIVE_SHA256 to the independently recorded 64 hex checksum, NATIVE_SOURCE_SHA to the accepted 40 hex revision. Never trust a checksum obtained from an unknown archive; never extract third-party/unreviewed archives. The Rust checkout can advance without rebuilding C, but compatibility must pass.
```sh
docker compose -f infra/docker-compose.native-rust.yml build rust-only
docker compose -f infra/docker-compose.native-rust.yml run --rm --no-deps \
  -e IMGENGINE_NATIVE_SHA256="${NATIVE_SHA256:?set approved hash}" \
  -e IMGENGINE_NATIVE_SOURCE_SHA="${NATIVE_SOURCE_SHA:?set accepted C revision}" \
  --volume "${NATIVE_ARCHIVE:?set absolute approved archive path}:/input/native-sdk.tar.gz:ro" rust-only
```
A missing/wrong hash or revision must fail before Cargo tests. Record exact Rust SHA and C artifact hash, ABI/lifetime/status results and per-crate tests. Do not label Rust safety as proof of C memory safety.

## Phase 3: combined
```sh
docker compose -f infra/docker-compose.native-integration.yml build integrated
docker compose -f infra/docker-compose.native-integration.yml run --rm --no-deps integrated
```
Existing full Linux verifier owns integrated testing. Build/cache/registry and apt inputs remain mutable except Cargo locks; no hermetic or reproducible build claim. For resource/TSan/performance/release tests use the existing separately governed lanes. No public API exposure, Caddy, image push, package publish, tag or deploy.

## GitHub Actions
[Native phase verification](../.github/workflows/native-phase-verification.yml) is a supplementary workflow: PRs changing these lane definitions validate Compose syntax then execute C-only and the Rust consumer against the generated local archive; manual dispatch selects config-only, c-only, c-then-rust or integrated. No release/upload/deployment action. The existing required main CI remains unchanged and can still run frontend jobs on policy/mixed changes. Do not declare focused verification a substitute for required checks; future trusted-base native-only CI scope selection is separate work. Actual Docker tests must be recorded by exact head/run; static YAML inspection is not runtime evidence. Rollback by reverting only the new lane files and linked notes, without deleting historical or production environments.
