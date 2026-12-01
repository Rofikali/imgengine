# FREE-SHEET-01 — Physical print and resource acceptance

Status: automated print-density implementation verified at #160, main `2236f699e2ddf61c15e85c3b605c9f0e314f1eb3`; [PR CI](https://github.com/Rofikali/imgengine/actions/runs/46637906255) and [main CI](https://github.com/Rofikali/imgengine/actions/runs/46640782262) passed. Physical print, representative device memory and manual OS/AT evidence remain NOT RUN. FREE-SHEET-01 stays PARTIAL; independently scoped target-KB development may proceed without waiving these gates. No release or physical-print guarantee.

## Hypothesis and contract

150/300 DPI geometry rounds physical millimetres to integer pixels; PNG pHYs metadata records 5906/11811 pixels per metre respectively. The browser encoder output is structurally scanned with bounded header reads; only pHYs is inserted/replaced, not compressed pixels. This is not a general PNG parser or full CRC validation. A printer or viewer can override density, crop margins, scale, or introduce mechanical error. Do not label as passport compliant.

## Synthetic browser evidence

Run frozen pnpm install, pnpm test, pnpm run typecheck, pnpm run build:free-static, pnpm run verify:free-static, pnpm run test:browser:free-static in the pinned Ubuntu/Playwright environment. Check exact PR and main CI, all four profiles. Record SHA, browser versions, input fixture, dimensions, bytes and elapsed wall time for A4 300 DPI; do not present synthetic timing as production SLO. Check 150 DPI pHYs, 300 DPI pHYs, exact raster placements, opaque white paper and output readback. No personal files in fixtures or logs.

## Physical print manual protocol

1. Generate a synthetic plain-color photo sheet using A4, 35 × 45 mm, 12 copies, 5 mm margin and 2 mm gap at 300 DPI. Expected raster 2480 × 3508; each photo 413 × 531 pixels. Also test a small 150 DPI custom sheet.
2. Save PNG; record exact candidate SHA, browser/OS, printer and driver, print application and paper. Use matching paper, 100% actual size, disable fit-to-page or automatic crop, observe nonprintable margins. Do not silently compensate for a driver that ignores density.
3. Measure three representative printed photo widths/heights with a ruler; record raw mm, ruler precision, observed clipping, orientation and any scaling. Proposed initial engineering criterion: each dimension within ±0.5 mm of target (not regulatory tolerance; owner review required). If outside, mark failed and identify driver/viewer versus raster cause. Record screenshots only of synthetic output, no personal document.
4. Repeat on supported environments/printers that are actually available. Unavailable hardware or unexecuted tests remain NOT RUN, never inferred PASS.

## Resource acceptance

Repeat select/render/remove and cancel/replace on representative desktop and mobile profiles using synthetic valid and near-limit fixtures. Record output bytes, wall time, observed JS heap when supported, browser process memory proxy and limitations; resource counters for URL/Worker disposal are not proof of memory reclamation. Establish measured baselines before claiming budgets as heap ceilings. Note 10 MP RGBA alone is 40,000,000 bytes, excluding decoder, encoder, Blob, browser overhead. Fail closed for unsupported capability or invalid input. No new telemetry collection.

## Gate and handoff

Physical print, manual real OS/AT and device memory evidence remain open. F5 legal/privacy/hosting/owner approval and exact-source candidate freeze remain separate. No release, deployment, paid service or official passport compliance claim. See [acceptance matrix](../IMGENGINE_FRONTEND_EXCELLENCE_F6_ACCEPTANCE_MATRIX.md), [live status](live-status.md), and [documentation protocol](DOCUMENTATION_SYNC_CONTRACT.md).
