# Astra / Codex native-first execution handoff — start here

Owner-directed 2026-12-11. This is the persistent execution entry point, not a release certificate. It consolidates the chat instructions into repository authority. Read the [native-first ADR](ADR_NATIVE_FIRST_2026-12-11.md), [A–Z roadmap](NATIVE_FIRST_ENGINEERING_ROADMAP.md), [product contracts](NATIVE_FIRST_PRODUCT_CONTRACTS.md), [deferred integration](NATIVE_FIRST_FRONTEND_INTEGRATION.md) and [native Docker runbook](../infra/NATIVE_PHASES.md). This handoff orchestrates those specifications rather than creating competing contracts.

## Resume the native program after 14 December 2026

Start with `git worktree list` and `git status --short --branch` in the existing clone. The original Free checkout may have unrelated local work and stale instructions. Preserve it. Use the live board and verified main to identify the active branch. Inspect its diff, including untracked files. Never reset another checkout to recover this task.

1. Read root `AGENTS.md`, `skills.md`, [next.md](../next.md), [README](../README.md), [live status](engineering/live-status.md), this handoff, the [native skill](../.agents/skills/imgengine-native-first/SKILL.md) and the five contracts linked above. Check scoped instructions, design, ABI/FFI, security, performance and test contracts for each change. Use the current board ahead of dated history.
2. Refresh origin/main, open PRs, head and merge revisions, required rules, unresolved discussions and exact workflow results. #178 through #194 landed. [#194](https://github.com/Rofikali/imgengine/pull/194) merged as `5ff916ffbd1c86dad042bd2522e30db4a92f22de`. Both [PR](https://github.com/Rofikali/imgengine/actions/runs/49206967232) and [main](https://github.com/Rofikali/imgengine/actions/runs/49209043119) passed 12 jobs. The private stb header triggered full verification. Do not reopen #178 or repeat merged work.
3. #196 produced the [verified SDK](../infra/NATIVE_PHASES.md#rust-only-ci-artifact). #197 verified Rust-only consumption. #198 verified C-only execution and merged at `3da56e8430ba1846823f1d7876b28c5cab476793`. #199 verified combined C and Rust selection and merged at `26eecea091af3e2aea36ba38c3b10292b1325cd5`. #200 merged at `1463a3a95472773fc7101aa3ab764d9fcabea882` with both C23 checks. #201 merged at `48e35d39075ad051121dc2819d876d3209dbac82` with all 12 jobs green on PR and main. #202 merged at `306b7f92dc2001f57748e861ac8f71159d00b461` with the four selected C jobs and three controls green on PR and main. #203 merged at `a67807bc427c9839082bd3b2dd3c1bbc95cc2604` with eight selected checks green on PR and main. #204 merged at `4dadeafe1e2652caa6720064359a627847e4c987` with eight selected checks green on PR and main after the Release benchmark repair. Inspect `codex/core01-turbojpeg-workspace` first. Public C wrapper changes require C and existing Rust integration, including the API smoke and verified SDK handoff. Confirm exact checks, owner merge and main before advancing.
4. Keep C17 production and whole-core C11 compatibility. Use opt-in C23 only for isolated, measured project needs, including checked arithmetic and independent queue and output accounting checks. See [language policy](M0_C17_PORTABILITY_AND_WASM_ADR.md). The former 5,000 runs were iterations per fuzz target. Check [current budgets and seed coverage](../infra/NATIVE_PHASES.md), report the iterations separately from unit tests and retain timed CI campaigns.
5. Resume **CORE-01** at [TurboJPEG workspace](P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#core-01-turbojpeg-workspace). Verify the standalone synthetic probe separately from CI. Then establish how the installed codec can be bounded and how per-job and aggregate reservations can account for thread caches, shared slabs and caller-owned outputs. Avoid applying static-archive sample peaks as hard ceilings. Require fault recovery and RSS evidence before admission changes.
6. Follow the [native observability audit](OBSERVABILITY.md#native-instrumentation-audit-14-december-2026) within the same gates. CORE-02 addresses race-free metrics, ring ownership and drop accounting. CORE-03 addresses bounded asynchronous drain, backpressure and idle CPU. Require safe stage and error diagnostics and performance evidence in CORE-04–07. Keep ABI/CLI/SDK diagnostics versioned. Defer Rust application telemetry until C-EXIT.

Use specification-first invariants, negative tests and measured before/after results. Adapt the Messy-File-Cleaner method and Linux engineering principles through original userspace work. Start every change in the board and activity log, then synchronize the five required files and affected contracts in that change. Prefer cached images, layers and verified artifacts. Download only missing inputs inside authorized Ubuntu Docker. Rebuild changed sources and verify revision, checksum and ABI before reuse. Preserve IMGENGINE Free and `Rofikali/product-platform`. No spending, upstream imports, release, tag, publication, deployment, public API or frontend implementation without the applicable separate authorization.

## 1. Startup and historical evidence

Work inside authorized Ubuntu 24.04 in Docker Desktop on Windows 11, never install toolchains on Windows. Use the already accessible Docker/Compose environment; no privileged container, unrestricted host mounts or Docker socket exposure to bypass isolation. If Docker is inaccessible, report it and execute other safe work. GitHub-hosted verification remains separate. Select Astra at the highest available reasoning effort for critical systems work; use an economical supported model for routine tasks. Model access and quotas are not repository guarantees.

From the existing clone in Ubuntu:
```sh
git status --short --branch
git remote -v
git fetch origin
git log -1 --oneline origin/main
git branch --show-current
codex --version
codex login status
```
Use the actual authenticated repository; do not display secrets, overwrite dirty worktrees, reset local work or create redundant clones. Inspect the active PR and checks through authenticated GitHub access. Read scoped AGENTS before editing. No installation outside authorized environment.

Historical baseline before #178 merged. main 5dc82adb90045b98d17fbf378d53949a0b3fe084; PR #178 prior head 26b064914d2305d4af21457cb1391d42a8ca129a. Historical [12/12 CI](https://github.com/Rofikali/imgengine/actions/runs/48719242964) and [native phase CI](https://github.com/Rofikali/imgengine/actions/runs/48719243023) passed on that prior head, including C-only and Rust artifact consumption; the new manual integrated lane was skipped. Main incorporated Free release PR #177. The reconciliation commit 28d9cb564d0221bea3fa34b2b7e79399270d2a1b has both parents and preserves both documentation histories. Fresh exact-head CI required. Never treat historical passes as new-head acceptance. Older #95/#69/#63/#27 remain open at inspection; inspect live state before action, preserve unrelated changes. Do not redo merged work.

## 2. Ordered execution, gates and handoffs

| Gate / milestone | Concrete work and definition of done |
| --- | --- |
| CORE-00 | Reconcile current main, PR #178, native ADR, scope, license/provenance and source reachability. Review candidate, resolve actual conflicts without dropping history, check exact-head CI and merge under existing policy; verify merged main. |
| INFRA-NATIVE-PHASE-01 | Verify C-only Compose independently. Preserve prior C/Rust verification evidence; execute new exact-head lanes as required. Run integration lane at the integration gate; historical full CI remains authoritative. |
| CI-NATIVE-SCOPE-01 | Inspect trusted-base selector/gate and test matrix; propose a dedicated PR for focused C-only, Rust-only artifact-consumer, ABI/mixed, infra/docs and release checks. Unknown/security-sensitive diffs fail closed, preserve stable required gate and existing full fallback. No new bypass, automatic deployment or weakened tests. |
| CORE-01 | Inventory allocator ownership and call sites, size arithmetic, aligned allocation, slab lifetime, per-job/engine memory budget incl codecs, cache and worker stacks; deterministic negative tests and failure cleanup, sanitizer evidence. |
| CORE-02 | Reproduce suspected SPSC multi-consumer work stealing and metrics races/bounds; audit MPMC, memory order, wrap/full/empty, task exactly-once and lock order; simple correct reference then optimize. Stress and TSan where supported. |
| CORE-03 | Admission/backpressure, worker startup, wakeup, idle CPU, cancellation, deadline, drain/shutdown; test failure paths and no release of running resources. |
| CORE-04 | Linux safe I/O: file identity, bounded EINTR/short I/O, O_CLOEXEC, safe path/overwrite policy, temporary output + atomic commit, failure cleanup and preservation. |
| CORE-05 | Independent C image slices: inspect, JPEG/PNG decode, JPEG encode, resize/crop/FIT/FILL, rotate/flip/grayscale, target-KB with bounded search and honest impossible-target status. Test malformed inputs and pixel/stride arithmetic; verify public capability exposure. |
| CORE-06 | Single-source sheet parity then additive multi-source ABI with individual crops/quantities/placements; custom physical dimensions, A4 and 4x6 300 DPI, gaps/margins/crop marks, JPEG and conditional PDF. Physical print evidence by owner, not simulated. |
| CORE-07 | Portable scalar reference, safe CPU/OS dispatch, SIMD parity and tail/alignment; measure latency, throughput, RSS and idle CPU; only then conditional AVX512/NUMA/hugepage/io_uring optimizations. |
| ABI-01 | Preserve v1/v2 symbols, ownership/status/thread contracts; additive capability/version; installed external C consumer, exported symbols and compatibility. |
| CLI-01 | C-only Linux x86-64 CLI candidate: help/version, stable exit codes, safe output, portable binary, clean install, manifest/SBOM/checksum/license/provenance. Separate CLI version; do not reset library ABI/version. |
| SDK-C-01 | Installed C .so, public headers, package metadata, examples, supported dependency list, external consumer; public .a only separately accepted. |
| C-EXIT | All scoped mandatory C gates accepted on exact evidence. Record artifact SHA256/source revision, ABI and residual risks. No public release implied. Until this gate, new production work remains C-first; existing Rust regression tests may run but no expansion of Rust features. |
| RUST-01 | Safe FFI against accepted C artifact; repr(C), typed errors, RAII, pointer/borrowed input lifetime, no unwinding, no unsupported Send/Sync, one engine per process until proven. |
| SDK-RUST-01 | Safe SDK, external linking and consumer tests, independently versioned artifact and documented native dependency. |
| RUST-02 | Supervisor: bounded request admission, resource accounting, cancellation/disconnect/drain, native blocking work off async executor, no use-after-free. |
| API-01 | Local Axum/Tokio HTTP: retain existing endpoints, add versioned validated contracts, auth, body/output bounds, overload and timeouts; no public network service or persistent images. |
| PRODUCT-01 | Headless Pro: bounded batch resize/compress/convert, crop/rename, recipes, per-item errors, progress, cancel, ZIP at orchestration layer. |
| PRODUCT-02 | Headless Studio: multi-source print layouts, custom dimensions, templates, anonymous local jobs, JPEG/conditional PDF, independent print verification. |
| NATIVE-EXIT | Integrated C/Rust Docker verification, headless product acceptance, independent artifact/release readiness, security and residual risk record. No requirement to finish deferred research. |
| INTEGRATION-01 | Only after NATIVE-EXIT and separate owner approval: Product Platform consumes pinned versioned HTTP/WASM artifacts; no duplicate native code or forced migration of Free. |

Use dependency order; prepare independent tasks in parallel only when safe. No arbitrary PR budget, stop at genuine dependency/evidence or authorization blockers, not an arbitrary milestone count. Do not operate unattended between sessions. Work through as many accepted milestones as possible in the authorized session.

## 3. Engineering environment and verification

Use the three separate Compose files in infra. See [native phase runbook](../infra/NATIVE_PHASES.md) for exact commands, C archive extraction, SHA handoff and Rust-only consumer. C-only has no Rust/Cargo/Node toolchain. Rust consumes accepted C artifact without rebuilding C (GCC linker allowed); Cargo locked/offline runtime. Combined runs existing full verifier, separately from manual workflow dispatch. Do not claim C-EXIT just because an infrastructure smoke passes. Existing P7/P8/P14/Free configs remain intact. No production listener, credentials, privileged mode, cloud spend or deployment. Local resource bounds are test controls, not host capacity evidence.

Native matrix: GCC/Clang, C17 Debug/Release, C11 regression, portable scalar, ABI/export/installed consumers, ASan/UBSan, separate TSan where supported, fault injection, fuzz, reference/property tests, concurrency stress, malformed image and resource exhaustion, filesystem safety. Rust: FFI/linkage/RAII/lifetimes, supervisor overload/cancel and local HTTP contracts. Benchmark only controlled comparable fixtures with source SHA, toolchain/flags/host, repeated samples, p50/p95/p99, peak RSS and correctness. No invented measurements or certification. Preserve existing required CI; don't disable tests because they fail. Never interpret CI skipped as passed.

## 4. Seven-level operating model and management

L1 function correctness; L2 module/error contracts; L3 data structures, ownership and integration; L4 concurrency and performance; L5 ABI/FFI/SDK/API compatibility; L6 architecture, threat model and reliability; L7 portfolio, technology evolution and release governance. Linux/SRE reviews POSIX, resources and reproducibility. CISSP/security reviews threat model, least privilege, dependency provenance, secure failure, vulnerability response. CCIE reviews network isolation, TLS/rate limits for a separately authorized public service, no remote URL fetch. CA/CFO reviews cost centres, cash vs labour cost, contribution margin and accounting; MBA/management validates actual workflows, retention and pricing. These are review perspectives, not certifications.

Use strict C17 and existing Rust; preserve C11 regression and existing build tools. Adapt Messy-File-Cleaner specification-led methodology, study Linux concepts, independently author userspace code; no unauthorized kernel implementation import. No new paid services, VPS, DB, Redis, GPU, hosting or cloud image storage. Free remains independent; Pro batch productivity and Studio recurring print workflows (price hypotheses Rs 199 and Rs 499/month, not approved pricing); CLI developer adoption; SDK licensing/support; API/desktop/enterprise deferred commercial activation. Native phase has no new frontend code. No public artifact, tag, crate/package, deployment, purchase, proprietary-source exposure or license decision without applicable authorization.

## 5. Per-task execution and record

Read exact main/branch, open PRs, scoped instructions, specs and tests. Establish invariant, reachable call paths, regression oracle, security boundary and rollback. Implement minimal correction/capability, run affected checks, record actual command/exit/result, review diff and negative paths. Update AGENTS.md, skills.md, next.md, README.md and docs/engineering/live-status.md in same change; update relevant HLD/LLD/ABI/FFI/security/product/release docs rather than duplicating them. Make scoped commit/PR; inspect CI exact head, repair failures, obtain required review/approval, merge only under repository policy, verify main. Do not force-push or bypass checks. Keep all historical evidence, distinguish planned/implemented/verified/blocked/accepted, record exact SHAs and job URLs. If owner physical tests or licensing required, report precise action; proceed with unrelated safe work. Use the [native-first skill](../.agents/skills/imgengine-native-first/SKILL.md) on every new session; preserve existing legacy milestone skill if later merged.

## 6. Copy-paste start prompt

```text
Continue Rofikali/imgengine. Use git worktree list to locate codex/native-ci-c23-fuzz or its verified successor. Preserve the original Free checkout and all unrelated edits. Read the current docs/ASTRA_NATIVE_FIRST_HANDOFF.md from that worktree, follow its startup checklist and native-first skill, then inspect live main, PRs, rules and exact CI. Finish the active verification change before resuming CORE-01. Keep C17 production, C11 compatibility and isolated C23 checks. Use cache-first Ubuntu 24.04 Docker only and focused CI with all required gates. Follow the existing roadmap and approval rules, update the five engineering records and affected contracts, and report verified revisions, tests, risks and next work. No spending, release, deployment or frontend work. GO AHEAD.
```

Future continuation: "GO AHEAD — resume the native-first handoff and skill from live next.md; finish compatible milestones with actual verification and policy-compliant PRs."
