# IMGENGINE — Agent-owned documentation and engineering activity protocol

**4 December 2026 — FREE-PUBLISH-HANDOFF-01 / Phase 3:** Owner selects IMGENGINE Free publication preparation in Codex. #165 merged at `2d50b20375b0656fed5cc681acdff7b93dbb789d`; main integration 47247308162 (12/12), evidence 47247308125 and security 47247308048 passed. Nine tools implemented, all four browser profiles passed; manual print/device/AT/PDF viewer and F5 acceptance remain. [Current Codex publication handoff](../releases/free/v1.0.0/CODEX_PUBLICATION_HANDOFF.md) controls next work; reconcile stale five-tool release plan and Pages/Workers discrepancy, no inferred final scope or deployment approval. Maximum-progress Free-only, no new arbitrary PDF parsing before separate admission, no unrelated native/Pro work, no CI bypass, spend, schedule or unauthorized deployment. Prior #165 failures historical. Documentation-only candidate, new CI not yet run.


**3 December 2026 — FREE-PDF same-PR recovery and harness adoption:** PR #165 head `335966ad38b172bc03106fa3e8453a238fe95db7` failed [browser matrix](https://github.com/Rofikali/imgengine/actions/runs/47024275036/job/143973286442) (seven desktop Chromium failures: PDF route 48px overflow at 320px, shared navigation 22px overflow in six tests); 10/12 integration jobs, detached evidence and lockfile audit passed. Hypothesis: nine desktop links exceed available flex width; PDF intrinsic file control and full-width action sizing overflow narrow workspace. Allow desktop header wrapping without hiding links; constrain PDF label/input/fieldset and border-box actions within available width. Retain all existing browser assertions and profiles; later profiles not run on failed head. Candidate runtime NOT RUN; require fresh exact-head CI, then main evidence. Owner requested methodology transfer; [Free engineering contract](FREE_HARNESS_CONTINUATION.md) applies only verified planning/checkpoint principles, not autonomous dispatch. No native/Pro work, new dependency, publication or expense.


**Binding owner instruction — maximum-progress `go ahead` (1 December 2026):** On each manual continuation, inspect live work and current CI; complete as much safely compatible Free-only work as the session permits, including implementation, tests, review, corrections, documentation and integration when all required checks and authorization allow. Batch related changes on one non-main branch, keeping one active integration PR; no arbitrary PR count or one-small-change-per-turn restriction. Fix an existing active PR before opening another. Do not stop merely after one subtask while further authorized work is safe and feasible; stop at genuine pending verification, access/tool limits, unresolved risk, independent acceptance or release gates. Record exact evidence, remaining blocker and next action; do not claim asynchronous work or promise later delivery. Preserve all trusted CI/security policies, no paid services, Pro work or production deployment/release without separate authorization. This supersedes historical numerical quotas and narrower continuation wording; does not override safety or independent release gates.

**1 December 2026 — FREE-SHEET-01 print-density and acceptance batch:** #159 merged at `bd9b0d0ad4bcedf33df6cfba5029a0cdfec067ef`; [PR CI](https://github.com/Rofikali/imgengine/actions/runs/46622742257), [PR candidate-evidence checks](https://github.com/Rofikali/imgengine/actions/runs/46622742121), [main full CI](https://github.com/Rofikali/imgengine/actions/runs/46625320508) (all 12 jobs) and [main candidate-evidence checks](https://github.com/Rofikali/imgengine/actions/runs/46625320509) passed. Sixth Free route accepted in tested scope. This candidate batches `local-sheet-density.ts` bounded PNG chunk structure scan and pHYs replacement with CRC, 150/300 DPI (5906/11811 pixels/m), preserved compressed image data via Blob slices, 64 KiB read window, 8192-chunk and existing 48 MiB encoded-output ceilings; no claim of full PNG validation or exact browser heap. `local-sheet-png.ts` integrates metadata before returning, tests cover replacement/idempotence, malformed structure, cancellation, size ceiling, window crossing and CRC fixtures. Editor guides actual-size printing and warns of printer margins/density support. Extend real browser 150 DPI density readback and add A4 300 DPI synthetic dimensions/density/size/timing case; expected static shard count 68, discovery/runtime/typecheck/docs checker NOT RUN in connector session. No real physical print or heap evidence claimed. See repository-relative checklist `docs/engineering/FREE_SHEET_PRINT_ACCEPTANCE.md`. No dependency, native/API, backend, Pro, spending or deployment changes. Release evidence must be regenerated on independent exact freeze; F5/manual OS/AT, physical printing and memory acceptance remain open. Rollback as a unit.

**NOW:** verify candidate exact head and main; fix same PR if needed; obtain actual print/device evidence and reconcile release scope; then continue other authorized Free improvements where independent gates allow. No quota; older NOW statements historical.

**Effective on adoption (2026-11-21).** This is the controlling documentation rule for Codex, other AI agents, human developers, reviewers and maintainers. **Documentation is authored by the engineer doing the work, while that work happens. It is never generated from PR events or inferred from PR state.**

## 1. Mandatory updates during real work (not after a PR)

Every meaningful engineering action—creating/editing/removing source, tests, CI, infra, designs, contracts, security controls, dependencies, or project docs—requires a truthful *contemporaneous* written record. Record at least one entry per bounded action or work session; do not generate empty reports for trivial keystrokes.

