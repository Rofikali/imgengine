# AGENTS.md — IMGENGINE Rust API, supervision and safe FFI

**2026-12-11 — Astra native-first execution entry point:** [Master handoff](../docs/ASTRA_NATIVE_FIRST_HANDOFF.md) and [native-first agent skill](../.agents/skills/imgengine-native-first/SKILL.md) are the current startup/continuation instructions for the native program, subject to integration and existing approval rules. Read linked contracts and live status; old frontend-first plans are historical for this phase. CORE-00 / PR #178 reconciliation candidate, then infrastructure and CI scope, C core/ABI/CLI/C SDK, explicit C-EXIT before new Rust features, NATIVE-EXIT before separately approved frontend. Historical C/Rust CI is not acceptance; fresh head checks pending. Preserve Free history, no runtime code, spending or deployment in this documentation change.

**2026-12-11 — Native-first program (owner-directed; documentation candidate).** See [native-first ADR](../docs/ADR_NATIVE_FIRST_2026-12-11.md), [A–Z roadmap](../docs/NATIVE_FIRST_ENGINEERING_ROADMAP.md), [product contracts](../docs/NATIVE_FIRST_PRODUCT_CONTRACTS.md) and [deferred Product Platform integration](../docs/NATIVE_FIRST_FRONTEND_INTEGRATION.md). Upon integration, current IMGENGINE engineering scope is C17 core, C-only CLI, C SDK, Rust FFI/SDK/supervisor/local API and headless Pro/Studio. Earlier Free-only sequencing is superseded for this scope only; preserve Free and original frontend, no frontend changes until native exit and separate web approval. No spend, upstream source import, public release or deployment. Existing safety, CI and licensing gates remain. Start CORE-00 then CORE-01/02; exact candidate runtime/CI evidence not yet available. Prior dated entries are historical, not overrides.

> **FUTURE IMGENGINE DEVELOPER API:** The owner selected a separate API product, but the current Rust server is not a multi-tenant public metered API. Treat the [Developer API tenancy/usage/billing/capacity blueprint](../docs/IMGENGINE_DEVELOPER_API_USAGE_BILLING_CAPACITY_BLUEPRINT.md) and [four-product portfolio](../docs/IMGENGINE_FOUR_PRODUCT_PORTFOLIO.md) as **planning**, not authorization to add public endpoints, tenant keys, accounts, a database, billing provider, live payment or an SDK. Preserve existing Rust/Axum ↔ safe C17 ABI admission and security behavior. C-A0 and P14 actual-host security/resource gates plus a separately approved durable-metadata and commercial ADR are required before public use. [next.md](../next.md) keeps **F1 Free Resize** ahead of API implementation.

**Scope:** top-level `backend/` and its descendants. This file supplements [root AGENTS](../AGENTS.md) and [native C/FFI AGENTS](../imgengine/AGENTS.md). On conflict, preserve stronger security and ABI invariants; consult the [approved technology and structure ADR](../docs/TECHNOLOGY_AND_REPOSITORY_POLICY.md).

> **Astra start / status:** For Rust interface review or M1.1 P13 crop transport, start with [three-track engineering handoff](../docs/ASTRA_ENGINEERING_START_HERE.md) and [P13 contract](../docs/P13_INTERACTIVE_CROP_CONTRACT.md). The folder move is **merged/7-of-7 CI verified** by PR #37; P13 Rust integration, paid tenancy, native cancellation and public release are **not complete**. Read the checked-out source and exact SHA before implementing; update `next.md` only after relevant tests.

## 1. Approved backend: Rust, not Python

**All NEW backend services, HTTP APIs, application logic, workers, supervisor code, integrations and related test utilities must use Rust** (primarily Tokio/Axum where applicable). Do **not** add Python, FastAPI, Flask, Django/DRF, Celery, Redis, PostgreSQL, or other Python/broker/DB dependencies as shortcuts. No new Python scripts/tools. Existing Python code and some historical verification scripts elsewhere in the repository are **legacy/existing**, not part of this directory's implementation mandate. Maintenance or retirement of those files is a separate approved change; this policy does not claim they have been removed.

Do not introduce a new database, queue, ORM, object store, microservice, Kubernetes workload or paid provider because it appears customary in SaaS tutorials. For a future paid/customer-account requirement that genuinely needs durable metadata, request a new user-approved storage ADR first. **PostgreSQL and Redis are not default or fallback options.**

