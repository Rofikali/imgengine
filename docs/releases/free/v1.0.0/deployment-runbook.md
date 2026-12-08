# IMGENGINE Free v1.0.0 — Workers deployment and rollback runbook

**8 December 2026 — F5 final stabilization / owner-directed maximum progress (candidate IMPLEMENTED, NOT VERIFIED).** Existing PR #177 records eight owner observations; extend the same branch with shared local/production hosting checks and source-backed Wrangler discovery reconciliation. No policy weakened or deployment authorized. [Final publication stabilization](FINAL_PUBLICATION_STABILIZATION.md) controls next steps; complete exact-head CI then freeze one reviewed source, retain detached evidence and actual legal/license dispositions. Earlier local/unpushed claims and old candidate hashes below are historical; latest baseline main is `2207b630`. New-head tests NOT RUN at preparation.

**8 December 2026 — F5-TRUST-FINAL owner acceptance update (owner-reported).** The owner reports completion of all eight requested observations: account-wide MFA/recovery readiness, billing/spend review, satisfactory nine-tool device testing, physical sheet print/dimensions, independent PDF reader check, keyboard/assistive-technology acceptance, notice review and independent legal/licensing review. Do not infer missing measurements, billing amounts, reviewer dispositions, artifact identity or deployment consent. Earlier statements of missing owner observations are superseded only to this extent. Independent evidence assembly and exact-artifact authorization remain separate. Documentation-only; no release or provider action; new-head CI NOT RUN. [Owner acceptance record](OWNER_ACCEPTANCE_2026-12-08.md).

**Status: PREPARATION ONLY / NO-GO.** This replaces prior Pages-specific execution steps. No account action, deployment, credential creation, tag or rollback has occurred. The exact-artifact owner approval remains a separate prerequisite. See [A-to-Z](HOST_ON_CLOUDFLARE_A_TO_Z.md), [Workers plan](WORKERS_STATIC_PUBLICATION_PLAN.md) and [evidence matrix](evidence-matrix.md).

## Architecture and invariants

- Host the nine-tool browser-local Free site as Workers Static Assets in a dedicated Worker named `imgengine`.
- Use only `https://imgengine.alirofikr.workers.dev` for production. `workers_dev=true`; preview URLs disabled. Do not configure custom domains or routes.
- Preserve the current `white-tooth-f003` Worker. Before any future deployment, a read-only script inventory must confirm `imgengine` is absent; incomplete/forbidden inventory is a hard stop.
- Deploy only the already verified static archive with pinned Wrangler. No `main`, Worker code, bindings, secrets, service APIs, automatic Workers Builds, PR deployments or rebuild after approval.
- Maintain the zero-expenditure target. Current owner account screenshots are evidence of Free/no invoice/no payment method shown, not proof of a numeric zero balance or absence of unreadable resources.
- Cloudflare's official [Static Assets billing terms](https://developers.cloudflare.com/workers/static-assets/billing-and-limitations/) currently say static asset requests are free and unlimited and storage has no additional charge. The current candidate is 80 files / 1,051,343 bytes, within the Free limit of 20,000 files per Worker version and 25 MiB per file ([platform limits](https://developers.cloudflare.com/workers/platform/limits/)). The script-free config avoids metered Worker execution. Recheck the terms at approval; this says nothing about accrued charges or unrelated account products.

## Current review candidate and dispatch inputs

