# IMGENGINE Free v1.0.0 — Workers Static Assets publication decision and migration plan

Date: 2026-12-06. Task: F5-HOST-WORKERS-01 (documentation prepared for review; implementation not started). Owner requests documentation in a PR after supplying Cloudflare account assessments and billing screenshots. Agent: ChatGPT. Baseline: `732793af704751fb8655f988846480911ea13e6f`. This records the owner-requested direction for Phase 3, not an exact-artifact authorization or a provider change.

**NO-GO for publication.** Workers Static Assets Free is the selected target for migration planning. Existing Pages-specific manifest, schema, verifier and executable gates remain unchanged in this documentation-only PR; they are not authority to deploy to either platform. Do not deploy until the new contract is implemented, reviewed, tested and independently authorized. Historical Pages records are retained, not reinterpreted as Workers evidence.

## 1. Account evidence and remaining uncertainties

Owner supplied three dashboard screenshots and two read-only Cloudflare AI reports on 6 December. These are owner-provided observations, not independent API calls by the repository agent. Keep originals, account identifiers, email addresses, deployment IDs, billing exports and private review records outside this public repository.

| Observation | Evidence and disposition |
| --- | --- |
| Workers Free active; no payment method; no invoices displayed | Owner dashboard screenshots; supports zero-spend plan, not a certified accrued balance |
| Current Month Billable Usage, Spectrum daily view: No data | Not a numeric zero and not an account-wide bill |
| Entitlements tier free; capabilities empty | Owner-supplied API report; no paid entitlements reported |
| Subscriptions/billing API HTTP 403 | Billing scope absent; direct total charges and billing period not verified |
| One accepted Super Administrator; user-level 2FA enabled | Reported by Cloudflare AI; account-wide enforcement remains false |
| Account-wide MFA, recovery and OAuth/token inventory | Owner must confirm recovery readiness and enforcement; token/OAuth inventory not readable; no token creation authorized |
| Existing white-tooth-f003 | Reported assets-only, no executable user script, no bindings/custom routes, preview URLs disabled; preserve unchanged |
| Proposed imgengine Worker | Reported absent at lookup (404); recheck name and destination immediately before authorized deployment |
| Pages, zones, KV, D1, Queues, Durable Objects, AI Gateway | Reported empty on readable surface |
| R2, Vectorize, Images, Stream, Load Balancing, Logpush | Not independently confirmed; access limited by permissions; inspect without enabling |
| Web Analytics/RUM | Reported disabled; keep disabled for launch |
| Delivery metadata | Cloudflare processes request/network metadata; no inference of zero logs or India-only residency from no script, no Logpush or Free plan |
| Account audit logs | Reported readable; applicable retention, access and incident response require separate review |

Owner actions: verify working MFA and securely retain recovery codes before enabling account-wide enforcement; review billing/spend controls and unavailable resource inventories read-only; retain dated actual results privately. No secret values or backup codes in Git, chat or logs. A billing alert is not a hard spending cap. No payment method, paid plan or product activation. Reconcile actual accrued usage evidence or explicitly document its limitation and disposition before GO. Do not repeat already provided facts unless they have become stale or contradictory.

## 2. Product and architecture boundary

Retain nine browser-local tools: resize, crop, compress, rotate, convert, photo-sheet, signature-maker, application-photo, image-to-pdf. No feature expansion, arbitrary PDF parsing, native/Pro work, server image uploads, C/Rust API, Node/Nitro runtime, SSR, paid API, VPS, D1, R2, KV or other service bindings. Browser Web Workers are client-side processing, not executable Cloudflare Workers.

GitHub protected main → exact source CI → verified static build and immutable archive → detached evidence and owner signature → manual release gate → pinned Wrangler uploads only approved assets → dedicated assets-only Worker `imgengine` on the existing account's workers.dev subdomain → live verification. No automatic Workers Builds, PR previews, executable edge code or deployment on push. Do not repurpose white-tooth-f003. Public URL is prospective until verified.

Current Cloudflare documentation supports assets-only deployments, custom 404s and static headers. Static asset request pricing is free under current terms and limits; this is not a permanent pricing, availability or unlimited capacity guarantee. Verify actual plan, file and build limits before launch. Budget $0 / INR 0 for hosting; GitHub CI within available allowances; owner time and maintenance still cost resources. No domain purchase or ads now.

