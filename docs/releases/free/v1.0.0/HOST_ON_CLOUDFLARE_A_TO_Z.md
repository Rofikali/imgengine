# IMGENGINE Free v1.0.0 — Cloudflare Workers Static Assets A-to-Z

**8 December 2026 — preparation only; NO-GO.** Current direction is a dedicated assets-only Worker imgengine, only https://imgengine.alirofikr.workers.dev exposed and preview URLs disabled. Preserve white-tooth-f003. Local source $sha has passed Docker typecheck, 173 unit tests, static audit/guard, zero-finding dependency audit and all four browser profiles (89 tests each). The detached review archive $tar and tree $tree are not a trusted preflight artifact. Exact-head GitHub CI/preflight, legal/license, signed evidence, account/billing reconciliation, manual acceptance and separate exact-artifact approval remain required. This prep does not authorize a deployment. See [Workers plan](WORKERS_STATIC_PUBLICATION_PLAN.md), [deployment workflow](../../../.github/workflows/free-v1-workers-deploy.yml), and [publication handoff](CODEX_PUBLICATION_HANDOFF.md).

## Release boundaries

- Keep all nine tools browser-local: resize, crop, compress, rotate, convert, photo sheet, signature maker, application photo and image to PDF.
- Cloudflare receives only the reviewed static artifact. Do not enable Worker script code, bindings, Workers Builds, Git auto-deploy, previews, analytics, ads, custom domains or paid products.
- No public release, token creation, Cloudflare deployment, tag or expenditure is authorized by this guide. The workflow is manual and must require a fresh signed exact-artifact approval plus configured protected environment controls.
- Existing Cloudflare report is owner supplied: Free tier/no payment method/invoices displayed, but numeric account balance and some inventories were unavailable. Do not claim account-wide $0 from that evidence.

## A. Final source and candidate

1. Start from the reviewed clean `main` commit and verify branch, full SHA and clean status inside the pinned Ubuntu 24.04 Docker/CI environment. Keep Node/pnpm and Wrangler at their reviewed pins. Do not use Windows Node or a generic Nuxt deployment.
2. Run the full required CI and manual release preflight. The candidate build must include exactly the reviewed contents of `imgengine-saas/frontend/.output/public`, nine tool routes, privacy/terms/support notices, root `_headers`, and a real 404. It must contain no `_worker.js`, `_routes.json`, backend/server output, image uploads or secrets.
3. Retain the candidate archive, per-file checksum list, static-tree digest, SBOM, license inventory, source SHA and `wrangler.free-static.json` digest as one short-retention CI artifact. This is a review candidate, not approval.
4. Independently review legal/privacy/support notices, shipped licenses, security and accessibility/manual acceptance. Physical printing, real-device and assistive-technology results must be recorded as actually performed or NOT RUN. Reconcile Cloudflare billing limitations and the account’s inaccessible inventories.

## B. Exact artifact authorization

1. Freeze the exact source and candidate archive/tree/config digests after every independent review is complete. Do not rebuild after approval.
2. Prepare seven detached evidence files: `provenance`, `sbom`, `licenses`, `legal_privacy`, `security`, `acceptance`, and `hosting_billing_rollback`. The Ed25519 approval must bind these evidence digests, source SHA, archive/tree/config hashes, Cloudflare account ID, Worker name `imgengine`, exact public URL, action and validity period. Keep signer private key and review evidence outside the repository.
3. Only the owner configures exact values in GitHub’s protected `free-production` environment after reviewing the workflow: deployment-enable switch, expected Worker target, account ID, trusted public key, a gzip-compressed tar of the signed approval and seven evidence records (base64 secret limited to 48,000 characters), and an appropriately scoped Cloudflare API token. Never put values in source, PRs or general CI secrets. Creating or changing a credential is a separate owner action; this work has not created one. If the reviewed evidence cannot fit this limit, stop and approve a different private evidence transport before deployment; do not omit evidence or weaken verification.
4. A manual dispatch is not approval. Dispatch only after separate exact-artifact deployment consent. The workflow checks protected main, the exact successful preflight run and artifact, source config, signature/evidence, target absence and Wrangler dry-run before deployment.

## C. Deploy and verify (only after the separate approval)

The workflow deploys the verified archive using the pinned Wrangler config, with no rebuild. `workers_dev=true` enables the selected production hostname, and `preview_urls=false` keeps version previews disabled. No other hostname is configured. The deployment step is an irreversible external publication action and must never be run as part of PR or ordinary CI.

After an authorized deployment, inspect the exact production URL and every route: homepage; resize, crop, compress, rotate, convert, photo sheet, signature maker, application photo, image to PDF; privacy, terms and support. Check CSP and security headers on pages, true 404 responses on unknown/API paths, TLS/redirect behavior, no analytics injection, no server endpoints and no image-data egress. Keep only redacted response evidence. These checks have not yet run against Cloudflare.

## D. Roll back or withdraw

- For an initial release incident, stop future deployment runs, disable the dedicated `imgengine` workers.dev subdomain, then verify the public hostname no longer serves assets. Keep incident evidence and do not touch `white-tooth-f003`.
- For an update, select only a previously verified known-good Worker version/deployment using Cloudflare’s documented rollback mechanism; verify the restored version, archive digest, headers and routes. Do not overwrite tags or assume rollback repairs a privacy/legal defect.
- A public rollback rehearsal or deployment has not occurred. The operator must record who acted, exact version and outcome in the detached hosting/rollback evidence.

## Evidence status and official references

The current `main` baseline is `37161cdbf0c1fa85ad16ce9dda28b6965c4b2d9a`; post-merge run [47820357254](https://github.com/Rofikali/imgengine/actions/runs/47820357254) passed 12/12. The formerly verified artifact `16057387692` is superseded because its privacy notice names Pages. Corrected source `5d591217de74cdd608861311a88634a7deb99335` passed local Docker typecheck, unit, static build/guard, dependency audit and archive checks, but has no remote CI/preflight yet. Do not deploy the old artifact. A fresh trusted CI/preflight, signed exact-artifact approval, protected environment, legal/license and manual acceptance, account evidence, and Cloudflare live smoke remain outstanding.

References: [Workers Static Assets](https://developers.cloudflare.com/workers/static-assets/), [billing and limits](https://developers.cloudflare.com/workers/static-assets/billing-and-limitations/), [static headers](https://developers.cloudflare.com/workers/static-assets/headers/), [workers.dev routing](https://developers.cloudflare.com/workers/configuration/routing/workers-dev/), [version rollback](https://developers.cloudflare.com/workers/versions-and-deployments/rollbacks/).
