# IMGENGINE Free v1.0.0 — Workers Static Assets publication plan

**7 December 2026 — F5-WORKERS publication engineering IN PROGRESS.** PR #170 merged at `e7b3a8af510b50b0e5765b37605299f8898a28db`; exact post-merge CI [47725058083](https://github.com/Rofikali/imgengine/actions/runs/47725058083) passed all 12 checks, and detached candidate-evidence tests passed. Read-only preflight [47738493610](https://github.com/Rofikali/imgengine/actions/runs/47738493610) passed static output generation and Wrangler dry-run; local smoke exposed a test expectation mismatch (`no-referrer` expected versus generated `strict-origin-when-cross-origin`). The follow-up updates the expectation and emits expected/actual header details; new CI and preflight are pending. The owner selected only `https://imgengine.alirofikr.workers.dev`; previews stay off. Preserve the existing `white-tooth-f003` Worker. Host selection does not authorize deployment.

**Publication remains NO-GO.** The merged Workers implementation passed required main CI at `e7b3a8af510b50b0e5765b37605299f8898a28db`; the follow-up smoke assertion remains unreviewed and unverified. No Cloudflare deployment, credential creation, spend, public release or tag is authorized. A separate approval must bind the final exact source SHA, archive digest, static-tree digest, Wrangler config digest, account and destination.

## Account evidence and limits

The account facts below were supplied by the owner on 6 December, not independently read by this repository agent. They are not billing certification. Do not publish screenshots, account identifiers, email, tokens, deployment IDs or private review records.

| Observation | Scope and disposition |
|---|---|
| Workers Free active; no payment method or invoices displayed; free entitlements reported | Supports the $0 hosting target. It does not establish accrued charges or a numeric $0 balance. |
| Current-month Billable Usage view said “No data”; billing API returned 403 | Not a numeric zero and not an account-wide bill; record the unavailable scope in final owner review. |
| One accepted Super Administrator; individual MFA reported enabled | Account-wide MFA enforcement and recovery readiness remain unverified. |
| Existing `white-tooth-f003` | Reported assets-only, without routes/custom domain/bindings, with previews off. Preserve it unchanged. |
| `imgengine` Worker | Reported absent at prior lookup. The deployment workflow now checks the complete readable script inventory and stops if the target exists or inventory is incomplete. |
| Pages, zones, KV, D1, Queues, Durable Objects, AI Gateway | Reported empty on the readable surface. R2, Vectorize, Images, Stream, Load Balancing, Logpush and token/OAuth inventory remain inaccessible or unconfirmed. |
| Logs, traces, Web Analytics/RUM | Reported no recent events and analytics disabled; this does not prove no provider metadata processing or retention. Retention remains unavailable/not shown. |

Owner should independently confirm unreadable inventory, MFA/recovery, billing evidence and spending controls before deployment approval. No token or account setting has been created or changed. A billing alert is not a hard cap. Avoid asking again for facts already supplied unless they are stale or inconsistent.

## Product and hosting contract

Retain all nine browser-local tools: resize, crop, compress, rotate, convert, photo sheet, signature maker, application photo and image to PDF. No arbitrary PDF parsing, server image upload, executable Worker code, backend, bindings, paid services, analytics, advertising, domain purchase or unrelated native/Pro work.

The release target is a manually invoked, pinned Wrangler upload of the audited static directory to the dedicated `imgengine` Worker on the existing Workers Free account. `workers_dev=true` enables the selected production URL; `preview_urls=false`. Do not enable Workers Builds or deploy on push/PR. Keep `_headers`, the 404 document and all nine route outputs in the artifact. `run_worker_first=false`; no `main`, routes or bindings in Wrangler config. The Worker absence check protects the existing account state immediately before a future authorized deployment.

