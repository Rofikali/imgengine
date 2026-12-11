# IMGENGINE Documentation

**2026-12-11 — Astra native-first execution entry point:** [Master handoff](../docs/ASTRA_NATIVE_FIRST_HANDOFF.md) and [native-first agent skill](../.agents/skills/imgengine-native-first/SKILL.md) are the current startup/continuation instructions for the native program, subject to integration and existing approval rules. Read linked contracts and live status; old frontend-first plans are historical for this phase. CORE-00 / PR #178 reconciliation candidate, then infrastructure and CI scope, C core/ABI/CLI/C SDK, explicit C-EXIT before new Rust features, NATIVE-EXIT before separately approved frontend. Historical C/Rust CI is not acceptance; fresh head checks pending. Preserve Free history, no runtime code, spending or deployment in this documentation change.

**2026-12-11 — Native-first program (owner-directed; documentation candidate).** See [native-first ADR](ADR_NATIVE_FIRST_2026-12-11.md), [A–Z roadmap](NATIVE_FIRST_ENGINEERING_ROADMAP.md), [product contracts](NATIVE_FIRST_PRODUCT_CONTRACTS.md) and [deferred Product Platform integration](NATIVE_FIRST_FRONTEND_INTEGRATION.md). Upon integration, current IMGENGINE engineering scope is C17 core, C-only CLI, C SDK, Rust FFI/SDK/supervisor/local API and headless Pro/Studio. Earlier Free-only sequencing is superseded for this scope only; preserve Free and original frontend, no frontend changes until native exit and separate web approval. No spend, upstream source import, public release or deployment. Existing safety, CI and licensing gates remain. Start CORE-00 then CORE-01/02; exact candidate runtime/CI evidence not yet available. Prior dated entries are historical, not overrides.

**Owner-approved architecture direction — 27 November 2026:** One protected `main`, short-lived product-scoped feature branches, five product families with independently versioned, tested and released artifacts. Free remains the only active product; reuse visual UI without implementing paid logic. No permanent per-product branches, bulk directory moves, new toolchains, public paid source, new services or spending. This decision approves architecture direction and documentation, not releases or new product implementation. #130 merged `92703496208572f1ff07ec1cedb065bcf9b5b8af`, [main CI passed](https://github.com/Rofikali/imgengine/actions/runs/45976692568). #131 exact head `8818d6fa2258a3f4acfb066050535a7e008eb07d` has policy and frontend verification PASS, browser quality running at inspection ([run](https://github.com/Rofikali/imgengine/actions/runs/45977976019)). Preserve active CI; this documentation candidate is staged as an unreferenced commit for later integration, not pushed to the active branch or main. Candidate tests NOT RUN. See [approved portfolio direction](ADR_PORTFOLIO_FIVE_PRODUCT_RELEASE_STRATEGY_2026-11-19.md).


