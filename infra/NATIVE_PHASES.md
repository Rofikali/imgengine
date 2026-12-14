# Native phase infrastructure — local Docker only

## Rust-only CI artifact

The [#197 PR consumer](https://github.com/Rofikali/imgengine/actions/runs/49242299504/job/151491613588) and [merged main consumer](https://github.com/Rofikali/imgengine/actions/runs/49242753982/job/151493180468) both verified the following source and inner digest. Offline Cargo tests and HTTP smoke passed with no C rebuild or Nuxt build.

The [first protected main producer](https://github.com/Rofikali/imgengine/actions/runs/49223269912/job/151429632276) ran at `3ff2524fb2959970f91cda2d63878d3867e30ef8`. Artifact `16721324127` has ZIP SHA-256 `0e2aa5fa43c1c100d34c59c74382432c3a6d31c1d600c7913321274d7a7e6370` and inner SDK SHA-256 `5439a06dcc251f1b55df00b7e14b18a144474acf99baa044e92b94a51a32a588`. Compare the consumer log with the inner digest. The earlier local rehearsal used a separate build.

On a main push that selects C, CI installs the tested portable Release build, adds the source revision and uploads the compressed SDK with 30-day retention. The v1 key hashes tracked C file names, modes and Git object IDs except the two native README files and native AGENTS. Change the key version if the portable producer contract changes. Only a successful main push of this repository's CI workflow on the trusted base's first-parent history qualifies. The consumer checks the GitHub ZIP digest and size before reading the tarball. The offline Rust service verifies its SHA-256, embedded source revision, ABI macro, SONAME and dynamic dependencies before Cargo. The API smoke image uses the production runtime stage and the same installed library. A missing or stale SDK blocks Rust. Re-run a matching protected main C producer to restore it. Never source an SDK from a PR or use it as a release artifact.

Local rehearsal on 14 December 2026 used cached Ubuntu 24.04.5 C and Rust Compose images with read-only sources from `72885840963205f4c71491967bc4da1aca065b28` and the candidate Rust consumer script. The C producer passed 16 CTests, four regression targets and real images. Archive SHA-256 `10ab9eb0b1428042cadc62fb116fe262f0e2fdd686099ca4d0cb94947f99de86` passed 48 offline Rust tests, JPEG smoke and the optimized API build. Wrong digest and source each exited 1 before Cargo. The first valid attempt exposed a CRLF header comparison, now tolerant of trailing whitespace. GitHub archive retrieval still needs a real post-merge execution.

## Native verification budgets

Use a cached local image when its inputs match. Reuse dependency layers and fetch only missing inputs when rebuilding. For local C changes, mount the current reviewed C tree read-only on the cached C toolchain and use a fresh writable build root. A stale image cannot establish source evidence. For artifact handoff follow the clean revision and archive procedure below.

The Linux verifier and `make native-fuzz` share `imgengine/scripts/run_native_fuzz.sh`. It uses seed 194, a fresh corpus, a small RGB JPEG, a progressive CMYK JPEG for the four-component fallback, an interlaced indexed PNG and a red PNG. The verifier runs 10,000 input validator iterations and 50,000 decoder iterations. The validator compares decisions with an independent pixel-to-size ratio calculation. The decoder checks balance, exhaustion and block reuse. Instrumenting the linked internal library with `fuzzer-no-link` gives libFuzzer feedback from the decoder itself. Undefined behavior stops these fuzz builds.

For the 14 December calibration on Ubuntu 24.04, Clang 18.1.3 with ASan/UBSan, coverage and these seeds, decoder `cov` rose from 268 at 5,000 runs to 346 at 50,000 in five seconds. The validator stayed at 23 in both samples, so the default doubles its old count while concentrating extra work on decoding. The comparison used the same 1 MiB input ceiling for both targets. Normal validator runs retain 4096 bytes. These counts are fuzz executions and coverage feedback, not distinct tests, line coverage percentages or elapsed-time guarantees. Recalibrate when the corpus or decoding paths change. CI also runs separate randomized campaigns for 30 and 60 seconds.

Run the following from the repository root with the cached native C toolchain and a matching read-only source mount. The optional [C23 checks](../docs/M0_C17_PORTABILITY_AND_WASM_ADR.md#output-and-queue-checks-14-december-2026) require GCC for the output and queue test and Clang for checked arithmetic. Expect the 1–1025 sweep and the `c23_reservation` CTest to pass. Docker CI opts in. A local `IMGENGINE_FUZZ_RUNS` override controls both counts from 1 to 100000.

```sh
docker compose -f infra/docker-compose.native-c.yml run --rm --no-deps --pull never -T \
  -v "${PWD}/imgengine:/src/imgengine:ro" -e IMGENGINE_VERIFY_BUILD_ROOT=/work/verify \
  -e IMGENGINE_VERIFY_C23=ON c-only bash /src/imgengine/scripts/verify_linux.sh c-only
```

For focused C CI, the C-only Compose service runs the archive producer and the Linux verifier with `c-only` and a writable build root under `/work`. For C plus Rust CI, the producer hands the verified archive to the Rust consumer and combined verification exercises both languages.

Both Linux verification modes run a separate sanitized [engine reservation test](../imgengine/src/tests/test_engine_reservations.c) after the ASan CTests. Require the rollback and recovery success message. That probe links allocator and pthread failure wrappers to test startup and JPEG handoff. It forces a failed shrink followed by failed registration, retries and releases both compact and full allocations after shutdown. The installed ABI checks still run independently.

## CORE-01 archive check on 12 December 2026

For allocator commit `7d742d81300d08fcfbf987225fab32193478b088`, the C-only build from a clean checkout reused its cached toolchain and passed format, 16 CTests, all four regression targets, installed ABI checks and real-image verification. The exported archive SHA-256 was `c3c054df0fbb49e05ebe7d9f1f6d0fc3aa8354ce66f54300047aa12cb0fd4e4e`. A second container confirmed the checksum. The cached Rust consumer verified the embedded source revision and passed all 48 tests plus the JPEG smoke invocation offline. Both revisions use backend tree `09daeb9316e3bc62e695c5a247c46dfc1c035105` and identical Rust-only Docker inputs.

## Combined regression on merged PR #178

The separate integrated Compose service passed the full Linux verifier on `0d974638a1a597b00d73dc3bd076d2ba78fbc7a4` on 12 December. Normal C17, C11 compatibility and ASan/UBSan each passed 16/16 CTests and all four regression targets. The verifier also passed the sandbox lifecycle test, existing Rust/FFI/supervisor/API and real-image checks, and two 5,000-run fuzz targets. The container used the configured 4 GiB limit and offline test network policy.

## Local artifact consumer on 12 December 2026

At merged main `0d974638a1a597b00d73dc3bd076d2ba78fbc7a4` the Rust-only service consumed the C archive with SHA-256 `965c251f251cc7eb7e302098b916c409286c513452875a07d393689377be1273`. Ubuntu 24.04.5, UID 10001, Rust/Cargo 1.75.0 and the locked offline dependencies ran 2 library, 1 FFI smoke, 24 supervisor and 21 API tests. The separate FFI invocation produced a nonempty JPEG. Repeating the service with an incorrect expected digest and then an incorrect expected source SHA returned exit 1 in each case before Cargo started.

For repeat verification, run the Compose build from the clean intended source with normal Docker layer caching. The phase images include source, so matching an image tag alone does not establish the revision. The Rust image was absent for this run. Docker reused the base and fetched dependencies for the missing layers. Once built, `docker compose run --pull never --no-deps` used the local phase image with the service's network isolation.

## Local C verification on 11 December 2026

Source `0d974638a1a597b00d73dc3bd076d2ba78fbc7a4` passed the portable Release build, formatting, 16 CTests (including installed ABI consumer and exports), four regression targets, real-image verification and installation. Docker Desktop ran the C-only service on Ubuntu 24.04.5 as UID/GID 10001. The repeat build reused the package layer. A separate Ubuntu container rehashed the exported archive as `965c251f251cc7eb7e302098b916c409286c513452875a07d393689377be1273` and read back the same source revision. The archive is a local regression input. Existing Rust consumer regression can run before C-EXIT. New Rust features require C-EXIT.

The [PR #178 phase check](https://github.com/Rofikali/imgengine/actions/runs/48739278253) passed C-only and Rust consumption and skipped manual combined integration. The CI host invokes `bash infra/scripts/check-native-handoff.sh c-only` or `c-then-rust` to use the same Compose producer and consumer.

The local results above cover all three Compose lanes for the merged PR #178 source. Owner requests separate native C and Rust environments, followed by integration after C acceptance. Scope follows [native-first ADR](../docs/ADR_NATIVE_FIRST_2026-12-11.md). Existing Free frontend, P7 mixed frontend/Rust, P8 simulation and P14 production YAML remain unchanged. The existing imgengine/Dockerfile.verify installs both C and Rust tooling; it is still the authoritative combined verification image, not C-only. The existing backend/Dockerfile builds C + Rust API runtime; do not use it as a C-only dev environment.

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
[Native phase verification](../.github/workflows/native-phase-verification.yml) is a supplementary workflow: PRs changing these lane definitions validate Compose syntax then execute C-only and the Rust consumer against the generated local archive; manual dispatch selects config-only, c-only, c-then-rust or integrated. No release/upload/deployment action. Main and mixed-policy changes retain the required CI gates. The [trusted native CI selector](../docs/CI_SCOPE_02_SELECTION_GATE.md) landed in PR #179. Actual Docker tests must be recorded by exact head/run; static YAML inspection is not runtime evidence. Rollback by reverting only the new lane files and linked notes, without deleting historical or production environments.
