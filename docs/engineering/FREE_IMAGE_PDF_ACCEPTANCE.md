# FREE-IMAGE-PDF-01 — Image to PDF

Status: implemented candidate; full runtime and independent viewer acceptance pending. No production release authorization.

## Dependency admission

Candidate pdf-lib 1.17.1 (MIT), upstream https://github.com/Hopding/pdf-lib and https://pdf-lib.js.org/docs/api/classes/pdfdocument. Version pinned, maintenance cadence is a concern. Upstream issue https://github.com/Hopding/pdf-lib/issues/1773 reports parseDate ReDoS; do not treat lack of a registry advisory as proof of safety. Avoid arbitrary PDF parsing in production. PDF.js, PDFKit, forks, native PDF parser and further PDF editing are not admitted by this decision.

Probe 46889330463 passed frozen installation without lifecycle scripts and all-zero production audit, then failed manifest lookup for tslib due to package exports. Corrected probe 46889525810 passed all steps, including synthetic 812-byte single A4 page creation and re-read. Actual runner lock hash a14bf118c1eeaf9ff13d529a0c616d40d742222e283d304a17f4da255f1884e4 matched reconstructed bytes. No temporary workflow in integration tree.

| Package | Version | Declared license |
|---|---|---|
| pdf-lib | 1.17.1 | MIT |
| @pdf-lib/standard-fonts | 1.0.0 | MIT |
| @pdf-lib/upng | 1.0.1 | MIT |
| pako | 1.0.11 | MIT AND Zlib |
| tslib | 1.14.1 | 0BSD |

Installed package license files observed; static prepare checks the exact inventory and includes actual license/notice text in third-party-licenses.txt. Review generated distribution notices, including font data notices and obligations, before release; no final legal signoff claimed. Audit every exact source; review upstream maintenance and advisories on change, fail closed on any required gate failure.

## User and processing contract

1–8 still JPEG/PNG, each <=4 MiB/4MP/8192 edge, total <=16 MiB and <=16MP. Selection order may be moved/removed, filenames visible locally only. No input PDF, no external fetch. All headers validated before decode; strip EXIF orientation from temporary input, preserve stored raster. Decode sequentially and re-encode JPEG quality 85 over white, so transparency and some detail are lost. Embed only fresh JPEG, not input metadata or attachments. A4 595.28×841.89 pt or Letter 612×792 pt, portrait or landscape, margin 0–72 pt; fit centered without stretch, one image per page. No image preview viewer embedded: download and inspect in user's viewer. No OCR, selectable text, PDF/A, tagged-PDF, accessibility of generated document, digital signature, official submission or exact printer guarantee.

One worker per operation, 60s provisional timeout, terminate on all outcomes, retain bitmap until encoding, sequential canvas cleanup. Aggregate JPEG cap 20 MiB, output PDF 24 MiB; not a strict peak-heap bound. Validate generated header, page count, MIME and byte cap; no full PDF integrity proof in worker. Parent validates result shape, generation and URL ownership. No persisted files or upload. No main-thread fallback.

## Acceptance

- Unit: page dimensions and fit, invalid specs, count and byte ceilings, result shape, cancellation/stale messages.
- Browser: actual two-image generation and download, page order (JPEG XObject widths), Letter landscape page size, no filename bytes, invalid margin, local network contract and axe, mocked cancellation, clear/focus and over-count rejection. Test-only parsing of generated fixture, not arbitrary user PDF.
- Exact-head full CI, security audit, static artifact/headers/route inventory, license report and 89 expected static tests per profile; full main verification. Candidate local runtime/typecheck/docs checker/discovery NOT RUN in connector session.
- Independent renderer check (Poppler or PDFium), inspect margins, orientation, transparency and page order with synthetic files, actual desktop/mobile device performance and cancellation, AT and manual download/print acceptance. Record SHA, browser/device, actual time and bytes; do not log personal images.
- PDF-to-image, merge/split/rotate and other arbitrary PDF operations require a new threat model covering malformed objects, decompression bombs, active content, encryption, page/pixel/time budgets, parsing and worker isolation, dependencies/licenses and separate tests. Worker is not a security boundary against all browser vulnerabilities.

CA/MBA: one new direct open-source dependency, no new service or incurred expenditure; value hypothesis fewer manual image-to-PDF steps, no revenue guarantee. SRE/CCIE: existing static origin and no API; maintain per-file/static budgets and full CI. CISSP: input validation, no original metadata, dependency monitoring, no active document input. Roll back candidate as a unit including lockfile and route/notice contracts; never weaken existing security policy. F5 legal/account/owner/freeze, prior physical printing and manual acceptance remain separate. No Pro/native/API work, spend or deployment.
