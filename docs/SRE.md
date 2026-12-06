# IMGENGINE SRE Contract

**6 December 2026 — F5-HOST-WORKERS-01 (documentation candidate; implementation not started).** Owner requests recording the Cloudflare evidence and Workers Static Assets Free migration plan. Dedicated `imgengine` target; preserve `white-tooth-f003`; retain nine browser-local tools and zero hosting expenditure target. Owner-supplied screenshots/report show Workers Free, no invoices/payment method and free entitlements; total accrued charges and inaccessible inventories remain unverified, MFA enforcement still pending. Existing Pages machine contract and verifier remain unchanged; no deployment to either host, no new features, spend, credentials, analytics, ads or domain. Main `732793af` integration 12/12 and preflight 3/3 passed on 5 December; candidate NOT APPROVED. New-head CI NOT RUN at preparation. [Canonical migration and owner evidence](releases/free/v1.0.0/WORKERS_STATIC_PUBLICATION_PLAN.md). NEXT: review documentation, then migrate manifest/schema/verifier/configuration/CI together with negative tests; prior Pages instructions below are historical for migration planning, not deployment authority.

> **Applicability notice (2026-11-14):** The `/api/generate`/Celery/Redis/PostgreSQL queue SLOs and recovery procedures below belong to the **retained legacy durable-job backend**. They are not measured SLOs or incident-response proof for the synchronous Rust P12 service. See [frontend and legacy backend audit](FRONTEND_LEGACY_BACKEND_AUDIT_2026-11-14.md), [MVP release checklist](MVP_RELEASE_CHECKLIST.md) and [P14 actual-host runbook](P14_ACTUAL_VPS_EVIDENCE_RUNBOOK.md). Retain these procedures if the legacy backend is operated.

## Service Objectives

| Indicator | Objective | Measurement |
| --- | --- | --- |
| API availability | 99.9% monthly | Successful `/readyz` probes |
| Job acceptance | 99.5% monthly | `POST /api/generate` non-5xx responses excluding client errors |
| Job completion | 99% daily | `completed / (completed + failed)` for accepted jobs |
| Queue publication | 99.9% daily | No sustained increase in `imgengine_queue_publication_failures_total` |
| Processing latency | p95 under 30 seconds | `worker_task_duration_seconds` over a 15-minute window |

## Alert Response

1. Confirm API, worker, Redis, PostgreSQL, and storage readiness.
2. Search JSON logs by `trace_id`; retrieve the authorized job timeline by `job_id`.
3. For queue failures, stop accepting risky deployment changes, inspect Redis connectivity, and retry only idempotent submissions.
4. For engine failures, preserve the safe error code and fixture metadata, then add a regression before changing native code.
5. Record impact, timeline, cause, mitigation, and follow-up owner in the incident review.

## Logging Policy

JSON stdout is the primary production signal. Rotating files under `/data/logs` are a node-local recovery aid, not the durable source of truth. Ship stdout to a managed collector before multi-node deployment. Never place customer image bytes, API keys, credentials, or unredacted filenames in logs, metrics, traces, or alerts.

## Recovery Evidence

The single-node Docker deployment uses a named PostgreSQL volume and verified custom-format dumps. Follow [Database Recovery](DATABASE_RECOVERY.md) for backup, restore, retention, and quarterly restore-drill requirements. Treat `docker compose down -v` as destructive: it removes the PostgreSQL volume.
