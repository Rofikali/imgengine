# FREE-SIGNATURE-01 — Visual Signature Maker

Status: IMPLEMENTED candidate, verification pending. No production release or legal signature certification.

## Scope and architecture

An authorized user draws their own signature using a pointer or imports a still JPEG/PNG through the existing checked preview path. Drawing pad is 800 × 300, up to 128 strokes and 8192 points. Import cap: 4 MiB, 4 MP, 8192 edge. Undo and clear invalidate any prior output. No stroke persistence or network.

Black ink extraction composites source alpha against white mathematically, uses integer-weighted luminance, removes pixels at or above a user-selectable near-white cutoff (128–255, default 240), and computes the ink bounds in a single scan. Reject blank or invalid input. Fit without stretching into user-defined dimensions (2048 edge, 1 MP), with nominal five percent short-edge padding. This heuristic is appropriate for dark ink on light/transparent backgrounds, not arbitrary photo segmentation, OCR, identity verification or official document compliance. Inspect result visually.

Output transparent or white PNG; white JPEG with quality 85 or optional bounded 1–4096 decimal KB target using existing 12-attempt quality ladder. No automatic dimensions reduction. Retain one output URL, revoke on invalidation, clear or unmount. Cancel suppresses publication; a native Canvas callback cannot necessarily be interrupted. Provisional 20-second encoder timeout stops publication but retains the single-operation slot until native settlement; a hung browser may require reload. No strict heap or timing claim. Main-thread processing is pixel bounded; measure before proposing worker migration or additional limits.

## Acceptance

- Unit tests: dimensions, blank and invalid rasters, alpha/luminance threshold, bounding box, aspect-preserving fit and edge cases.
- Browser tests: pointer draw, undo, PNG download, synthetic import, alpha readback, target JPEG limit, settings invalidation, clear, local request privacy and automated axe; all four existing browser profiles, static inventory and CSP/route checks.
- Expected isolated static shard count: 77, pending real discovery. Run frozen install, pnpm test, typecheck, normal/static build and verification, all selected browser profiles and full main gate. NOT RUN at candidate creation.
- Manual: actual touchscreen/stylus, keyboard-only import and real AT, near-limit device latency/memory, light/faint ink, blank import, cancellation/replacement and privacy. Record exact environment and SHA. Do not use personal signatures in tests or logs.
- Review: security local data only; network contract unchanged; SRE finite resources/cancellation; product value hypothesis faster application preparation without new infrastructure. No dependency or paid service; no revenue or legal validity guarantee. Revert related changes as a unit if regressions.

Separate F5 legal/hosting/owner/exact-source freeze, physical print and device acceptance remain open. No Pro, backend/native API, paid services or release authorization.