**At the start, before changes:** inspect current code, open work, applicable scoped `AGENTS.md`, and active status. Create/update a task ID in `next.md` and `docs/engineering/live-status.md` with responsible agent, baseline, goal, affected paths, timestamp/date, planned tests, remaining risks, and status `IN_PROGRESS`. Record `PLANNED` only for not-yet-started work.

**While changing anything:** after each meaningful change batch, update the same work entry: actual files changed, what changed, why, progress, new failures/decisions and remaining steps. In the *same working tree and implementation commit*, synchronize these four roots:
- `AGENTS.md` — current binding/agent-operating implications and a short dated task handoff/reference (preserve durable rules);
- `next.md` — actual `IN_PROGRESS`, `BLOCKED`, `IMPLEMENTED`, `VERIFIED`, or `COMPLETED` task status with NOW/NEXT/blockers;
- `README.md` — current user/operator-facing behavior, scope, limitations or concise task checkpoint;
- `skills.md` — repeatable implementation/verification commands or precise link to procedure and status.

Do not blindly rewrite large documents. A concise and *meaningful* update, reference and evidence belongs in each. Update affected scoped `AGENTS.md`, HLD/LLD/ADR, API/ABI, C/Rust FFI, tests, security, threat model, SRE/observability, Linux/Docker, CCIE networking, privacy, financial/CA-MBA, management, and release notes only where the work actually changes their contracts. If a document is unaffected, explicitly say `reviewed — no contract change` in the task entry instead of inventing facts.

**Before stopping, handing off or committing:** update all records to the *actual current* state, document tested commands/environment/commit SHA (or label `uncommitted; no immutable SHA yet`), and name one next action. If stopped early, leave `IN_PROGRESS` or `BLOCKED`, do not fabricate a finish. If tests were not run, mark `NOT RUN`. Never defer this documentation to a future PR or a separate documentation-cleanup PR.

## 2. Truthful engineering states

| State | Meaning; evidence required |
| --- | --- |
| `PLANNED` | An authorized goal exists; implementation not yet started |
| `IN_PROGRESS` | Actual work begun; record changed paths and outstanding steps |
| `BLOCKED` | Real obstacle; include error/evidence, owner and unblock condition |
| `IMPLEMENTED` | Scoped code/docs written, but required verification incomplete; not a PASS |
| `VERIFIED` | Required scoped tests have actually passed for the recorded SHA/environment; broader gates must be explicitly marked pending if so |
| `COMPLETED` | Task acceptance criteria, required verification and documentation handoff all satisfied; record evidence and next work |

**Work completion is not PR merge or public release.** `RELEASED` additionally requires explicit independent legal/privacy, security, supply-chain, infrastructure/rollback, business/CA-MBA and owner approval. A merged PR, passing partial test or CI status alone never changes a work item to `COMPLETED` or a product to `RELEASED`.

## 3. Explicitly retire PR-driven documentation

The former `.github/workflows/milestone-status-sync.yml`, its unit workflow, and `scripts/milestone-sync*` / `scripts/milestone-status-publication*` are retired. No schedule, PR lifecycle event, bot branch or generated milestone dashboard shall edit `next.md` or `docs/engineering/live-status.md`. Remove the `BEGIN/END AUTO-GENERATED PR MILESTONES` region from `next.md`; both are now **agent-maintained, human-readable task records**.

Pull requests may still be used for normal code review and merge authorization. **They do not create, overwrite, publish or update documentation and never determine task status.** The engineer must write docs as part of the work *before* a PR exists, if a PR will be used at all.

A read-only local/CI diff checker may **reject omitted documentation**, but it is never a documentation writer, PR-status reader or autonomous agent. It checks changed paths; it cannot prove the content truthful. Human review and actual tests remain essential.

## 4. Mandatory review lenses (proportionate to change)

- **L1–L2:** understand requirement, bounded diff, unit/edge tests, usage and errors.
- **L3–L4:** architecture HLD/LLD, API/ABI, C/Rust lifetime/FFI, integration, security and rollback.
- **L5–L7:** product-family compatibility, dependency sequencing, system trade-offs, evidence-backed performance, maintainability and long-term strategy.
- **CISSP/security:** threats, privacy, secrets, supply chain, permissions, incident and risk ownership.
- **CCIE/networking:** DNS/TLS, ingress/egress, trust boundaries, concurrency/backpressure, availability.
- **Linux/SRE:** reproducible Docker/Linux, deployment safety, resource ceilings, observability, recovery, SLO/test evidence.
- **CA/MBA/management:** cost ceilings, unit economics, user impact, opportunity cost, release decisions and approvals.

Apply only relevant lenses, noting `not applicable` when so. No unsupported micro/nanosecond benchmark claims, security waivers, new Python server path, involuntary costs, automatic merge, tag or deployment.

## 5. Agent task template

```text
Task ID: IMG-...       Owner/agent: ...
Updated (UTC): ...     Status: PLANNED | IN_PROGRESS | BLOCKED | IMPLEMENTED | VERIFIED | COMPLETED
Goal and scope: ...
Actual files changed + reason: ...
Documentation synchronized: AGENTS / next / README / skills / affected scoped docs
Architecture/security/network/SRE/finance impact: ...
Commands and evidence: PASS/FAIL/NOT RUN, environment and SHA (if committed)
Risks/blockers and rollback: ...
NEXT exact bounded action: ...
```

Read and update [live work board](../../next.md), [agent-maintained engineering log](live-status.md), and the relevant scoped AGENTS on **every** work handoff. Existing Free v1.0.0 remains **NOT_RELEASED** until independent owner authorization.