## 3. Implementation work packages (planned, NOT RUN)

| Task | Acceptance criteria |
| --- | --- |
| F5-HOST-WORKERS-01 | Atomically migrate active release manifest/schema, validator, distribution contract, approval action, runbooks, references and tests. Reject mixed Pages/Workers configurations and old approvals. Preserve historical evidence. |
| F5-WRANGLER-01 | Pin Wrangler and lock dependencies in reviewed isolated tooling; validate static-only config, asset directory, destination and dry-run output. Reject main, script fallback, unexpected bindings, routes, previews, secrets, redirects or extra uploaded files. No live deployment in test. |
| F5-DEPLOY-AUTH-01 | Adapt existing Ed25519 verifier, bind account/Worker/public destination, source SHA, archive/tree hashes, evidence digests, action and expiry; trusted key external. Negative tests for stale Pages approval, destination mismatch, expired/altered signature and missing evidence. |
| F5-CI-DEPLOY-01 | Manual workflow_dispatch only; protected trusted workflow/ref, exact required CI, independent signed approval, no rebuild after approval; verify archive before safe extraction and recheck uploaded tree. Pin actions/tooling, least privilege, no credentials in PR workflows. A manual dispatch is not by itself independent approval. |
| F5-HOST-HDR-01 | Reuse compiled CSP hashes and generated _headers, verify limits and route/caching behavior on Workers, including direct and navigation requests, real 404, no exposed control files, no uploads. Do not weaken CSP. |
| F5-HOST-ROLLBACK-01 | First deployment withdrawal and later known-good version rollback; disable public route and previews, stop automated redeploy paths, verify unreachable origin and preserve evidence. Do not delete unrelated resources. |
| F5-TRUST-FINAL | Final nine-tool scope, notices, India legal/CERT-In applicability and response process, Cloudflare metadata, Gmail retention, PDF font-metric rights, billing/account evidence, real device/print/assistive technology acceptance. |
| F5-RC-01 | Freeze clean exact source after notice/scope decisions, reproduce independent builds, verify archive/tree hashes, SBOM, licenses, strict dependency audit, all applicable CI and browser matrix; retain exact artifact and detached evidence. |
| F5-PUBLISH-01 | Separate owner authorization for actual artifact and destination; deploy only that artifact, verify live host, record version/deployment ID, UTC and hashes; separately authorize immutable free-v1.0.0 tag and release after hosted acceptance. |

Proposed repository-root Wrangler configuration (review example only; no file installed by this PR):

```json
{
  "name": "imgengine",
  "compatibility_date": "2026-12-06",
  "workers_dev": true,
  "preview_urls": false,
  "assets": {
    "directory": "./imgengine-saas/frontend/.output/public",
    "not_found_handling": "404-page",
    "html_handling": "auto-trailing-slash"
  }
}
```

Check actual pinned Wrangler schema and Nuxt route outputs before adopting the sample. During tests use no public deployment; production upload path must use verified extracted bytes only, not a mutable workspace directory. Explicitly prohibit new Worker Previews and Version URLs; preview_urls alone must not be assumed to disable every preview creation mechanism. Verify actual host behavior, no SPA fallback, canonical URL handling, correct MIME, HTTPS, CSP, cache, true 404, no script execution or bindings.

Use existing Ubuntu 24.04 Docker, pinned Node and pnpm 10.34.9; from imgengine-saas/frontend run documented frozen install, typecheck, tests, build:free-static, verify:free-static, browser local-tool and static matrix (IMGENGINE_STATIC_E2E=1), dependency and publication checks. Do not use npm ci or invent npm run generate. Preserve existing archive generator, independent Poppler fixture, browser SBOM, license checks and signed evidence. Exact new head verification is mandatory.

## 4. Security, credentials, recovery and legal

Account-scoped Workers Scripts Edit and only necessary read permission are the proposed token scope; confirm actual pinned Wrangler requirements. Account-level write permission can affect other Workers in that account, not just imgengine. Enforce exact target and protected workflow, short-lived/revocable credential where supported, no broad Global API Key or zone/billing/storage permission. Owner creates credential only after reviewed workflow, never sends value in chat or Git. Verify GitHub environment approval availability and use existing independent signature regardless.

