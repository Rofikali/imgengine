---
name: imgengine-native-first
description: Execute IMGENGINE native C17, CLI, C SDK, Rust FFI/SDK/supervisor/API and headless Pro/Studio milestones with exact-revision verification; defer Product Platform frontend until native acceptance. Use for native implementation, Docker, CI, security, review and continuation requests.
---

# IMGENGINE native-first skill

For instrumentation work, follow the [native audit](../../../docs/OBSERVABILITY.md#native-instrumentation-audit-14-december-2026) in roadmap order. Trace actual producers, consumers and lifecycle before enabling or retiring logging. Test current and peak reservation bytes and overflow totals after quiescence. Measure overhead against the verified parent with the same driver. Exercise failure, recovery, TSan, ASan/UBSan and both output streams with synthetic private markers. Keep raw ABI requests silent, instrument only bounded numeric data in C and defer application exporters to Rust after C-EXIT. Update this skill, the five engineering records and affected design and security contracts together.

Read root AGENTS.md and applicable imgengine/AGENTS.md, backend/AGENTS.md or infra/AGENTS.md. Read [Astra handoff](../../../docs/ASTRA_NATIVE_FIRST_HANDOFF.md), [roadmap](../../../docs/NATIVE_FIRST_ENGINEERING_ROADMAP.md), [product contracts](../../../docs/NATIVE_FIRST_PRODUCT_CONTRACTS.md), [Docker runbook](../../../infra/NATIVE_PHASES.md), [frontend gate](../../../docs/NATIVE_FIRST_FRONTEND_INTEGRATION.md) and current next.md/live-status.md.

1. Inspect actual worktree, main, open PRs and exact-head CI. Never assume a previous snapshot is current. Reconcile PR #178 if still open. Preserve Free history and deployment.
2. Select the next approved unaccepted milestone. C17-only implementation first, including C ABI/CLI/SDK; Rust features after C-EXIT using a verified C artifact; combined integration and headless product verification before NATIVE-EXIT; future frontend separate approval.
3. Write a narrow invariant and test oracle. Inspect source reachability, memory ownership, concurrency, resource limits and ABI. Reproduce findings; don't claim exploits without evidence. Adopt Linux-inspired independent implementation, not unauthorized copied code.
4. Use authorized Ubuntu 24.04 Docker development. Select appropriate C-only, Rust artifact consumer or combined lane from infra runbook. Preserve required CI and fail-closed scope selector. No paid services, production network, privileged workaround or new frontend.
5. Implement/test/review, record command/results/revision and residual risks. Synchronize all five required engineering docs plus affected specifications; use exact evidence rather than status guesses.
6. Commit scoped changes, PR, required CI, review and merge only within policy; verify main. Proceed with next compatible task in current session, no arbitrary cap. Stop for genuine blockers, preserve unrelated work, no background or scheduled work.
7. Final report: completed vs pending, tests actually run, exact SHAs/CI/PR links, risks, rollback, next action. No publish/deploy/spend/third-party code import without applicable approval.

Use seven engineering levels plus Linux/SRE, CISSP/security, CCIE and CA/CFO/MBA management lenses; these are review perspectives, not independent certifications.
