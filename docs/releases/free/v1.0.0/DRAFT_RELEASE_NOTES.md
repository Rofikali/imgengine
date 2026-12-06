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
**Frozen source commit:** NOT APPROVED
**Immutable static artifact digest:** NOT RECORDED
**Dependency audit:** Main strict security run 47247308048 passed. Repeat on the frozen revision.
**Public notices and detached publication attestation:** NOT APPROVED
**Provider HTTPS/CSP/privacy/rollback and owner financial/launch checks:** NOT RUN

See the [Cloudflare operator playbook](CLOUDFLARE_PAGES_RELEASE_PLAYBOOK.md) and [release evidence matrix](evidence-matrix.md). Change this file to final release notes **only after** the full release check and an explicit owner go/no-go.
