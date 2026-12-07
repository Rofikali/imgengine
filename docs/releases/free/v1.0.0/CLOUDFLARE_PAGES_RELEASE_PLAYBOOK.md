# IMGENGINE Free v1.0.0 — hosting publication playbook

**Current target:** Cloudflare Workers Static Assets in a dedicated assets-only Worker named `imgengine`. This file keeps its historical filename for existing links. Cloudflare Pages Direct Upload instructions formerly here are superseded and must not be used for this release. The primary operator procedure is [Workers Static Assets A-to-Z](HOST_ON_CLOUDFLARE_A_TO_Z.md); the migration and gate state is [WORKERS_STATIC_PUBLICATION_PLAN.md](WORKERS_STATIC_PUBLICATION_PLAN.md).

## Current release state: NO-GO

The owner selected `https://imgengine.alirofikr.workers.dev` as the only production hostname and preview URLs off. Keep `white-tooth-f003` unchanged. The repository branch adds a manual signed-artifact workflow, but PR CI/review, exact source/artifact approval, legal/privacy/security/acceptance evidence and GitHub environment configuration remain outstanding. No deployment or tag is authorized.

The release retains nine browser-local tools and deploys only reviewed static assets. No Worker script, bindings, Workers Builds, automatic deployment, image API, paid product, analytics, advertising or purchased domain. Owner-reported Cloudflare Free status and lack of invoices/payment method do not establish a numeric zero account balance.

## Required publication sequence

1. Merge only after exact PR checks and security review pass; then verify post-merge main.
2. Run the protected manual release preflight on the exact clean source. Review its short-retention archive, per-file hashes, tree digest, SBOM, third-party license inventory and Wrangler config digest.
3. Finish independent legal/privacy/support, security, license, accessibility, real-device, assistive-technology, physical-print and account/billing review. Mark anything not performed as NOT RUN.
4. Freeze the exact artifact and obtain the external Ed25519 approval binding its source/archive/tree/config hashes, account, `imgengine` target, production URL, expiry and seven detached evidence files.
5. Only after separate owner deployment consent may the protected manual deployment workflow be configured/dispatched. The workflow verifies artifact identity and target absence before deploying with pinned Wrangler; it does not rebuild.
6. Run the complete live host smoke and rollback/withdrawal checks; retain redacted evidence. Create the canonical `free-v1.0.0` release tag only under its separately authorized exact-source procedure.

Cloudflare’s current references: [static asset hosting](https://developers.cloudflare.com/workers/static-assets/), [pricing and limits](https://developers.cloudflare.com/workers/static-assets/billing-and-limitations/), [headers](https://developers.cloudflare.com/workers/static-assets/headers/), [version rollback](https://developers.cloudflare.com/workers/versions-and-deployments/rollbacks/). Recheck the provider terms at final approval.
