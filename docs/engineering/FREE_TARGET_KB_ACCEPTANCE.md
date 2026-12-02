# FREE-TARGET-KB-01 — Target JPEG file size

Status: automated verification passed at #161, main `e14ebda5760e2daa3142e530b8972d606e8d9646`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46644173451) and [main retry attempt 2](https://github.com/Rofikali/imgengine/actions/runs/46651854209/attempts/2) passed all 12 jobs. Attempt 1 failed Ubuntu archive connectivity, not an identified frontend defect. Manual near-limit device acceptance remains open. No release authorization.

## User contract

Use the existing Compress page. Manual quality mode remains the default; target mode accepts whole decimal KB, 1–4096 (1 KB = 1000 bytes). Presets: 20, 50, 100, 200 KB. Output JPEG preserves source dimensions, stored raster orientation and white compositing of transparency. The user receives a valid encoder-produced candidate no larger than the target, or an explicit failure and guidance to resize or increase the target. No promises of exact bytes, globally maximal quality, guaranteed savings over the source, or application/regulatory compliance.

## Algorithm and ownership

Reuse local preview validation and the existing local bitmap worker / Canvas encoding flow. Try qualities 95, 90, ... 40, sequentially, accepting the first candidate that fits. This is a deterministic request order, not a monotonic encoder-size hypothesis or quality optimum. One Canvas and one encode in flight; the bitmap worker is terminated before the target encode phase and no second ladder is permitted; rejected candidates are not retained. The provisional target phase timer is 20 seconds; existing worker/fallback startup budgets remain separate. Do not resize silently or reduce quality below 40. Reject invalid output and refuse over-target publication. Guard callbacks and publication against cancellation, timeout, replacement and settings changes. Browser scheduling and encoder allocations are not strict real-time/heap guarantees.

## Acceptance and rollback

- Unit: decimal conversion, bounds, exact fit, nonmonotone candidate sizes, finite attempt count, invalid format, errors and pre/post encode cancellation.
- Browser: real 20 KB target, exact size and dimensions, actual byte message, preset/settings invalidation, accessibility, manual mode preservation; synthetic unreachable 1 KB target refuses output after 12 encodes; cancelled encode cannot publish a late result.
- Run existing frozen dependency checks, pnpm test, typecheck, normal and static builds, static artifact checks and all four browser profiles; expected isolated shard count 71. Verify discovery; correct actual count without skipping checks. Record actual results against immutable head and main. NOT RUN at candidate creation.
- Manual: real application requirements independently verified before adding named presets; desktop/mobile near-limit timing and memory measured separately. No personal files or telemetry.
- Privacy/CISSP: local data only, no persistence or HTTP upload. CCIE: no new network contract. SRE: finite attempts, timer and cleanup; no new service. CA/MBA: no new paid infrastructure or dependency, value hypothesis is less repetitive trial-and-error for users, not a revenue claim. Revert entire candidate if regressions.
- No change to release freeze, F5 legal/hosting/owner gates, or physical print acceptance.
