# IMGENGINE Native Benchmarking

## TurboJPEG workspace probe

Use the cached Ubuntu 24.04 native C container with the C source root as the working directory. The [standalone C17 probe](../imgengine/tests/benchmark/turbojpeg_workspace.c) uses synthetic pixels only. It links the static archive for GNU linker wrapping within this executable. No runtime hook or extra production dependency is installed. Check the archive and allocator imports again after toolchain changes.

```bash
set -euo pipefail
archive=$(gcc -print-file-name=libturbojpeg.a)
test -f "$archive"
sha256sum "$archive"
nm -u "$archive" | awk '$NF ~ /^(malloc|calloc|free|realloc|aligned_alloc|posix_memalign|mmap|munmap)$/ {print $NF}' | sort | uniq -c
compile_workspace() {
  "$@" -std=c17 -Wall -Wextra -Werror tests/benchmark/turbojpeg_workspace.c \
    "$archive" -Wl,--wrap=malloc,--wrap=calloc,--wrap=free -lm -o /work/workspace
}
compile_workspace gcc -O2
/work/workspace >/work/clean.csv
/work/workspace --faults >/work/retry.csv
cmp /work/clean.csv /work/retry.csv
compile_workspace gcc -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 /work/workspace --faults >/work/asan.csv
cmp /work/clean.csv /work/asan.csv
compile_workspace clang -O1 -g -fsanitize=thread
TSAN_OPTIONS=halt_on_error=1 /work/workspace --faults >/work/tsan.csv
cmp /work/clean.csv /work/tsan.csv
```

The six geometries include odd dimensions and transposed rectangles. Each uses baseline and progressive JPEGs at 4:4:4, 4:2:0 and grayscale (CSV code 400). The fixed arrays use 48 MiB plus 2,048 bytes for input, output and reference storage. A separate 1,024-slot table fails on overflow or unknown free. The single-threaded probe checks every release and requires zero outstanding allocations after each handle destruction. It measures requested sizes of successful allocations. The repeated decoder peak includes a fresh header read. The `peak_slots` column reports the largest simultaneous allocation count across the measured stages.

Fault mode rejects handle creation, denies all allocations during compression and decoding, and retries on the same handles. It also rejects one decoder allocation. The codec can recover by requesting a smaller pool. Successful recovery and repeated requests must match the clean JPEG and decoded pixels byte for byte. The prebuilt archive lacks sanitizer instrumentation. Sanitizers cover the driver and intercepted allocations, and the single-thread run does not test concurrent codec use.

