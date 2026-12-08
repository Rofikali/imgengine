# F5-LIVE-RECON-01 — owner-reported Workers deployment

**Historical 4 December 2026 — read-only recheck; destination superseded.** The reported Workers URL returned HTTP 200 for / and HTTP 404 for /image-to-pdf/. It cannot supply acceptance evidence for the nine-tool candidate. Pages Direct Upload was the plan at that time; Workers Static Assets is the current target. Record actual project type, deployment identifier, billing period/amounts and logging/analytics configuration privately.

**Status: PARTIAL / no release-certification claim.** On 28 November 2026 the owner identified `https://white-tooth-f003.alirofikr.workers.dev/` as the first online Free release. This read-only reconciliation used the approved Ubuntu 24.04 Free frontend container with no service dependencies. It did not deploy, mutate Cloudflare settings, spend money, upload images or submit a form.

## Observed public delivery evidence

| Check | Observation |
| --- | --- |
| Endpoint | `GET /` returned `200`, `server: cloudflare`, `cf-cache-status: HIT`, title `Private image tools — IMGENGINE Free` |
| Five tools and three notices | Each clean route returned one `307` to its trailing-slash form and then `200` with the expected page title |
| Missing route | `/not-a-real-route` returned `404`; it did not fall back to the homepage |
| Security headers | All observed responses included CSP, `X-Content-Type-Options: nosniff`, `X-Frame-Options: DENY`, `Cross-Origin-Opener-Policy: same-origin`, `Cross-Origin-Resource-Policy: same-origin` and restrictive Permissions Policy |
| Search posture | `X-Robots-Tag: noindex, nofollow` was present, so the endpoint is intentionally non-indexable at this observation |
| Static contract | Observed CSP allows same-origin scripts and `blob:` image/worker operations and blocks framing/forms/objects; this is compatible with the Free static contract but does not prove the deployed source/artifact |

## Boundaries and remaining evidence

- The `workers.dev` hostname establishes reachability but does **not** establish whether the owner used Pages, Workers or another Cloudflare delivery configuration, nor which Git source/artifact SHA is deployed.
- Browser edit/export, no-upload/storage assertions, mobile/keyboard/a11y evidence and live asset-origin inventory are **NOT RUN**. The local serial Chromium matrix still has an order-sensitive Docker Desktop timeout and must be resolved before it can be credited.
- Cloudflare account ownership, analytics/logging, billing/charges, rollback procedure, notice/legal approval, mailbox rehearsal, artifact archive/hash and separate release approval are **NOT VERIFIED**.

## Decision

Treat the endpoint as a reachable owner-reported online deployment with useful static-response evidence. Do not change the release manifest to `released`, remove `noindex`, announce, tag, make account changes or treat this document as deployment approval. The first eligible follow-on is repair of the local serial browser environment diagnosis, then the documented F6 shared-UI sequence.