**IMGENGINE Free release candidate stage (2026-11-21):** Dependency [PR #97](https://github.com/Rofikali/imgengine/pull/97) is merged and the [post-merge source-lockfile security check](https://github.com/Rofikali/imgengine/actions/runs/44877676779) passed. [F5-RC-EVID-01 / PR #98](https://github.com/Rofikali/imgengine/pull/98) adds [detached, review-only candidate provenance](releases/free/v1.0.0/F5_RC_EVID_01.md). Final immutable archive, legal/security/owner attestation, Cloudflare verification and Free `free-v1.0.0` tag are **not complete**.

**Free v1.0.0 operator preparation (not public release):** [Cloudflare Pages Direct Upload and tag runbook](releases/free/v1.0.0/CLOUDFLARE_PAGES_RELEASE_PLAYBOOK.md), [draft release notes](releases/free/v1.0.0/DRAFT_RELEASE_NOTES.md) and [read-only release preflight](../.github/workflows/free-v1-release-preflight.yml). Existing source `free-v1.0.0` tag is not created, Cloudflare is not deployed, and all independent release gates remain fail-closed. F5-SUPPLY-05 remains the blocking product milestone.

**Milestone sync (live generator; PR opening not yet autonomous):** [PR #91](https://github.com/Rofikali/imgengine/pull/91) merged the [GitHub-based status contract](engineering/MILESTONE_AUTOMATION.md). The generated [status PR #92](https://github.com/Rofikali/imgengine/pull/92) was manually opened because Actions PR creation is disabled by repository policy. F5-DOCSYNC-02 addresses the misleading successful retry when a matching bot branch has no PR. Free v1.0.0 is NOT RELEASED.

**CURRENT VERIFIED MAIN (2026-11-20 UTC):** [PR #89](https://github.com/Rofikali/imgengine/pull/89) **MERGED** as `6c9e5ff7846d6d4e3b4ec63d62b19ac0d3af3008`, with [post-merge main CI SUCCESS](https://github.com/Rofikali/imgengine/actions/runs/44771824270). Strict zero-moderate release-only audit is implemented, not a dependency fix. The tracked frontend lockfile retains the moderate `glob@13.0.7` / `minimatch@10.2.6` findings; the #88 patched-major trial was disposable. **NEXT: F5-SUPPLY-05 permanent upstream-compatible package-manager-generated lockfile patch, exact-head Docker/CI/browser/security proof. Free v1.0.0 NOT RELEASED.**

See the [F5-SUPPLY-05 dependency-remediation handoff](releases/free/v1.0.0/dependency-remediation-handoff.md). Older entries below retain historical engineering evidence, not the live next-task status.

**Cloudflare static-header implementation MERGED (F5-HOST-HDR-01, PR #85):** [Free release contract](releases/free/v1.0.0/static-only-contract.md) specifies deterministic root `_headers`, hash-based script CSP, restrictive browser/egress rules and verification. [Exact-head 12/12 CI](https://github.com/Rofikali/imgengine/actions/runs/44722531833) passed, including 200/200 Free static checks; live Cloudflare responses are NOT_RUN. Notices are still drafts and dependency/security/legal evidence remains open. No Pages deployment is authorized.

**F5-TRUST-01 MERGED — privacy, terms and support drafts:** [Free dossier](releases/free/v1.0.0/README.md) requires accurate public notices and private support before hosting. [PR #84](https://github.com/Rofikali/imgengine/pull/84) merged the draft routes and fail-closed publication guard; operator identity/contact, applicable DPDP review and Cloudflare hosting/privacy validation remain open. Free is **NOT RELEASED**.

**F5-RELEASE-DOCS-01 — merged governance and F5-STATIC-01 merged implementation:** [Release index](releases/README.md) and [Free dossier](releases/free/v1.0.0/README.md) retain the static-only release boundary, evidence matrix, source-controlled release plan and rollback procedure. These records remain **NOT** a release attestation; no public site, billing, tag or cloud settings changed.

**CI-SCOPE-02 (2026-11-19, review candidate):** [Selective pull-request verification and fail-closed required aggregate gate](CI_SCOPE_02_SELECTION_GATE.md). The [previous dry-run classifier](CI_SCOPE_01_DRY_RUN.md) is retained as historical evidence, not the new gating authority. Path→job ownership, trusted-base fork handling, docs-only cheap policy check, full main/release verification, skipped-job truth table, manual branch-protection setup, rollback and audit evidence are documented centrally.

**New-session / Docker-only development policy (2026-11-19):** [Mandatory Ubuntu 24.04 Docker engineering environment and lean agent startup](IMGENGINE_DOCKER_ONLY_DEVELOPMENT_POLICY.md). Before any build/test, each new agent checks current Git/worktree, active `next.md`, scoped AGENTS and only relevant Dockerfiles/Compose/Dev Container runtime requirements. Windows runs VS Code/Git/Docker orchestration; all project Node/pnpm/C/Rust tests run inside Linux containers. Never download a Windows Node toolchain as fallback. Preserve `go ahead` next-job logic, exact-SHA CI evidence and owner-only push/merge/deploy approval.

**F2c CI quality contract (2026-11-18):** [Twelve-category F2c Compress verification matrix and implementation plan](FRONTEND_F2C_CI_QUALITY_GATES.md) is the detailed source of truth for browser-local security/privacy, Worker, accessibility, cross-browser and regression acceptance. **Specification only:** the existing seven GitHub Actions jobs do not implement all twelve categories; F2c local work and test outcomes require separate exact-SHA verification. Live work status remains in [next.md](../next.md).

**2026-11-19 live-status link:** [next.md](../next.md) is canonical; Free v1 has **5/5 tool implementations merged** through [Convert #76](https://github.com/Rofikali/imgengine/pull/76), but is **NOT RELEASED**; F5 release review is next. [PR #65](https://github.com/Rofikali/imgengine/pull/65) merged the **temporary frontend-only non-production picomatch waiver** (not a patch, [expires 2026-12-02 UTC](FRONTEND_PICOMATCH_TEMPORARY_NONPROD_RISK_ACCEPTANCE_2026-11-18.md)); no public deployment. [PR #63](https://github.com/Rofikali/imgengine/pull/63) real Codex Agent Skill/lean AGENTS is **DRAFT, not on main**. Don't maintain a separate live queue in long documentation indexes.

**Codex VS Code cost practice:** [Six-rule local-first/minimal-context operating policy](CODEX_VSCODE_LOW_CONTEXT_SIX_RULES.md) explains when to use local Git rather than GitHub connector, short milestone-specific reads, compact test/CI evidence, risk-adjusted model effort, and the private after-reset allowance experiment. It complements (and does not weaken) [CI-first testing](CI_FIRST_MINIMAL_AI_CONTEXT_POLICY.md), [live next](../next.md) and [full experiment protocol](IMGENGINE_PRODUCT_INFRA_MILESTONE_AND_CODEX_USAGE_PROTOCOL.md).

**Milestone taxonomy / Codex usage protocol:** [Product-level release milestones, independent P7/P8/P12/P14 experiment states, and after-reset local-only vs GitHub-integration Codex allowance comparison](IMGENGINE_PRODUCT_INFRA_MILESTONE_AND_CODEX_USAGE_PROTOCOL.md). The [compact live queue](../next.md) distinguishes **Free v1 (5/5 child features merged as of 2026-11-19, not released)**, Pro, Studio, Developer API and independent infra evidence. This document is planning guidance only and does not automatically read the owner's personal Codex allowance, run Docker, change CI or approve deployment. Historic documents live in [next-history](../next-history.md) for on-demand reference.

**2026-11-17 infrastructure / AI-cost audit:** [safe P7/P8/P12/P14 experiments, broken P8 PowerShell harness, GitHub Actions versus Copilot AI-credit evidence, and compact agent read-set rules](INFRA_EXPERIMENTS_AND_AI_CONTEXT_COST_AUDIT_2026-11-17.md). The previous 41 KB `next.md` is [archived without deletion](../next-history.md); read the [short live board](../next.md) instead. This is a docs-only finding, not proof of Docker execution, a personal token invoice or a changed CI schedule.

**Owner-selected four products (2026-11-16, PLANNING not shipped):** [Canonical Free/Pro/Studio/Developer API portfolio](IMGENGINE_FOUR_PRODUCT_PORTFOLIO.md) defines first-launch IMGENGINE Free as **exactly Crop, Resize, Compress, Rotate and Convert**, with separate Pro creator workflow, Studio shop/print workflow and later metered Developer API. Read the [API tenant/usage/billing/capacity blueprint](IMGENGINE_DEVELOPER_API_USAGE_BILLING_CAPACITY_BLUEPRINT.md) and [commercial, privacy, legal/finance and go/no-go checklist](IMGENGINE_COMMERCIAL_READINESS_AND_UNIT_ECONOMICS.md) for the respective future decisions. [F0 ADR](F0_BROWSER_FIRST_SEQUENCING_ADR.md) is MERGED in PR #55; [live next](../next.md) selects **F2c Compress**, not a paid-tier implementation. These are not approved prices, release dates, accounts, new databases or deployment commands.

**New developer command interface:** [Root Makefile Engineering Guide](ROOT_MAKEFILE_ENGINEERING_GUIDE.md) describes the safe root `Makefile`, native/Rust/Nuxt targets, browser and full Docker verification, bounded parallelism and minimal-context CI reporting. The native-only `imgengine/Makefile` remains intact; this proposal changes no GitHub CI workflows.

**Agent autonomy and human approval:** [Milestone Continuation & New-Session Recovery](AGENT_MILESTONE_CONTINUATION_RUNBOOK.md) is the standing process for Astra/Codex engineers to choose the next READY task, advance small review PRs, checkpoint status and resume from a new session or separately configured agent runner. The document **cannot restart a stopped session or waive merge/deployment approval**.

This directory contains current contracts, dated evidence, proposed designs, and legacy/historical records. A requirement is binding only within its named product and versioned scope: current public ABI/API source and approved contracts take precedence over historical PRDs or RFCs. Use the [Native C/Rust Documentation Map](NATIVE_C_RUST_DOCS_MAP.md) for the source-of-truth hierarchy.

**Universal AI-testing output rule:** [CI-first Minimal AI Context Policy](CI_FIRST_MINIMAL_AI_CONTEXT_POLICY.md) explains how Astra/Codex/humans preserve all CI, native, sanitizer/fuzz and release verification while keeping successful logs out of model context and only pulling failed-step excerpts. The [test-lanes runbook](TEST_LANES_CI_OPTIMIZATION_AND_AGENT_BUDGET_2026-11-15.md) determines test scope. These are docs-only policies, not CI workflow changes.

The root [next.md](../next.md) is the execution/status dashboard. The optional [skills.md](../skills.md) supplies reusable task recipes; root and nested AGENTS.md files remain authoritative instructions.

**Cost-aware engineering checks (2026-11-15):** [Test Lanes, Change-Scoped PR/Milestone Gates & Agent Budget](TEST_LANES_CI_OPTIMIZATION_AND_AGENT_BUDGET_2026-11-15.md) documents the **existing seven unconditional PR jobs**, focused Nuxt/HTTP/Wasm/native testing, compact AI logs, exact-SHA release gates and a separately reviewed path-aware CI design. [Astra CI-SCOPE-01 handoff](ASTRA_CI_SCOPE_01_IMPLEMENTATION_HANDOFF_2026-11-15.md) provides the dry-run classifier plan and safe rollout dependencies. **These are documentation proposals, not workflow modifications or permission to skip current checks.**

For concrete C17/Rust subsystem ownership, HLD/LLD contracts, security and observability boundaries, DSA/patterns, open risks and measurement requirements, use the [Native/Rust Contract-to-Evidence Matrix](NATIVE_RUST_CONTRACT_EVIDENCE_MATRIX.md). The [81-file map](NATIVE_C_RUST_DOCS_MAP.md) and [dated audit](NATIVE_C_RUST_DOCUMENTATION_AUDIT_2026-11-14.md) preserve their *original snapshot*; the audited pre-Astra `main` snapshot had **89 Markdown files under `docs/`**; merged PR #38 added Astra's 90th document, merged PR #39 added the 91st infra audit, and this C17 source-audit branch adds the 92nd. Treat these as **dated counts**, not an ever-current total. Those historical counts must not be reused as an up-to-date total.

For Nuxt/Vue/TypeScript and the retained FastAPI/Celery backend, use the [Frontend and Legacy Backend Audit](FRONTEND_LEGACY_BACKEND_AUDIT_2026-11-14.md). This is the source-aligned state/authority guide for the two scoped [frontend AGENTS](../imgengine-saas/frontend/AGENTS.md) and [legacy backend AGENTS](../imgengine-saas/backend/AGENTS.md), not a production release certificate.

The root [living next-action dashboard](../next.md) now includes cross-workstream priorities, exact scope ownership for frontend/legacy Python/native Rust and status update rules. The [original 2026-08-17 `next.md` backlog](HISTORICAL_NEXT_2026-08-17.md) is preserved verbatim from Git history and **is not** an active requirement. Agent files define policy, not milestone status; the [optional skills recipes](../skills.md) define workflows.

**Approved future application stack:** C17 native core + safe Rust FFI + Rust/Axum/Tokio backend + current Nuxt/Vue/TypeScript frontend. **No new Python/FastAPI, Redis, PostgreSQL, Celery, or Python tooling.** Existing legacy Python sources and historical docs remain only for controlled maintenance/migration, not as new-work guidance. See [binding technology and repository-structure ADR](TECHNOLOGY_AND_REPOSITORY_POLICY.md) and [Rust AGENTS](../backend/AGENTS.md); do not move/delete the legacy folder as part of a documentation change.

For the **source-backed policy reconciliation and exact inventory of existing Python-related files**, consult [Technology Documentation Audit (2026-11-14)](TECHNOLOGY_DOCUMENTATION_AUDIT_2026-11-14.md). It distinguishes a binding no-new-Python/Rust-only decision from the retained legacy Python code and verification scripts.

**Rust backend relocation complete (PR #37):** [Rust Backend Directory Migration](RUST_BACKEND_DIRECTORY_MIGRATION.md) records the move of Rust/Axum, FFI and supervisor crates to top-level `backend/`, verified by [7 passing GitHub CI jobs](https://github.com/Rofikali/imgengine/actions/runs/43618598771). Native C17 remains in `imgengine/`; Python in `imgengine-saas/backend/` remains legacy. This is **not** a public production release.

**Infrastructure entry point:** [Infra Security/Operations/Economics Audit (2026-11-15)](INFRA_SECURITY_OPERATIONS_AUDIT_2026-11-15.md), [infra AGENTS](../infra/AGENTS.md) and [infra README](../infra/README.md) cover the active P7/P8/P12/P14 files and its concise I01-I12 verification map. Read with [P14 runbook](P14_ACTUAL_VPS_EVIDENCE_RUNBOOK.md). Static Docker policy checks and local image builds are **not** public VPS security or capacity proof.

**Latest C17 deep source audit:** [C17 Core Principal Source, LLD, Design Patterns, DSA and Security Audit (2026-11-15)](C17_CORE_PRINCIPAL_SOURCE_LLD_DSA_SECURITY_AUDIT_2026-11-15.md) and [native C core README](../imgengine/README.md). The report traces actual ABI/allocator/queue/worker/codec/resize code and ranks new concurrency, resource, sandbox, portability and SDK findings without claiming tests were rerun. Historical HLD/LLD and pattern suggestions are not current source truth.

**Seven-level engineering governance:** [Seven-Level Engineering Operating Model](SEVEN_LEVEL_ENGINEERING_OPERATING_MODEL.md) gives an agent-neutral Junior-to-Distinguished technical review and security/SRE/CA/MBA management framework; [Agent Milestone Handoff Template](AGENT_MILESTONE_HANDOFF_TEMPLATE.md) gives bounded inputs, acceptance/evidence requirements and copy-paste Astra/Codex instructions. These are documentation-only governance artifacts, not feature completion or production evidence.

**Product/business/performance strategy proposal (2026-11-15):** [Platform Product & Business Strategy](IMGENGINE_PLATFORM_PRODUCT_BUSINESS_STRATEGY_2026-11-15.md) covers free-versus-paid, Studio workflow, later API/Desktop/SDK channels, customer discovery, finance/CA-MBA and market hypotheses. [C17/Rust/Wasm/API/Desktop Performance Plan](IMGENGINE_PERFORMANCE_AND_MULTICHANNEL_ARCHITECTURE_2026-11-15.md) defines workload-specific measurements, C concurrency/RSS safeguards, target-specific code architecture and release gates. [STRAT-00 Agent First Move](IMGENGINE_STRATEGY_AGENT_START_2026-11-15.md) supplies a read-only Astra/Codex/human-engineer brief. **No pricing, new priorities, implementation milestones or production statuses were automatically approved by these docs.**

**Astra frontend-ready after merged PR #43 (2026-11-15):** The [P13 M1.2 frontend implementation handoff](ASTRA_P13_M1_2_FRONTEND_READY_HANDOFF_2026-11-15.md) identifies the validated Rust/Axum/Nuxt proxy M1.1 transport and the remaining browser form, type, workflow, editor and accessibility gaps. M1.3 parity and public release remain separate. Recorded CI: [7 jobs successful at PR head](https://github.com/Rofikali/imgengine/actions/runs/43683324448); this documentation update runs no UI/native tests.

## Start Here

**For an AI coding/review agent such as Astra, start with [Astra engineering start guide](ASTRA_ENGINEERING_START_HERE.md).** It defines source-backed scope, three bounded C17/Rust/Nuxt tracks, P13 sequencing, security and performance gates, and business review criteria.

| Document | Purpose | Audience |
| --- | --- | --- |
| [Infrastructure Audit (2026-11-15)](INFRA_SECURITY_OPERATIONS_AUDIT_2026-11-15.md) | Active P7/P8/P12/P14 Docker/Caddy source inventory, static/live control boundaries, actual-VPS blockers, secrets, supply chain, operations and CA/MBA economics. | Infra, security, SRE, release, Astra reviewers |
| [Frontend and Legacy Backend Audit (2026-11-14)](FRONTEND_LEGACY_BACKEND_AUDIT_2026-11-14.md) | Implemented Nuxt P5/P8/P12, incomplete crop/production, retained FastAPI/Celery, security/operations gaps and agent scopes. | Frontend, legacy/backend, security, product owners |
| [Native C/Rust Documentation Audit (2026-11-14)](NATIVE_C_RUST_DOCUMENTATION_AUDIT_2026-11-14.md) | Source-backed security, observability, HLD/LLD, FFI, performance and documentation conflicts with status/evidence. | Native C and Rust reviewers |
| [Native C/Rust Documentation Map](NATIVE_C_RUST_DOCS_MAP.md) | Original dated 81-document classification; historical snapshot rather than the complete current index. | All contributors |
| [Project Status & Decision Register](PROJECT_STATUS_AND_DECISION_REGISTER.md) | Living inventory of implemented, partial, deferred, legacy and blocked work, with evidence and decisions. | All contributors |
| [Browser-First Product Roadmap](PRODUCT_ROADMAP_BROWSER_FIRST.md) | Proposed image-tool routes, Rust/Wasm milestones, free/paid features, and business gates. | Product, architecture, engineering |
| [Change-Scoped Verification](CHANGE_SCOPED_VERIFICATION.md) | Fast developer-loop testing and AI token/time budget policy without weakening release gates. | All contributors, CI owners |
| [PRD (legacy asynchronous product)](PRD.md) | Historical durable-job SaaS scope and requirements; the current Rust MVP uses api.md and MVP_RELEASE_CHECKLIST.md. | Product, engineering, operations |
| [Engine Specification](ENGINE_SPEC.md) | Native C/assembly layout contract: size, border, crop, bleed, output, and performance boundaries. | Native engineers, bindings authors |
| [Rust API Contract](api.md) | Implemented synchronous Rust/Axum render, layout, and physical-sheet contracts. | Frontend, backend, and platform engineers |
| [Local Docker Rehearsal](LOCAL_DOCKER_REHEARSAL.md) | Local P12 candidate rehearsal and its explicit evidence limits. | Developers and release owners |
| [SaaS Contract (legacy)](SAAS_CONTRACT.md) | Historical FastAPI, queue, worker, storage, and durable-job contract. | Legacy-path maintainers |
| [Engineering Playbook](ENGINEERING_PLAYBOOK.md) | How a loop moves from a requirement to verified production evidence. | All contributors |
| [SRE Contract (legacy durable jobs)](SRE.md) | Retained FastAPI/Celery job/queue objectives and incident rules; not Rust MVP SLO evidence. | Platform and on-call engineers |
| [Security Operations (legacy controls)](SECURITY_OPERATIONS.md) | Legacy durable-job API-key/job-ownership controls and future tenancy gates; not implemented Rust paid tenancy. | Security and platform engineers |
| [Release Checklist (legacy durable-job)](RELEASE_CHECKLIST.md) | Historical asynchronous release governance; Rust physical-sheet release uses MVP_RELEASE_CHECKLIST.md. | Release owners |
| [Database Recovery (legacy)](DATABASE_RECOVERY.md) | Retained PostgreSQL durable-job backup/restore; not a dependency of the Rust ephemeral MVP. | Platform and on-call engineers |
| [Native Development](NATIVE_DEVELOPMENT.md) | Supported Linux toolchain and reproducible Loop A commands. | Native engineers, CI owners |
| [Native Benchmarking](NATIVE_BENCHMARKING.md) | Reproducible native performance measurement contract and evidence policy. | Native and performance engineers |
| [Linux Native Verification](LINUX_VERIFICATION.md) | Ubuntu 24.04 Docker verification gate for C correctness and security. | Native engineers and CI owners |
| [Rust FFI Boundary](RUST_FFI.md) | Safe ownership boundary over `libimgengine` ABI v1. | Rust and native engineers |
| [Rust Supervisor Foundation](RUST_SUPERVISOR.md) | Ephemeral single-engine request lifecycle proof. | Rust and platform engineers |
| [Rust Request Lifecycle](RUST_REQUEST_LIFECYCLE.md) | Transport-neutral request ownership, cleanup, timeout, and error contract. | Rust and platform engineers |
| [Scheduler Benchmark Contract](SCHEDULER_BENCHMARK_CONTRACT.md) | Decision gate for C execution and Rust admission evidence. | Rust and native engineers |
| [Scheduler Characterization Report](SCHEDULER_CHARACTERIZATION_REPORT.md) | Recorded decision gate result: keep C scheduler ownership. | Architecture reviewers |
| [HLD](hld.md) | Native architecture and performance constraints. | Native engineers |
| [LLD](lld.md) | Native module mappings, ownership, and call flows. | Native engineers |
| [Design Patterns](design_patterns.md) | Pattern guidance for the native implementation. | Native engineers |
| [v2 RFC](v2.0%20RFC.md) | Historical high-performance architecture proposal. | Architecture reference |
| [Architecture](architecture.md) | Implemented Rust/C/Nuxt first-MVP boundaries, retained legacy path, and open release gates. | Architecture and platform engineers |
| [Migration Plan](migration.md) | Reversible legacy-to-Rust migration position and retirement criteria. | Engineering and release owners |
| [Security Design](security.md) | Target security controls and migration gates. | Security and platform engineers |
| [Threat Model](threat-model.md) | Assets, threats, mitigations, and verification. | Security and engineering |
| [Deployment Design](deployment.md) | Hardened low-cost VPS operating model. | Platform and on-call engineers |
| [Performance Strategy](performance.md) | Native and end-to-end measurement gates. | Native and performance engineers |

## Documentation Rules

1. Mark each statement as **implemented**, **planned**, or **validated** when that distinction matters.
2. Define public behavior in a contract before implementing it in C, Rust/Axum, Nuxt, FastAPI, or a worker.
3. Update the matching contract and acceptance criteria in the same change as an externally visible behavior change.
4. Do not advertise benchmark targets until CI produces a reproducible benchmark result.
5. Prefer stable names and versioned payloads over undocumented path or process assumptions.

## Product Vocabulary

- **Photo:** a source JPEG or PNG.
- **Cell:** one positioned, scaled copy of the source photo on a sheet.
- **Sheet/canvas:** the final printable output containing one or more cells.
- **Layout job:** dimensions, grid, print-safety, color, and output parameters used to render a sheet.
- **Job:** a durable SaaS record in the legacy asynchronous architecture; the target synchronous architecture has no durable job artifact.
- **Control plane:** implemented Rust/Axum validation, authorization, lifecycle, and bounded admission; FastAPI remains the retained legacy control plane.
- **Execution plane:** retained C scheduler and native engine process pixels; legacy workers remain only on the retained legacy path.

## Status Legend

- **Implemented:** present in the tracked source; may still need tests.
- **Validated:** built or tested with recorded evidence.
- **Planned:** accepted requirement not yet implemented.