On Ubuntu 24.04.5 x86-64 with GCC 13.3, `libturbojpeg0-dev` version `1:2.1.5-2ubuntu2`, archive SHA-256 was `30200991a5a6262d83ebd4c44f96e6d1ff838cd01141eceb4a97934855444044`. The inspected allocation imports were malloc, calloc and free. The 36 rows plus header produced SHA-256 `a35124ca6b2d14588bd23f16b470daa1ba967ffeec5f0941143084ee0b3975ef`. Recheck the [workspace measurements](P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#core-01-turbojpeg-workspace) on other builds.

A temporary driver compared the same archive with and without the three wrappers. It warmed a cached encoder and decoder and timed 5,000 cycles per process with the thread CPU clock. Each cycle filled 32 × 32 RGB with the low byte of the byte index times 37, encoded baseline 4:4:4, read the header and decoded. Eleven pairs alternated execution order. Plain median was 59,884 ns per cycle (55,742–63,206) and wrapped median was 59,090 ns (54,477–61,693). The ranges overlap. These observations establish no speedup. The diagnostic adds no work to shipped request paths.

A separate compatibility check used one baseline and one progressive compressor and a common decoder across all 36 cases. The archive and Ubuntu `libturbojpeg.so.0` (SHA-256 `07bb6a485014c8852750d5eef647aecb2a59edfa993ac598e874634b76e66d41`) produced matching digests for the concatenated synthetic JPEG lengths, JPEGs and decoded RGB. This verifies the sample outputs only. Dynamic allocator behavior remains unmeasured.

**Mode switch warning.** With one compressor for both modes, a synthetic 1 × 1 sequence of baseline 4:4:4, progressive 4:4:4 and baseline 4:2:0 produced a 285-byte third JPEG that both codec builds warned was incomplete during decode. A fresh decoder also reproduced the warning. The checked-in probe uses a fresh handle per case and repeats that case on the same handle. Production does not request progressive compression. Before adding that option, reproduce the transition on the intended build and verify mode isolation.

## Reservation counter cost

In the cached Ubuntu 24.04 C container, mount the current native tree at `/src/imgengine` and an archive of `1463a3a95472773fc7101aa3ab764d9fcabea882` extracted under `/work/imgengine`. Use the same [driver](../imgengine/tests/benchmark/reservation_bench.c) for both. The benchmark warms the peak at 4,096 bytes, times two million single-threaded reserve/release pairs of 1–4,096 bytes using thread CPU time and requires zero outstanding bytes.

```bash
set -euo pipefail
for tree in /work /src; do
  cd "$tree/imgengine"
  gcc -O2 -Wall -Werror -Wextra -std=c17 -Iinclude \
    /src/imgengine/tests/benchmark/reservation_bench.c src/memory/slab_lifecycle.c \
    -o "/work/measure${tree##*/}"
done
for i in {1..11}; do
  if ((i % 2)); then order="work src"; else order="src work"; fi
  for tree in $order; do
    printf '%s ' "$tree"
    "/work/measure$tree"
  done
done
```

On 14 December 2026, GCC 13.3 x86-64 in Docker Desktop gave a median 29.099 ns per pair on the parent (25.750–35.243) and 29.352 ns with peak and overflow tracking (23.771–38.875). The observed difference was 0.253 ns. Ranges overlap. Other verification was active on the host. This isolates steady-state accounting and excludes allocation, new peaks, rejected additions and contention. Do not extrapolate to request latency, CPU capacity or a product budget.

**Status:** implemented baseline harness; performance gates are planned after repeated measurements on a controlled Linux runner.

## Measurement Contract

`bench_lat` is the canonical latency benchmark. It reports separately prepared render, decode, encode, and cold decode-plus-encode paths. The prepared render metric excludes final encoding and output I/O; it is the only metric relevant to the RFC render-only target. It must never be presented as SaaS end-to-end latency.

The committed `imgengine/photo.jpg` fixture is the baseline input. Every result records its SHA-256, byte length, preset, warm-up count, iteration count, build profile, Git revision, compiler, CMake version, kernel, and CPU topology. Results from different machines are informational only and must not be compared as a regression.

The default profile is `optimized`. Use `--portable-baseline` only to produce a separate `portable-scalar` evidence set; the analyzer rejects attempts to combine profiles into one baseline.

## Run

On the supported Linux environment:

```bash
bash imgengine/scripts/production_benchmark.sh

# Optional scalar-reference comparison; do not mix this evidence into the optimized baseline.
bash imgengine/scripts/production_benchmark.sh --portable-baseline
```

The command creates `imgengine/build/benchmark-results/<UTC timestamp>/` containing environment metadata and human-readable latency and decoder outputs. Keep baseline evidence outside Git, such as CI artifacts or a controlled performance-results store.

Use a fixed CPU governor, an otherwise idle runner, the same container/image, and at least five independent runs before proposing a threshold. Report the median of run-level p95 values, plus the worst p99. Do not run performance gates on shared GitHub-hosted runners.

## CI Policy

PR CI builds benchmark binaries to prevent bit rot, but does not enforce latency thresholds on variable hardware. A dedicated, pinned Linux performance runner publishes evidence and compares only equivalent fixture, build flags, CPU model, microcode/kernel, and compiler combinations. Any optimization change includes before/after evidence, output-correctness regression, and fallback-path coverage.

The regular Linux CI sanitizer job is a correctness prerequisite for performance work. Do not accept a benchmark improvement that relies on undefined behavior, memory leaks, or sanitizer suppression.

The manual `imgengine-native-performance` GitHub Actions workflow runs only on a self-hosted runner labelled `linux`, `x64`, and `imgengine-perf`; it uploads raw evidence for 90 days. Never add `ubuntu-latest` as a fallback runner.

## Performance Runner Standard

1. Provision Ubuntu with the native toolchain from [Native Development](NATIVE_DEVELOPMENT.md), a fixed `performance` CPU governor, and no concurrent benchmark workloads. `check_benchmark_host.sh --strict` enforces this before workflow execution.
2. Register it as a repository runner with the `imgengine-perf` label and restrict workflow-dispatch permission to performance owners.
3. Record CPU model, microcode, kernel, governor, turbo/boost policy, compiler, CMake, fixture hash, Git revision, and Git cleanliness for every run; the harness writes this to `environment.txt` and `preflight.txt`.
4. Trigger `imgengine-native-performance` once with five samples for the same revision. The workflow runs strict preflight before every sample, writes `baseline-summary.json`, and retains the complete evidence artifact.
5. Review output-correctness and scalar/SIMD regression evidence before accepting any performance improvement. Add a threshold only after this baseline is stable.

## Baseline Analysis

The workflow writes `baseline-summary.json` automatically. To analyze previously retained evidence manually, pass five or more extracted run directories to the analyzer:

```bash
python3 imgengine/scripts/analyze_benchmark_baseline.py run-1 run-2 run-3 run-4 run-5 \
  --output proposed-baseline.json
```

The analyzer rejects dirty worktrees, missing strict-governor evidence, and any mismatch in revision, fixture, preset, sample counts, compiler, CMake version, or CPU model. Its output reports `median_run_p95_ms` and `worst_run_p99_ms` for the prepared-render stage. Review and approve this JSON as a baseline record before encoding an enforceable regression threshold.

## Current Boundaries

- The `<2 ms` target applies only to the explicitly defined 4K prepared render benchmark, not the default photo fixture or cold path.
- Decoder timing is diagnostic; it includes decoder-library behavior and is not a SIMD-kernel claim.
- `perf.sh` remains a Linux diagnostic tool for CPU profiling after a reproducible baseline identifies a regression.
