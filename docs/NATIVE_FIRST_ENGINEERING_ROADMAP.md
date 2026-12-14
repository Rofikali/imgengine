# Native-first engineering roadmap — A to Z

**2026-12-11 — Astra native-first execution entry point:** [Master handoff](../docs/ASTRA_NATIVE_FIRST_HANDOFF.md) and [native-first agent skill](../.agents/skills/imgengine-native-first/SKILL.md) are the current startup/continuation instructions for the native program, subject to integration and existing approval rules. Read linked contracts and live status; old frontend-first plans are historical for this phase. CORE-00 / PR #178 reconciliation candidate, then infrastructure and CI scope, C core/ABI/CLI/C SDK, explicit C-EXIT before new Rust features, NATIVE-EXIT before separately approved frontend. Historical C/Rust CI is not acceptance; fresh head checks pending. Preserve Free history, no runtime code, spending or deployment in this documentation change.

**2026-12-11 — INFRA-NATIVE-PHASE-01:** owner requests real separate C-only, Rust artifact-consumer and combined C/Rust Docker lanes. [Native phase runbook](../infra/NATIVE_PHASES.md) governs explicit accepted C artifact checksum/source handoff and future integration. New candidate config/scripts/workflow; existing full CI, Free/P7/P8/P14, backend runtime and deployment rules unchanged. No frontend, public listener, spend, release or local Docker runtime proof. Reconcile exact-head CI before acceptance.

Normative scope: [ADR-NATIVE-FIRST](ADR_NATIVE_FIRST_2026-12-11.md). All rows below are planned/require reconciliation, not new test passes. Start CORE-00 then CORE-01/02; compatible preparations may overlap but integrate by verified prerequisites.

| ID | Deliverable | Acceptance/exit gate |
| --- | --- | --- |
| CORE-00 | Source inventory, HLD/LLD authority, scope and license register | Exact main, reachable call paths, open PRs, approved boundaries, existing CI evidence classified |
| INFRA-NATIVE-PHASE-01 | Independent development environments | Exact-head C-only, artifact handoff verification and combined lane at integration gate; preserve existing required CI |
| CI-NATIVE-SCOPE-01 | #196 producer, #197 Rust-only and #198 C-only verified on GitHub | Combined native selection verified in #199 and #200. Continue comparing actual scoped runs with the impact matrix. |
| CORE-01 | #198 PNG growth, #199 placement storage and #200 JPEG records merged. [Allocator observations](P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#allocator-observations-on-14-december-2026) in review | Trace codec scratch, conversion overlap, caller and worker records, caches and capacity. Then establish per-job and aggregate engine limits. |
| CORE-02 | Queue and synchronization correctness | SPSC true single-consumer ownership or safe replacement; MPMC wrap/full/empty and stress; no lost/duplicate tasks, race-free bounded metric snapshots, safe logging rings and dropped-event counters; deterministic repro + TSan where supported |
| CORE-03 | Scheduler and worker lifecycle | Bounded admission, terminal outcome exactly once, wake/sleep, cancellation, teardown, failed thread startup, bounded async logging, backpressure, drain, idle CPU and deadline semantics; no freeing running native requests |
| CORE-04 | Linux I/O and output safety | Descriptor ownership, O_CLOEXEC, bounded EINTR and short I/O, path/symlink and same-file refusal, preserve input and existing output, atomic publication/cleanup, disk-full fault tests, stable error categories without private paths |
| CORE-05 | Image capability slices | JPEG/PNG decode, JPEG encode, inspect, resize, crop, FIT/FILL, rotate/flip, grayscale and bounded target-KB search; trace fixed stage IDs and units, verify actual public exposure rather than internal code existence; explicit failure when size cannot be achieved |
| CORE-06 | Physical sheets | Single-source parity then additive multi-source request with individual crop/quantity/placement, integer geometry, 300 DPI A4/4x6, gaps, margins/crop marks, JPEG and conditional image-based PDF; bounded render and encode tracing, independent print and PDF acceptance |
| CORE-07 | CPU/performance | Portable scalar reference, x86 runtime dispatch with OS support, scalar/SIMD equivalence and tails, controlled latency percentiles, throughput, peak RSS and instrumentation cost profiles; only then AVX512/NUMA/hugepages/io_uring/ARM64 if measured benefit |
| ABI-01 | Stable C contracts | Preserve existing v1/v2 symbols, struct sizes, status and release semantics; additive new version and capability discovery, versioned diagnostic contracts; installed external C consumer |
| CLI-01 | C-only Linux x86-64 candidate | Safe flags, help/version, exit codes, versioned safe diagnostics, bounded processing, JPEG/conditional PDF, clean Ubuntu runtime installation; portable baseline, manifest/SBOM/checksum/provenance |
| SDK-C-01 | C SDK candidate | Installed .so/headers/consumer/linking, ABI checks, old and new diagnostic consumers, licensing; public .a separate acceptance, internal archive is not SDK |
| C-EXIT | Native C completion | CORE-00 through CORE-07, ABI-01, CLI-01 and SDK-C-01 mandatory scope accepted; record artifact SHA-256, source revision, ABI, residual risk and exclusions before new Rust feature implementation |