## 2. Responsibility map

| Crate | Owns | Must not own |
| --- | --- | --- |
| `imgengine-api/` | Axum HTTP adapters, transport validation, backend-only API keys, safe status/problem responses | Direct pixel kernels, leaking native pointers, permanent image jobs |
| `imgengine-supervisor/` | Request lifecycle, bounded admission, overload, deadlines, disconnect/drain semantics, ephemeral cleanup | Duplicate C native scheduler, Redis/Celery queue |
| `imgengine/` | Safe ownership facade to public C ABI, narrow isolated `unsafe` declarations, native status mapping | HTTP, SaaS pricing, accounts, databases |
| `imgengine-ffi-smoke/` | External consumer/link integration smoke for documented native ABI | Application-specific product features |
| `../imgengine/src/`, `../imgengine/include/` (native C subtree) | C17 codec, layout, SIMD, scheduler, versioned C ABI | Product billing, HTTP and user identity |

The Rust/C bridge is `HTTP → request lifecycle → bounded admission → safe Rust facade → stable C ABI → C scheduler`. Keep separate transport/application/native boundaries and exact versioned contracts, rather than blindly implementing all DDD/Hexagonal/GoF patterns.

## 3. Security and correctness

- Treat all HTTP and encoded image bytes as hostile; check input bytes, decoded dimensions, geometric arithmetic, output size, CPU time, memory and concurrent admission at the appropriate layer. A bounded encoded JPEG destination is **not** a bound on total process RSS.
- Keep `unsafe` small, document pointer/ownership and out-parameter invariants, use RAII for native output, and never invent an `unsafe impl Send`/`Sync` for an opaque C engine.
- Preserve the process-/engine-wide operation serialization currently in the native API. Rust admission does not replace C scheduling.
- Do not advertise native cancellation: a Rust request timeout/disconnect may abandon the response but does not stop an already running ABI v1 native function.
- No user image bytes, credentials, filenames, private paths, raw exception details or secrets in logs, metrics, traces or analytics. Use generated correlation IDs and bounded, low-cardinality telemetry.
- API keys are server-to-server credentials in the current slice, **not** complete tenant accounts or a billing/authorization service.
- Use error classes, ownership semantics, exact geometry and cleanup from [current Rust API contract](../docs/api.md), [request lifecycle](../docs/RUST_REQUEST_LIFECYCLE.md), [safe FFI](../docs/RUST_FFI.md), [P12](../docs/P12_PHYSICAL_SHEET_CONTRACT.md) and [P13](../docs/P13_INTERACTIVE_CROP_CONTRACT.md). Do not copy outdated legacy Python job/queue claims.

## 4. Tests, efficiency, and evidence

- Begin with the exact diff and impacted Rust/ABI boundary. For Rust-only HTTP/lifecycle changes, run focused `cargo test`/format/lint/security and relevant HTTP/cleanup tests. Do **not** manually rebuild/retest C or run full ASan/UBSan/native fuzz unless C/FFI/ABI/native behavior changed.
- For a C ABI/FFI ownership change run focused Rust consumer + ABI/ownership/layout tests and relevant native security gates, broadening to the required matrix before merge/release. Never bypass required GitHub Actions checks.
- For docs-only work, check scope and Markdown links; no need to compile or run native fuzz.
- Report exact tested SHA, commands and pass/fail; store full logs outside the agent context. Previous recorded tests are not new-SHA evidence.
- Performance: measure end-to-end Rust HTTP, admission, native decode/render/encode, output copy and RSS separately. Tiny functions may be nanoscale; images generally take more time. Security and output parity always win over a benchmark.

## 5. Task and decision handoff

Read [root next.md](../next.md), [approved stack ADR](../docs/TECHNOLOGY_AND_REPOSITORY_POLICY.md), [native contract matrix](../docs/NATIVE_RUST_CONTRACT_EVIDENCE_MATRIX.md) and optional [skills.md](../skills.md) before each milestone. M1.1 P13 user-crop Rust FFI/API integration is **planned**, while native C crop ABI 2.3 is implemented. Do not invent supported new routes or formats.

For every PR, update only the affected status/evidence in `next.md` and the canonical contract. New technology adoption, legacy retirement, filesystem move, public deployment and a paid data store require their own explicit user decision. Preserve current source directories and local dirty worktrees.