Cloudflare documents static asset delivery as free/unlimited requests under current terms and lists Workers Free asset count/size limits. These provider terms can change; verify the current plan and artifact limits at final approval. Do not interpret this as a permanent price guarantee or proof that account usage is $0. [Static Assets](https://developers.cloudflare.com/workers/static-assets/), [billing and limits](https://developers.cloudflare.com/workers/static-assets/billing-and-limitations/), [headers](https://developers.cloudflare.com/workers/static-assets/headers/).

## Milestone status

| Task | Candidate implementation | Acceptance still required |
|---|---|---|
| F5-HOST-WORKERS-01 | Manifest/schema, validator, security headers and release docs target Workers Static Assets and `imgengine`. | PR review, CI and verify no active Pages contract remains in release paths. |
| F5-WRANGLER-01 | `wrangler.free-static.json`; isolated `wrangler@4.171.0` lock; config, artifact and local static-host checks. | Docker install/audit/tests, real static build and dry-run output review in PR CI. |
| F5-DEPLOY-AUTH-01 | Ed25519 approval action binds account, Worker, production URL, source, archive/tree and config hashes plus seven detached evidence files. | Negative tests, fresh exact-artifact signed approval and external trusted public key. |
| F5-CI-DEPLOY-01 | Manual workflow only, protected `free-production` environment, source/artifact checks, no rebuild, target absence check and post-deploy smoke. | PR CI/review; owner must configure protections and existing approval/token materials. Evidence bundle is gzip/base64 in one environment secret, capped at 48,000 chars; if the signed seven-record bundle exceeds that, stop and design a private transport rather than dropping evidence. Workflow must not run until separate exact-artifact deployment approval. |
| F5-HOST-HDR-01 | Existing strict CSP and `_headers` checks retained; local static-host and live smoke cover headers/routes/404s. | Candidate CI and, only after approval, real-host checks across routes. |
| F5-HOST-ROLLBACK-01 | Candidate procedure covers disabling `workers.dev` exposure and selecting a known-good version. | Operator rehearsal/evidence and explicit incident owner decision; no rollback performed. |
| F5-TRUST-FINAL / F5-RC-01 | Independent, non-deployment preparation continues. | Legal/privacy/support/license review, exact artifact/SBOM/license/provenance evidence, account/billing evidence, print/device/AT/PDF acceptance, freeze and signed approvals. |

## Rollback and stop conditions

For an initial release incident, stop further deployment runs and withdraw public access by disabling the `imgengine` Worker’s workers.dev subdomain; verify the selected URL no longer serves the release and retain logs/evidence. For an update, use the Cloudflare version/deployment rollback only to a previously verified known-good artifact; verify the active version and public responses. Do not delete or alter `white-tooth-f003`. Wrangler version rollback is a new deployment action and requires the same operational approval. No public rehearsal or rollback has occurred. [Cloudflare rollback documentation](https://developers.cloudflare.com/workers/versions-and-deployments/rollbacks/).

## Durable evidence / next actions

**7 December continuation:** PR #170 merged at `e7b3a8af510b50b0e5765b37605299f8898a28db`; exact post-merge run [47725058083](https://github.com/Rofikali/imgengine/actions/runs/47725058083) passed all 12 required checks and detached evidence tests passed. Manual preflight [47738493610](https://github.com/Rofikali/imgengine/actions/runs/47738493610) passed source/security, release-plan identity, frozen installs, audit, unit/type/browser-local regression, static generation and Wrangler dry-run. It failed local static hosting smoke because the test expected `no-referrer` while generated `_headers` correctly specifies `strict-origin-when-cross-origin`; this does not indicate a product header defect. Follow-up commit `77929a5` corrects the expected value and includes precise expected/actual annotation details. Its PR CI and rerun preflight are pending; no static-host PASS, candidate archive, or production evidence is claimed yet.

PR #170 initial head `202985bbe237e2c458bebdf243fc1be81b1c13b6` passed all 12 required integration checks in [47647481433](https://github.com/Rofikali/imgengine/actions/runs/47647481433), including browser quality and `CI verification gate`; detached contract tests passed in [47647481445](https://github.com/Rofikali/imgengine/actions/runs/47647481445). Manual preflight [47648104079](https://github.com/Rofikali/imgengine/actions/runs/47648104079) passed release-plan identity, source-lock security, tool install/audit, and unit/type/browser-local regression, but failed at step 8 `Generate source-bound static output and validate privacy/CSP allowlist`; later static browser/archive evidence steps were skipped. The action annotation reports exit code 1 but no failed subcommand. The workflow now splits Wrangler dry-run and local static-host smoke into separate diagnostic steps. Candidate artifact and release preflight are not accepted.

Local branch checks in Ubuntu 24.04 Playwright Docker (`mcr.microsoft.com/playwright:v1.58.2-noble`, image digest `sha256:6446946a1d9fd62d9ae501312a2d76a43ee688542b21622056a372959b65d63d`; Node 24.13.0; pnpm 10.34.9): Wrangler install and `pnpm audit --audit-level low` PASS with no known vulnerabilities; static config PASS; publisher tests 8/8 PASS; publication guard/signature/notice tests 4/4 PASS; `git diff --check` PASS. `wrangler --version` did not complete within a 25-second timeout. The same-PR step split and docs update are pending new-head CI. Historical Pages candidate hashes are not Workers artifact evidence.

Next: finish the Docker publisher tests/audit and static-host check; review all active release docs and artifact/approval paths; run the required PR CI; correct failures on this branch; then report the exact PR head and CI. After merge, independently verify main. Keep all account, legal, manual acceptance, exact-artifact approval, deployment and release-tag gates separate. No auto-merge, deployment, tag or spending.