[Observability gates](OBSERVABILITY.md#ownership-and-migration-gates) apply across these rows. After C-EXIT, Rust owns structured logging, generated request correlation, tracing and Prometheus metrics. Review optional OpenTelemetry and Grafana only after a bounded label, retention, network and zero-cost assessment.

| ID | Deliverable | Acceptance/exit gate |
| --- | --- | --- |
| RUST-01 | Safe FFI | repr(C) layout, narrow unsafe, RAII release, typed errors, no unwinding, lifetime and status tests; preserve one-engine-per-process contract and no unproven Send/Sync |
| SDK-RUST-01 | Rust SDK candidate | External consumer, pinned compatible library, linkage, documentation, ownership, supported capabilities and independent version |
| RUST-02 | Supervisor | Admission, aggregate budget, backpressure, deadlines/disconnect/drain, blocking calls off async executor; cancellation never frees in-flight native resources |
| API-01 | Local HTTP candidate | Preserve existing /healthz /readyz /api/v1/render /api/v1/layout-render /api/v2/sheet-render; versioned additive contract, auth, body/output bounds, timeouts, safe errors, rate limits before exposure; no public deployment |
| PRODUCT-01 | Pro headless acceptance | Bounded batch resize/compress/convert/rename, recipe schema, per-item errors, cancel, ZIP packaging at orchestration layer; no frontend |
| PRODUCT-02 | Studio headless acceptance | Multi-source layout, independent crops, quantities, print templates, anonymous local job contract, JPEG/PDF, physical print accuracy; no customer database |
| NATIVE-EXIT | Native phase completion | All scoped mandatory rows accepted on exact artifacts, residual risks documented; deferred optimizations explicitly excluded, no requirement to implement all research before integration |
| INTEGRATION-01 | Future Product Platform integration | Separate approval after NATIVE-EXIT; see integration plan; no frontend work in this PR |

## A–Z coverage
A architecture; B build/reproducibility; C core lifecycle/C17; D data structures; E error handling; F filesystem; G geometry; H hardware abstraction; I I/O/codecs; J jobs; K kernel references/provenance; L locking; M memory; N NUMA conditional; O observability; P pipeline/performance; Q queues; R resource budgets/Rust; S scheduling/security/SDK; T tests; U userspace platform; V versioning/verification; W worker lifecycle; X cross-platform; Y yearly maintenance and financial planning; Z zero unnecessary spending and complexity. Inventory is not 26 arbitrary PRs.

## Concrete source review targets at baseline
- imgengine/src/runtime/scheduler.c steals via img_queue_pop from worker SPSC queues; worker_loop.c also consumes own queue. Multi-consumer pattern is source-observed; reproduce before claiming lost or duplicate execution. Audit caller ownership, queue push/pop, memory model and shutdown.
- imgengine/src/observability/metrics.c mixes atomic increments with ordinary reads/writes and uses core_id without local bounds check. Establish caller reachability and synchronization; add race/bounds tests.
- arena_create.c guarantees 64-byte base alignment; arena_alloc_aligned.c aligns offset. Check requested alignment above base guarantee. slab_hot.c checks pool range/alignment/allocation bitmap; test stale pointer, failure and ownership behavior. Do not imply an exploit without evidence.
- Existing sheet ABI v1 uses one compressed source and 10,000,000 canvas-pixel limit; A4 300 DPI about 8.7 MP fits pixel ceiling, A4 600 DPI about 34.8 MP does not. This is not whole-request memory acceptance. Multi-source requires additive ABI, not mutating v1.
- Existing native release workflow must be inspected for portable baseline, manifest expected public header path (img_api.h vs installed imgengine.h), output format regression and clean installed-consumer behavior. Candidate defects require actual execution; no release claim.

## Test matrix and evidence
C17 Debug/Release, C11 regression, GCC/Clang where supported, portable scalar, sanitizer ASan/UBSan/leak, separate TSan, unit/integration/property/reference, deterministic failure injection, fuzz malformed images/config, ABI/FFI consumer, safe filesystem, resource exhaustion, scheduler stress and exact output geometry. Rust unit/integration, FFI lifetime and linker tests, supervisor overload/drain, local HTTP negative contracts. Run relevant repository verifier from Ubuntu Docker; inspect existing imgengine/scripts/verify_linux.sh and CI rather than inventing commands. No hard performance gates on variable shared runners; record equivalent workload hashes, compiler/kernel/CPU, flags, warmup/repeated samples, p50/p95/p99, throughput, peak RSS, idle CPU, output parity. Existing historical PASS is not candidate PASS.
Each milestone record: ID, hypothesis, source SHA, invariant, threat model, dependencies, scope/exclusions, deterministic tests + expected/actual, job IDs, review, residual risks, rollback and next action. No invented evidence. CI required by protected main remains unchanged.