Retain generated CSP script hashes, worker-src, frame restrictions, permissions/referrer/nosniff policies. Real browser and host tests must confirm no user image/PDF bytes leave the device; network metadata still exists. Keep legal notice drafts, font-data license disposition and Gmail Case G evidence separate; reminder/Trash observation does not prove timely review or permanent deletion. Verify applicable privacy and CERT-In obligations with appropriate review, no blanket compliance claim.

For first release there is no prior version to roll back to. Disable workers.dev and any other public route/preview for imgengine; ensure deployment configuration cannot re-enable it on a later run; verify external withdrawal, record evidence. Never delete white-tooth-f003. For later authorized rollback verify known-good version and exact recorded artifact, recheck live controls. No public rehearsal or deletion authorized by this document.

## 5. Baseline and gate state

Main `732793af704751fb8655f988846480911ea13e6f`: [integration 47516362807](https://github.com/Rofikali/imgengine/actions/runs/47516362807) 12/12 and [manual preflight 47517038144](https://github.com/Rofikali/imgengine/actions/runs/47517038144) 3/3 passed on 5 December. Security audit reported 0 critical/high/moderate/low; four browser profiles passed. Review candidate: 80 files, 1,051,311 bytes; tree SHA-256 `b2f5f6fb04adb8f6e528af8755ae657142276035a903d21108e8eada5699f042`; archive SHA-256 `3c34ce2967d1a439b26ee89ff8d145cf28060146f578d375a222717b694e9184`; status CANDIDATE_NOT_APPROVED. These are historical baseline results, not evidence for the new docs head or Workers deployment. Reproduce independently at final freeze. No actual production artifact approval, manual real-device/printing/AT, final legal/font rights or actual hosting smoke evidence supplied.

This work changes documentation only. Existing runtime, workflow, manifest/schema, native ABI/API and dependencies reviewed for scope — no executable contract change. New-head CI and runtime NOT RUN at preparation; require normal trusted selection, policy and aggregate checks. Do not narrow CI, skip checks, force-push main, merge prematurely or create a release. Revert this documentation batch if direction is rejected. NEXT: implement the Workers migration atomically after this PR is reviewed; owner account actions may proceed independently. No autopilot, spend, tag, token, deployment or provider settings change authorized.

## 6. Post-launch business sequence

Phase 4 SEO and useful content/customer feedback after authorized release. Phase 5 custom domain (separate budget, trademark/availability/renewal review, TLS/canonical/redirect migration). Phase 6 Google AdSense (separate authorization, eligibility and policy review, privacy/consent and CSP review; isolate third-party ads from sensitive processing workspaces, preferably separate origin/document boundary). No analytics or ads at first launch. No revenue or approval guarantee.

## 7. Review references

- [Cloudflare Static Assets](https://developers.cloudflare.com/workers/static-assets/)
- [Billing and limitations](https://developers.cloudflare.com/workers/static-assets/billing-and-limitations/)
- [Static headers](https://developers.cloudflare.com/workers/static-assets/headers/)
- [SSG and custom 404](https://developers.cloudflare.com/workers/static-assets/routing/static-site-generation/)
- [HTML handling](https://developers.cloudflare.com/workers/static-assets/routing/advanced/html-handling/)
- [Wrangler configuration](https://developers.cloudflare.com/workers/wrangler/configuration/)
- [workers.dev routing and withdrawal](https://developers.cloudflare.com/workers/configuration/routing/workers-dev/)
- [Version URLs](https://developers.cloudflare.com/workers/versions-and-deployments/version-urls/)
- [Worker Previews](https://developers.cloudflare.com/workers/previews/)
- [Existing publication handoff](CODEX_PUBLICATION_HANDOFF.md)

Review lenses: L1–L2 bounded changes and tests, L3–L4 hosting contract and rollback, L5–L7 architecture and sequencing, security/CISSP secrets and privacy, CCIE routing/TLS, Linux/SRE reproducibility, CA/MBA and management zero-spend policy and commercial sequence. These are review lenses, not certifications or independent signoff.
