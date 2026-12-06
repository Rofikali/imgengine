# IMGENGINE Free v1.0.0 — Workers deployment and rollback runbook

**Status: PREPARATION ONLY / NO-GO.** This replaces prior Pages-specific execution steps. No account action, deployment, credential creation, tag or rollback has occurred. The exact-artifact owner approval remains a separate prerequisite. See [A-to-Z](HOST_ON_CLOUDFLARE_A_TO_Z.md), [Workers plan](WORKERS_STATIC_PUBLICATION_PLAN.md) and [evidence matrix](evidence-matrix.md).

## Architecture and invariants

- Host the nine-tool browser-local Free site as Workers Static Assets in a dedicated Worker named `imgengine`.
- Use only `https://imgengine.alirofikr.workers.dev` for production. `workers_dev=true`; preview URLs disabled. Do not configure custom domains or routes.
- Preserve the current `white-tooth-f003` Worker. Before any future deployment, a read-only script inventory must confirm `imgengine` is absent; incomplete/forbidden inventory is a hard stop.
- Deploy only the already verified static archive with pinned Wrangler. No `main`, Worker code, bindings, secrets, service APIs, automatic Workers Builds, PR deployments or rebuild after approval.
- Maintain the zero-expenditure target. Current owner account screenshots are evidence of Free/no invoice/no payment method shown, not proof of a numeric zero balance or absence of unreadable resources.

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
