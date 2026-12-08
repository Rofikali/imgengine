# IMGENGINE Free v1.0.0 — draft release notes

**DRAFT / NOT PUBLISHED / NOT APPROVED.** These notes describe implemented features, not an available public download, tagged release or hosted service.

## What the Free version includes

- **Resize:** change dimensions of supported images locally in your browser.
- **Crop:** choose image regions without sending source image data to an IMGENGINE application server.
- **Rotate:** apply supported orientation changes in the browser.
- **Compress:** adjust supported output compression for local image processing.
- **Convert:** perform supported JPEG/PNG image conversions in the browser.

- **Photo Sheet** arranges copies of a photo on a printable sheet.
- **Signature Maker** draws or cleans a signature image.
- **Application Photo** crops and sizes a photo for an application. Check the receiving authority's requirements before submission.
- **Image to PDF** places up to eight JPEG or PNG images in a chosen order on A4 or Letter pages. Transparent pixels become white. The output contains images without searchable text.

Physical print scale, real-device performance and assistive-technology acceptance remain open. Additional tools that read arbitrary PDF inputs require separate security and dependency review.

## Hosting and privacy promise (subject to verification)

The intended Free distribution is a static, browser-local Nuxt build on Cloudflare Workers Static Assets, in a dedicated assets-only Worker named `imgengine`, with **no IMGENGINE server-side image processing**, account, telemetry of image bytes, Rust/C service or paid entitlement. The owner selected only `https://imgengine.alirofikr.workers.dev` for production and version previews off. Asset delivery and hosting request metadata are separate from IMGENGINE image processing and must be addressed accurately in the approved privacy notice. This remains a draft target, not a live service.

## Verification and release evidence — not complete

**Release tag:** `free-v1.0.0` — NOT CREATED
**GitHub Release:** NOT PUBLISHED
**Workers Static Assets public URL:** `https://imgengine.alirofikr.workers.dev` selected as target; NOT DEPLOYED / NOT VERIFIED
**Corrected local review source (not frozen):** `5d591217de74cdd608861311a88634a7deb99335`; local Docker typecheck, 26 unit files / 173 unit tests, static build/audit/guard and strict dependency audit passed. The four-profile static browser matrix passed 89/89 each. Exact-head GitHub CI and preflight are pending because the branch is unpushed.
**Local review archive:** SHA-256 `e0aaf07b3b98cf2fea047b9617476a45c53d7fa0a3fd0e3cecff1490cae9c76e`; static-tree SHA-256 `9d11364eeea9f8ab370462bc9a511391482a4429207cf5727d3d1a9ac5c0995e`; 80 files / 1,051,343 bytes. All 80 per-file archive checksums and candidate metadata/config verification passed inside Ubuntu 24.04 Docker. This is not a trusted remote preflight artifact.
**Superseded artifact:** `16057387692` from source `262ff02d5faad2f1b5ad48304776206279d50b86` is not deployable because its privacy notice names Cloudflare Pages. Do not dispatch it.
**Dependency audit:** Corrected local source audit passed with critical=0, high=0, moderate=0, low=0. Candidate is still not approved or frozen.
**Public notices and detached publication attestation:** NOT APPROVED
**Provider HTTPS/CSP/privacy/rollback and owner financial/launch checks:** NOT RUN

See the [Workers publication plan](WORKERS_STATIC_PUBLICATION_PLAN.md), [deployment runbook](deployment-runbook.md) and [release evidence matrix](evidence-matrix.md). Change this file to final release notes **only after** all release checks, authorized hosting acceptance and explicit owner go/no-go.