The former exact-main preflight [47811318315](https://github.com/Rofikali/imgengine/actions/runs/47811318315), artifact `16057387692`, and source `262ff02d5faad2f1b5ad48304776206279d50b86` are **superseded** because the compiled privacy notice names Cloudflare Pages. Current local source `5d591217de74cdd608861311a88634a7deb99335` corrects it to Workers Static Assets and has passed local Docker typecheck, 173 unit tests, static build/audit/guard, strict dependency audit and detached archive verification. It has no trusted GitHub CI/preflight artifact because the branch is unpushed. Do not dispatch using the old run/artifact. A fresh manual preflight must produce a new `candidate_run_id` after this source is reviewed and pushed with owner authorization.

| Manual workflow input | Candidate value |
|---|---|
| `candidate_run_id` | **Not available**; generate by fresh trusted preflight on the corrected source |
| `source_sha` | Local review source `5d591217de74cdd608861311a88634a7deb99335`; needs remote CI/preflight |
| `archive_sha256` | Local review tar `e0aaf07b3b98cf2fea047b9617476a45c53d7fa0a3fd0e3cecff1490cae9c76e` |
| `static_tree_sha256` | Local review tree `9d11364eeea9f8ab370462bc9a511391482a4429207cf5727d3d1a9ac5c0995e` |
| `wrangler.free-static.json` SHA-256 (signed approval field) | `3e54209b93eaa487f54b74e1d1b7e86e891722866b41813d2aef70b22f1f05b7` |
| Target and public URL | `imgengine` / `https://imgengine.alirofikr.workers.dev` |

The owner-managed GitHub Environment named `free-production` must contain these variables: `CLOUDFLARE_ACCOUNT_ID` (32 lowercase hex), `FREE_RELEASE_DEPLOYMENT_ENABLED=YES`, `FREE_RELEASE_WORKER_TARGET=imgengine`, and `FREE_RELEASE_OPERATOR_PUBLIC_KEY_B64` (trusted Ed25519 public key PEM encoded as base64). Required environment secrets are `CLOUDFLARE_API_TOKEN` and `FREE_RELEASE_AUTH_BUNDLE_B64`. Enable environment protection/owner approval. Never put token or private signing key in this repository, a PR, issue, chat, or candidate artifact. No value or credential has been configured by this work.

The auth bundle is a gzip-compressed tar, base64-encoded, with exactly these flat regular files: `acceptance`, `approval.json`, `approval.sig`, `hosting_billing_rollback`, `legal_privacy`, `licenses`, `provenance`, `sbom`, and `security`. The seven review records must be nonempty and independently approved. `approval.json` must bind action `deploy-imgengine-free-v1.0.0-cloudflare-workers-static-assets`, `account_id`, `worker_name`, `public_url`, `source_sha`, `wrangler_config_sha256`, `archive_sha256`, `static_tree_sha256`, `issued_at`, `expires_at`, and `evidence_sha256` for the seven review records. `approval.sig` is an Ed25519 signature over the exact approval JSON bytes. The workflow enforces a 48,000-character encoded-secret cap and a 50 MiB uncompressed bundle cap.

The owner-supplied Cloudflare AI result reports Workers Free, one existing Worker, and the target Worker name/hostname available; its billing credential cannot read billing state. It is an account-side observation, not deployment authorization. Current `white-tooth-f003` configuration was requested for a fresh baseline but has not yet been returned. The workflow performs a fresh Worker collision check immediately before deployment.

## Remaining owner/reviewer inputs

- [ ] Provide the fresh, timestamped read-only `white-tooth-f003` baseline: account-selected Worker name, hostname, routes/domains, `workers_dev`/preview state, bindings by name/type only, and observability/logging settings. Do not include secret values. Confirm it was not changed.
- [ ] Resolve billing evidence with a billing-capable account view if available: plan, billing period, billable usage/charges, subscriptions and invoices. If still inaccessible, the signed hosting review must name the scope limitation and must not claim accrued charges are zero.
- [ ] Independent reviewer disposition for privacy/terms/support notice text, operator contact/retention disclosures, incident handling and applicable Indian obligations. Record reviewer, date, exact reviewed source and any caveat in the private `legal_privacy` evidence.
- [ ] Independent license disposition for all shipped packages and third-party data/notices, including the Adobe Core 14 font metric data; reconcile the production SBOM and distributed license notice in `licenses` and `sbom` evidence.
- [ ] Complete acceptance record for the nine tools, keyboard/accessibility review, real-device/mobile review, independent PDF rendering and physical print checks. Mark unavailable checks NOT RUN; do not infer them from CI.
- [ ] Owner-reviewed security and rollback/withdrawal plan, including first exposure disablement of only `imgengine`, preservation of `white-tooth-f003`, and the live verification/incident owner. Keep this in `security` and `hosting_billing_rollback` evidence.
- [ ] After the above evidence is complete, sign the approval over the exact artifact identities in this runbook. Separately authorize dispatch of the manual production workflow. Tagging/release publication remains a separate decision after hosted acceptance.

These inputs are intentionally not inferred from the green CI, account Free status, hostname availability, or a read-only candidate build. No new payment method, paid plan, secret, signing key, or credential has been created by this work.

## Pre-deployment checklist

1. Require merged, reviewed source and successful exact-main required CI.
2. Run the manual candidate preflight on that exact source and review archive SHA-256, static tree SHA-256, per-file checksums, SBOM, license inventory and Wrangler config digest.
3. Complete release notices, independent legal/privacy/security/license reviews, all nine feature acceptance, and manual accessibility/device/physical-print checks. Record NOT RUN accurately.
4. Prepare the seven detached evidence files and Ed25519 signature over the exact source, archive/tree/config hashes, account, Worker, public URL, expiry and action. Trusted public key and private evidence remain out of Git.
5. Configure the protected GitHub `free-production` environment only with owner-managed approvals and current values. The deployment-enable value must remain unset until separate exact-artifact deployment approval. A narrowly scoped token is owner-managed; this work has not created one.
6. Dispatch the manual deployment workflow only with the approved candidate run ID and exact source/archive/tree digests. Verify target absence and dry-run before its deploy step.

## Live verification after authorized deployment

Check all 13 public routes (home, nine tools and three notices), plus true 404s for unknown and API paths. Check TLS/redirects, CSP, `X-Content-Type-Options`, `X-Frame-Options`, `Referrer-Policy`, caching, direct-load/reload, mobile layout, no analytics injection, and no image-data requests. Confirm no preview URL, script or binding appeared. Preserve only redacted results. This host test has not run.

## Rollback / withdrawal

**Initial public exposure:** stop additional deployment dispatches; disable the `imgengine` workers.dev subdomain in the Worker’s settings; confirm that the production URL no longer serves the site; preserve incident evidence and notify the release owner. Do not disable or delete `white-tooth-f003`.

**Later update:** identify the last independently verified Worker version and artifact digest, then use Cloudflare’s documented version rollback to restore that version. Confirm active version, static digest, headers, all routes and 404 behavior. A rollback action changes production state and needs the same incident owner control; no rollback rehearsal is complete.

Cloudflare docs: [Workers Static Assets](https://developers.cloudflare.com/workers/static-assets/), [workers.dev routing](https://developers.cloudflare.com/workers/configuration/routing/workers-dev/), [rollback](https://developers.cloudflare.com/workers/versions-and-deployments/rollbacks/). Provider behavior/pricing must be checked again at release time.
