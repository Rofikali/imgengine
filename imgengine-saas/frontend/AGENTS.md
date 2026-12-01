# AGENTS.md — IMGENGINE SaaS Frontend Engineering Constitution

**1 December 2026 — FREE-SHEET-01 interactive editor component candidate:** #157 merged at `05cd12ede1f092f904367b9c2624526e69698668`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46609495258) and [main full CI](https://github.com/Rofikali/imgengine/actions/runs/46612693563) passed. Editor controller accepted in tested scope. Candidate `components/free/FreePhotoSheetEditor.vue` reuses existing local picker, feedback, workspace CSS and controller: A4/A5/A6/4x6/custom paper, physical photo dimensions, margin/gap, 150/300 DPI, exact copy count, schematic SVG geometry, source and generated PNG preview, cancel/remove/download bindings, synchronous settings invalidation. New `utils/local-sheet-settings.ts` and colocated tests parse exact decimal mm to integer micrometres, reject invalid text/DPI/count/geometry and expose immutable paper presets. No actual route or registry change; component not reachable from current public build, and no claim of real browser execution or screenshot. Existing five routes, fail-closed static route allowlist, CSP, release gates and CI policy remain unchanged. No new dependencies/network/backend/native/Pro/paid services. Local runtime/typecheck/docs checker NOT RUN; exact-head and main required. Next route integration must audit all static manifests, prerender inventory, SEO/navigation, browser matrix, worker bundle and release evidence before exposing the sixth tool. Actual browser tests, PNG density/physical print, F5/manual OS/AT remain open. Rollback as a unit; no release/deploy/spend.

**NOW:** verify candidate and main; then integrate Photo Sheet route/registry and scoped static/browser tests without bypassing allowlists. Free only, no numerical PR quota; older NOW statements historical.

**1 December 2026 — FREE-SHEET-01 editor orchestration candidate:** #156 merged at `7aef12cda3658e661013d36702c4083fe62733b2`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46602139765) and [main full CI](https://github.com/Rofikali/imgengine/actions/runs/46607184273) passed. Worker owner accepted within tested scope. Candidate `composables/useLocalSheet.ts` and colocated tests connect verified source and worker owners with read-only reactive state, retain one original selected File for local worker processing (no fetch), own one output object URL, invalidate/cancel on settings change, reset on unmount, keep noninterruptible selection slot until settlement and guard source/render publication via separate generation counters. Caller must call invalidate on every settings change; no component/route yet. Mock tests exercise selection, render, invalid geometry, URL cleanup, stale success/rejection, cancellation and recovery. Runtime/typecheck/docs checker NOT RUN in connector session; require exact-head and main CI. Browser worker bundle/pixel/memory, print density, physical print and F5/manual OS/AT evidence remain open. No new dependency, network, persistence, backend, native/API, Pro or cost contract change. Rollback as a unit. No release/deploy/spend. Future proposed Free expansion remains sequenced after the current sheet milestone: target-KB compression, signature/application tools, core PDF, image/document enhancements, advanced local OCR/QR and multilingual/offline; library/security/license/cost decisions separately gated, no parallel implementation or paid plan.

**NOW:** verify candidate head and main; continue FREE-SHEET-01 with interactive editor and explicit invalidation bindings, then real browser coverage. No numerical PR quota; older NOW statements historical.

**1 December 2026 — FREE-SHEET-01 single-flight worker candidate:** #155 merged at `bb919ad3782e441b709c4d3ff5812f3a2035da3d`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46596670613) and [main full CI](https://github.com/Rofikali/imgengine/actions/runs/46599812681) passed. PNG pipeline accepted within its tested scope. Candidate `workers/local-sheet.ts`, `utils/local-sheet-worker.ts` and colocated tests: dedicated one-request worker delegates to existing PNG pipeline; owner rejects concurrent operations, checks input size and geometry before construction, validates returned Blob MIME/size and matching dimensions, detaches handlers and terminates on success/error/cancel/timeout, ignores late callbacks, releases active slot. Provisional 30-second caller timer (browser scheduling may delay it); no main-thread fallback, no UI or route, no network, storage, dependencies, native/API, Pro or paid infrastructure changes. Termination requests cancellation, not proof of immediate browser heap release; final editor must also guard publication after await and cancel on unmount or source/settings changes. Mock tests cover single flight, stale callbacks, timeout, errors, invalid input/result and start failures. Runtime/typecheck/docs checker NOT RUN in connector session; exact-head normal/static frontend CI and main verification required. New paths may select full main CI under trusted policy; no weakening. Real worker bundle/browser/pixel/memory tests still required once integrated. Rollback as a unit. F5/manual OS/AT, PNG density and print evidence remain open; no release/deploy/spend.

**NOW:** verify candidate head and main; continue FREE-SHEET-01 with bounded editor orchestration and output URL ownership. Free-only development; no numerical PR quota. Older NOW statements historical.

**1 December 2026 — FREE-SHEET-01 bounded PNG pipeline candidate:** #154 merged at `d1a1b72a939cacb582b52b40163d3fa2f0d51bdf`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46591504870) passed five jobs/seven unrelated skipped; [main full CI](https://github.com/Rofikali/imgengine/actions/runs/46594491265) passed. Raster utility accepted at that scope. Free-only owner direction remains binding. Candidate `utils/local-sheet-png.ts` and colocated tests: snapshot geometry before await, reject invalid geometry and 4 MiB/4MP input before decode using existing header guard, strip EXIF in ephemeral Blob, check decoded stored dimensions, reuse bounded raster engine, close bitmap before encoding, validate PNG MIME/33-byte header and exact output dimensions, provisional independent 48 MiB encoded-output admission ceiling for 10MP sheets (40MB raw RGBA plus headroom; not encoder allocation guarantee). Cooperative cancellation checks at phase boundaries; cleanup on failure, no stale result returned after cancellation. Caller must enforce single flight and future worker timeout/termination; cannot interrupt native decode/encode or synchronous draw through AbortSignal alone. No actual worker adapter, route/UI, download, pHYs/DPI metadata, full PNG CRC validation, real browser pixel/memory or physical print evidence yet. Mock tests cover successful path, invalid inputs/outputs, cleanup, cancellation and immutable request snapshot. Local runtime/typecheck/docs checker NOT RUN. New utility paths select applicable frontend PR checks and may select full main CI; no policy relaxation. No dependencies, native/ABI/FFI, backend, network, Pro or cost contract change. Rollback as a unit. F5/manual OS/AT gates remain open; no release/deploy/spend.

**NOW:** verify exact candidate head and main; then implement single-flight worker adapter with bounded timeout, termination and stale-result protection before UI integration. Older NOW statements historical; no numerical PR quota.

**1 December 2026 — FREE-SHEET-01 bounded raster candidate:** #153 merged at `99117dd22df6045395ae13347fc85125f5a86fc8`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46586775973) passed five jobs/seven unrelated skipped; [main full CI](https://github.com/Rofikali/imgengine/actions/runs/46588653303) passed all twelve jobs. Source ownership accepted at that scope. Free-only owner direction remains binding; no Pro, new paid infrastructure or dependencies. Candidate `utils/local-sheet-render.ts` and colocated tests borrow an already decoded stored-pixel ImageBitmap, validate dimensions against existing 4MP/8192-edge input limits, regenerate immutable geometry (10MP/4096 output, max 64 copies), allocate one OffscreenCanvas, fill white opaque paper, center-cover crop each placement without stretching, release canvas on failure or explicit idempotent disposal. Caller retains bitmap ownership and must dispose returned canvas. Synchronous draw only: no cancellation during draw, decode, encode, UI, route, network, PNG density metadata or print guarantee; future worker ownership and actual browser pixel/memory evidence required. Mock unit tests cover allocation refusal, exact draw arguments/count, portrait/square crop, background and cleanup; local runtime/typecheck/docs checker NOT RUN. New paths may require full main CI; preserve trusted policy. No ABI/FFI, backend, network or cost contract change. Rollback as a unit. F5/manual OS/AT gates remain open. No release/deploy/spend.

**NOW:** verify exact candidate head and main; continue FREE-SHEET-01 with bounded decode-to-render/encode lifecycle after acceptance. Older NOW statements historical; no numerical PR quota.

**1 December 2026 — FREE-SHEET-01 source ownership / Free-only owner direction:** #151 merged at `75df02bf40f1a35165fc47443e50aa5cd85e2d34`; exact-head full CI 46583276093 and security audit 46583276147 passed; [main full CI](https://github.com/Rofikali/imgengine/actions/runs/46584664548) and [main security audit](https://github.com/Rofikali/imgengine/actions/runs/46584664568) passed. #152 diagnostic closed unmerged. Security remediation verified. Active development strictly Free/browser-local; defer all Pro work and paid infrastructure without deleting existing native/API code. Existing five routes unchanged. Candidate `utils/local-sheet-source.ts` and tests own one immutable public view and one pending read/decode; reset aborts, disposes current/late preview and rejects concurrent selections until settlement (file reads are not interruptible). Reuse `crop-preview.ts` with optional byte/pixel limits before read/decode, pre/post-read cancellation and tests; sheet uses existing 4 MiB/4MP source limits, existing loader edge guard and EXIF/still-image handling. Other callers retain default limits. No renderer, route, persistence, HTTP upload, dependency, ABI/FFI, backend, network or cost contract change; existing 10MP geometry limit is not a heap guarantee. Unit/typecheck, normal/static frontend and documentation CI required; candidate runtime and local docs checker NOT RUN in connector session. New paths may require full postmerge main CI; preserve trusted policy. Rollback: revert candidate as a unit. F5 and manual OS/AT evidence remain open; no release/deploy/spend.

**NOW:** verify exact candidate head and main; then continue same Free sheet milestone with bounded raster renderer. No Pro milestones or paid services; no numerical PR quota. Older NOW statements are historical.

**1 December 2026 — PR #151 frozen-lock remediation:** prior security run 46581369727 and CI 46581369701 failed with ERR_PNPM_LOCKFILE_CONFIG_MISMATCH, including the Rust container frontend install. Main 46580927019 failed actual dependency audit; all other substantive jobs passed. Isolated [read-only lock generation run](https://github.com/Rofikali/imgengine/actions/runs/46583021366), helper branch `codex/security-lock-regeneration-20261201` at `9f13c026ddc746f64e0f503dddc86ce0bb7ba8ee`, used pinned pnpm 10.34.9 with lifecycle scripts disabled. Actual generated diff applied with exact hunk context/count checks; reconstructed lock SHA-256 `9a411cb39c04e66506647a63cdc5662b251c8dab07a6e21a38d82afbecb8aea5` matches runner SHA-256. Only cross-spawn 7.1.0 and glob 14.0.6 overrides/resolution/integrity/snapshot references changed. Frozen install without scripts passed; production audit critical=0 high=0 moderate=0 low=0 in helper. Helper workflow is not part of this PR or a merge candidate. Normal frozen install, full trusted CI, exact-head security audit and postmerge evidence still required. No audit/policy bypass, release or spend. Resume FREE-SHEET-01 only after remediation verified.

**1 December 2026 — security blocker / SEC-NPM-2026-12-01:** #150 merged at `971de57c2462cd02275a5aff4cfae5f07cb6ec4a`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46578824286) passed five jobs/seven skipped. #149 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46578073123) passed. #150 [main full CI](https://github.com/Rofikali/imgengine/actions/runs/46580927019), [frontend job 142415047604](https://github.com/Rofikali/imgengine/actions/runs/46580927019/job/142415047604), failed actual production audit (critical=1, moderate=1), before frontend unit/typecheck/build on main. Locked `cross-spawn@7.0.6` affected by [GHSA-ghv9-86vm-4v8m / CVE-2026-137199](https://github.com/advisories/GHSA-ghv9-86vm-4v8m), Windows batch argument injection, patched 7.1.0; `glob@14.0.2` affected by [GHSA-qxr8-q827-836c / CVE-2026-137196](https://github.com/advisories/GHSA-qxr8-q827-836c), resource amplification via ignore patterns, patched 14.0.6. GitHub reviewed both Dec 1. This is a newly reported dependency risk, not evidence of exploitation or a geometry regression. Keep critical/high and release moderate gates fail-closed. Candidate exact manifest overrides cross-spawn 7.1.0 and glob 14.0.6 only; pnpm-lock.yaml intentionally unchanged (manifest-lock mismatch), because no registry-capable pinned pnpm execution is available in this session. Not an installable or integration-ready candidate. Do not open PR until generated lock is checked. No invented integrity hash, ad-hoc lock edits, bypass, dependency-wide update, deployment, paid spend or further sheet integration. Existing five-tool routes and native code unchanged. Preserve actual #150 and #149 history; FREE-SHEET-01 remains PARTIAL.

**1 December 2026 — #149 merged / FREE-SHEET-01 geometry foundation:** #149 merged at `7a16a729ad77e0355ba56249d97e9034ca0d2631`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46576152541) passed five required jobs, seven unrelated skipped; #148 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46575513164) passed. #149 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46578073123) in progress at inspection. All five editors share responsive workspace and automated acceptance; F6-03A/B retain manual real OS/visual/AT and F5 evidence blockers, no manufactured completion. Owner go-ahead continues independently scoped Photo Sheet Maker foundation, register FREE-SHEET-01 without PR quota. New pure `utils/local-sheet.ts` + colocated Vitest tests only: integer micrometre inputs (0..1,000,000), 150/300 DPI, exact half-up conversion, provisional separate 4096-edge/10MP geometry budget, 1..64 copies, rounded uniform margins/gaps, centered row-major grid with centered partial row, immutable placements, exact count or reject. O(copies) and bounded metadata allocation only; no canvas, image decode, DOM/network, route, renderer, clipboard, persistence, PNG/PDF export or dependency. A4 300 DPI 2480x3508 = 8,699,840 pixels, about 33.2 MiB RGBA alone; 10MP is a provisional geometry ceiling, not measured memory safety or permission to allocate. Existing 4MP editor budgets untouched. No regulatory passport claims or physical-print guarantee; DPI metadata/print scaling must be validated later. Candidate unit tests cover rounding, bounds, exact count, nonoverlap, deterministic placement and fail-closed invalid input; runtime NOT RUN. New paths select shared frontend PR checks, full postmerge main under current policy; review scope before integration. No release, deployment or spending.

**1 December 2026 — #148 merged / F6-03B Crop workspace candidate:** #148 merged at `559906b22dd676935cd38766632d3b676049b248`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46573318938) passed five required jobs, seven unrelated skipped. #147 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46572849714) passed. #148 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46575513164) is in progress at inspection. Shared responsive workspace verified on Resize/Compress/Rotate/Convert; F6-03B continues with Crop. Adopt existing opt-in workspace styles on Crop, native settings and named previews sections, preserve all script/geometry/pointer handlers, native form, feedback, source selection and PNG download. Selection surface moves out of form into previews after settings and actions; it remains focusable, labelled and arrow-key operable, with next Tab reaching the visible download after output. Preserve existing source aspect ratio, percentage selection overlay and stored-pixel coordinates; add only local preview panel spacing. Existing first Crop browser case adds populated 320/1024 CSS px grid/no-overflow, stage aspect ratio within one CSS pixel, exact selection values, unchanged source/result URLs and focus order; original profile restored. Existing exact-pixel, portrait mouse/touch, keyboard, privacy, EXIF, cleanup and axe checks retained. No new files, dependencies, cases, global styles, runner, CI policy, native/API or processing logic changes. Both normal/static frontend modes required; seven unrelated jobs expected skipped. Candidate runtime NOT RUN. F6-03A automated acceptance verified; real OS/AT/manual visual and F5 evidence remain open. No deployment or spending.

**1 December 2026 — #147 merged / F6-03B shared workspace candidate:** #147 merged at `4bc872b098d4c849a268d4e14d6f3bfdb123df4f`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46569852321) attempt 2 passed five jobs, seven unrelated skipped. Prior attempt failed in unchanged static mobile Chromium Crop orientation test waiting for source image; one bounded unchanged-head retry passed, cause remains unproven. #146 [full main CI](https://github.com/Rofikali/imgengine/actions/runs/46568692538) passed. #147 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46572849714) remains in progress at inspection. Record #147 in evidence ledger, no PR quota. F6-03B candidate shares verified responsive CSS through existing app.vue, explicitly scoped to `.local-editor-workspace-card`; four actual consumers Resize/Compress/Rotate/Convert opt in. Native form/feedback remain before named previews in DOM, existing source/output/download and processing contracts unchanged; rotation controls span their own fieldset grid. One column narrow, two at 64rem, bounded 76rem desktop width. Existing operation tests assert populated layout at 320/1024 CSS px, no overflow, unchanged blob URL, restore viewport, retain output/pixel/download/axe/privacy/cleanup assertions. No new files, dependencies, browser cases, timeout, CI policy, API or native changes. Shared app and existing pages require normal/static frontend tests; seven unrelated jobs expected skipped. Crop interactive canvas layout intentionally unchanged pending separate pointer/keyboard design review. F6-03A automated acceptance verified, manual OS/AT evidence and F5 remain open. Candidate runtime NOT RUN; no deployment/spending.

**1 December 2026 — #146 merged / F6-03A automated acceptance / F6-03B workspace candidate:** #146 merged at `db6d8be172d0c890d7f68a974a40d8072e4a9b5e`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46567003284) passed five jobs, seven unrelated skipped. #145 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46566575919) passed. #146 [main full CI](https://github.com/Rofikali/imgengine/actions/runs/46568692538) remains in progress at inspection; do not claim postmerge success. F6-03A automated shared-picker admission/rejection/recovery/focus/cleanup acceptance across all five routes passed; real OS drag/drop and assistive-technology evidence unavailable in connector execution, plus F5 independent release gates. Keep F6-03A PARTIAL until these real observations, no fabricated PASS or unnecessary PRs. Completion policy permits independent workspace preparation while manual evidence blocked. F6-03B candidate: Resize only, native labelled settings and previews sections, one-column narrow and two-column at 64rem, wider bounded card, explicit source/output headings and empty state. Existing chooser, dimensions, processing, status/errors, image URLs, download, focus/order and no-upload contract unchanged. Existing populated resize test adds grid count/no overflow at 320/1024 CSS px, restores viewport and checks same output URL; pixel/download/axe/privacy/cleanup tests retained. No new cases, paths, libraries, shared global CSS, runner, selector, API or native code. Both normal and static frontend modes required; seven unrelated jobs expected skipped. Candidate runtime NOT RUN. No production release/deploy/spending.

**1 December 2026 — #145 merged / F6-03A parity acceptance:** #145 merged at `84b2f1b29bac6f31e4bfdaa5d335f2ea01f7ac59`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46565114674) passed five required jobs and skipped seven unrelated. #144 [main full CI](https://github.com/Rofikali/imgengine/actions/runs/46564580266) passed. #145 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46566575919) selected shared frontend, policy/frontend passed, browser/gate pending at inspection. Completion-based delivery remains binding; record actual #145 in the historical evidence ledger. Keep F6-03A active: Resize empty/text-only drop, malformed drop and valid recovery assertions passed on #145 exact head. Extend existing `local-picker-check.ts` helper used by Crop/Compress/Rotate/Convert with matching empty/text-only source preservation and malformed single-file rejection plus valid recovery, retaining multi-drop, native focus, no-HTTP-mutation and caller URL-cleanup assertions. No new browser cases, production changes, dependencies, files, runner, timeout, security policy or native/API code. This tests source preservation on those four routes, not their existing result preservation; Resize retains its result assertions. Candidate runtime NOT RUN. Existing helper is under the frontend PR selector but absent from reviewed main path list; expect both frontend modes in PR, full CI on main unless separately reviewed policy changes are approved. Do not disguise changes to avoid verification. Manual OS-drop/AT and F5 evidence remain outstanding. No release/deploy/spending.

**1 December 2026 — #144 merged / F6-03A acceptance follow-up:** #144 merged at `f669f50fc208f843231de3365f83bc271784ef72`; [exact-head full CI](https://github.com/Rofikali/imgengine/actions/runs/46562621812) passed all 12 jobs, and browser logs confirm desktop/mobile Chromium, Firefox and WebKit static matrices passed. The owner-approved completion-based delivery policy and schema-v2 ledger without a PR limit are on main. [Post-merge CI](https://github.com/Rofikali/imgengine/actions/runs/46564580266) is still in progress at inspection; do not equate PR success with main success. Reconcile F6-03A PARTIAL: shared picker integrated across five editors, acceptance follow-up extends existing Resize lifetime case with empty/text-only drops preserving exact source/result URLs and resource counts, malformed single-file drop rejected by existing decoder guard, cleanup and valid-drop recovery. No change to picker production code, runner, count, test timeouts, security policy, dependencies, new paths or native/API code. This exercises the shared picker via its existing Resize consumer; it does not claim new per-tool malformed-drop evidence. Existing other-editor lifecycle checks remain. Candidate runtime NOT RUN; manual OS file drop, assistive technology and F5 release evidence remain separate. No deployment or spend.

**1 December 2026 — binding owner amendment: completion-based delivery.** The former five-PR ceiling and mandatory five-step continuation cycle are revoked for all IMGENGINE features, jobs and milestones. No numerical PR-attempt quota, cap, exhaustion rule or forced feature switch. Continue the same stable feature across as many justified PRs and manual `go ahead` turns as needed until its agreed acceptance criteria pass. Fix an existing open PR first; retain one active integration PR, exact-head tests, review, post-merge evidence and rollback. Open a follow-up PR only for a genuine independently reviewable increment or necessary correction; do not create artificial PRs. Record PR history and actual remaining gaps, not a count-to-limit or percentage of PRs. A feature is DONE only on evidence, not a number of merges. If genuinely blocked by authorization, safety, environment or dependency, record the specific blocker and resume the same feature when resolved; do not bypass gates or retry indefinitely without new evidence. Preserve scoped CI, privacy, security, finite test/compute/resource limits, owner release/spend authority and Free-first direction. Historical dated checkpoints below are evidence only; all old PR ceilings, exhaustion directions and mandatory five-step procedures in them are non-operative. See the [completion-based continuation policy](../../docs/IMGENGINE_FIVE_STEP_CONTINUATION_POLICY.md)

**Current integration — PR #144:** [run 46561965645](https://github.com/Rofikali/imgengine/actions/runs/46561965645) on `987e22cd6e62024fbb5999e86b6271041977629e`: scope and Nuxt frontend verification passed; seven unrelated jobs skipped; policy's 131 unit tests passed but `git diff --check` rejected trailing whitespace in compress-image.vue and rotate-image.vue. Browser job was running at inspection. Remove trailing whitespace in those two files; no functional picker change. The owner-directed repository governance amendment is bundled in the same PR; changing previously unreviewed policy-document paths may select full CI under trusted main. Exact new head verification pending; no release, deploy or expenditure. F6-03A remains active until shared picker acceptance is proved.

**1 December 2026 — current PR #144 integration:** [PR #144](https://github.com/Rofikali/imgengine/pull/144) opened as the third F6-03A attempt (3/5). #143 main CI passed. Owner go-ahead accepted the disclosed one-time full postmerge CI for the new component and test-helper paths; no selector/ruleset change. Shared local picker covers all five editors; preflight preserved the locked 61-case matrix by adding lifecycle assertions rather than five standalone tests. Exact-head normal/static frontend CI pending; do not merge unless eligible. F5 and manual visual/AT evidence remain open; no production deploy, paid product or spend.

**1 December 2026 — shared picker integration preflight:** #143 [post-merge CI](https://github.com/Rofikali/imgengine/actions/runs/46556974904) passed. Owner `go ahead` accepted the previously disclosed one-time full postmerge verification for new component paths. Actual trusted runner `run-free-static-browser-matrix.mjs` locks 61 tests per Firefox/WebKit profile; do not increase test count without reviewing shard policy. Replace the five proposed standalone cases with equivalent drop assertions inside existing lifecycle tests: resize retains its merged coverage; crop/compress/rotate/convert reuse a small dedicated browser helper after native selection/removal (hydrated input), verifying empty-state rejection, one-file admission, multi-file rejection preserving URL, cleanup/focus/no HTTP mutation. Each asserts zero retained URLs after removal. No runner/config/timeout/security assertion changes. The new component and test-helper paths mean one-time full main CI under trusted policy; PR selects both frontend modes, seven unrelated jobs expected skipped. F6-03A remains 2/5 until an actual PR opens. Candidate runtime NOT RUN. No deployment or spending; F5/manual visual/AT remain open.

**1 December 2026 — #143 merged / F6-03A shared picker candidate:** #143 merged at `87c5291b4303fc85e73a0403f66c34a862e37175`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46555224780) passed five required jobs and skipped seven unrelated. #142 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46553603439) passed. #143 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46556974904) remains in progress at inspection. Reconcile F6-03A PARTIAL 2/5, F6-02B PARTIAL 3/5. Five actual consumers justify extraction of `components/free/FreeLocalFilePicker.vue`: native labelled chooser/drop, common one-file admission, disabled/readiness guard, emit select/reject and exposed focus; each editor owns its processing/errors/reset/worker/URLs, no new file reads, network, dependencies or route. Preserve Convert hydration guard and Crop drag cleanup. Existing resize lifetime assertions retained; existing tool-navigation spec adds five parameterized selection/rejection/remove/focus/no-POST tests. Candidate runtime NOT RUN. PR selector selects normal and static frontend modes; new component path triggers full postmerge main CI under trusted policy (`main-path-not-reviewed`). Do not weaken policy, disguise files or open integration until current main CI passes and owner explicitly accepts one-time full postmerge verification or approves separate governance review. No deployment, spending, native/API or paid product changes.

**1 December 2026 — #142 merged / F6-03A file-picker pilot candidate:** #142 merged at `e85803a99ce226d3b25e199e55ecf0686452c508`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46479898119) passed five required jobs, seven unrelated skipped. #141 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46478628936) passed. #142 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46553603439) selected Free-only; policy/frontend passed, browser/gate pending at inspection. Reconcile F6-02B PARTIAL 3/5, F6-02D PARTIAL 3/5, F6-01A exhausted 5/5. Existing F6-03A (1/5 opened) candidate implements resize-only native file chooser plus local drag/drop region, one-file admission, accessible instructions and multi-file rejection preserving current source/output. Native input remains visible and keyboard accessible; existing select/reset/resource/validation/Worker paths unchanged; picker-local rejection does not read files or reset processing. Existing resize browser lifetime test adds simulated multi-file and single-file drops, checks retained output, URL/Worker cleanup and source dimensions. Candidate runtime NOT RUN. Shared resize route also serves normal frontend, so expect both frontend verification modes (`free_only=false`), seven unrelated jobs skipped; no CI scope change, new path, dependency, native/API, paid product, deployment or spending. F5/manual visual/AT gates remain open.

**30 November 2026 — #141 merged / F6-02B responsive header candidate:** #141 merged at `22fb67586a20a446edf18e9c625cb5d40845085d`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46475994311) passed five jobs, seven unrelated skipped. The earlier WebKit full-load timeout did not recur; underlying cause remains unproven. [Main CI](https://github.com/Rofikali/imgengine/actions/runs/46478628936) selected Free-only, policy/frontend passed, browser/gate pending at inspection. Free-only business/PDF strategy is on main, no new product tools or monetization activated. Reconcile F6-02D PARTIAL 3/5; manual visual/AT and F5 disposition remain open. F6-01A exhausted 5/5. Existing F6-02B (2/5 opened) header candidate uses compact Tools navigation below 64rem and five desktop links at/above 64rem; preserves native details, keyboard/active-link behavior, routes, product availability and all existing assertions. Existing browser journey adds 800/1023/1024px navigation visibility and no horizontal overflow checks. No route, editor, shared stylesheet, dependency, native/API, policy, ruleset, deploy or spending changes. Candidate runtime NOT RUN.

**30 November 2026 — current owner direction / PR #141:** Owner approved documenting a Free-only business strategy with future browser-local PDF and printing utilities; defer Pro, Studio, SDK/Desktop and Developer API commercialization and implementation. No paid plan, ads, analytics, domain purchase, dependency, new route, production deployment or spending approved. Existing F5 safety/release and F6 quality gates remain. #140 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46471940920) passed. F6-02D third attempt #141 opened; [run 46472838136](https://github.com/Rofikali/imgengine/actions/runs/46472838136) passed scope, policy and frontend; seven unrelated jobs skipped. Browser matrix failed in existing desktop-WebKit /rotate-image CSP shard 34/61: full-load navigation exceeded 30s after HTTP 200, not the new homepage layout assertion. Cause unproven; remaining cases not credited. Keep full-load/CSP/privacy assertions and timeout unchanged; new head CI will reverify. If repeated, diagnose isolated WebKit/server lifecycle with evidence; no blanket retries, test omission, ruleset changes or false PASS. F6-02D 3/5; same PR only. F6-01A exhausted 5/5.

**30 November 2026 — #140 merged / F6-02D responsive homepage candidate:** #140 merged at `ba7c3fe4f9b75d8af9c9a2b282007e25c2078452`; [PR CI](https://github.com/Rofikali/imgengine/actions/runs/46469855057) passed five required jobs and skipped seven unrelated. #139 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46468843101) likewise passed. #140 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46471940920) selected Free-only, policy and frontend passed, browser/gate in progress at inspection. Reconcile actual F6-02D attempt #140 (2/5); F6-01A remains PARTIAL and exhausted at 5/5. Next candidate on existing Free landing/spec adds a product kicker, semantic tools heading, explicit responsive one/two/three-column grid at 40rem and 64rem, and aligned trust panel. Preserves existing five links, icons, palette, focus, privacy and no-upload contract; no new routes, libraries, folders, shared stylesheet, API, native code, CI policy, deploy or spend. Browser journey adds computed grid count and no-horizontal-overflow checks at 320/640/1024 CSS px, restores profile viewport before existing focus/palette/navigation assertions. Candidate runtime NOT RUN; no screenshot, speed or release claim.

**30 November 2026 — #139 merged / F6-02D next development candidate:** #139 merged at `5b3829613b9fe054dd78f8113db44e6a823dae8a`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46466651548) passed five required jobs, seven unrelated skipped. [Post-merge CI](https://github.com/Rofikali/imgengine/actions/runs/46468843101) selected Free-only, frontend passed, browser/gate pending at inspection. F6-01A remains PARTIAL at exhausted 5/5 (local palette roles verified; broader theme/manual visual/AT and F5 disposition outstanding). No sixth attempt. GOV-FREE-SCOPE-01 4/5; actual selective PR proof passed. Independent existing F6-02D milestone (1/5 opened) adds five local decorative SVG tool icons through existing typed catalog and landing markup; preserves routes, text, link names, keyboard order, colors and image processing. Existing browser journey asserts visible decorative SVGs, path data and unchanged navigation/palette. Source review only; candidate runtime tests NOT RUN. No new assets, dependencies, directories, native/API code, upload, release, deployment or spending.

**30 November 2026 — PR #139 same-attempt browser repair:** [run 46462334795](https://github.com/Rofikali/imgengine/actions/runs/46462334795), head `53fb7299538b20e2c7d7ba78a686e1bf7ca608a8`: trusted classifier `free_only=true`; seven unrelated jobs skipped; policy and Nuxt frontend passed. Firefox shard 12/61 failed the homepage focused background assertion (expected rgb(24, 44, 72), received rgb(18, 33, 57)) after programmatic focus; remaining tests not credited. Aggregate correctly failed. Repair uses actual Tab/Shift+Tab traversal of adjacent tool links with focus assertions, retaining all CSS color checks and production code unchanged. New head tests NOT RUN at preparation. Ruleset 27825915 requires CI verification gate and CI policy and diff validation, zero mandatory approvals, up-to-date branch, resolved threads; no ruleset change/bypass. F6-01A remains 5/5; fix same PR only, no release/deploy. F5 and manual visual/AT evidence remain open.

**30 November 2026 — current integration checkpoint (supersedes earlier staged/pending notes):** #138 [post-merge CI](https://github.com/Rofikali/imgengine/actions/runs/46433551592) passed all 12 jobs on attempt 2. [Draft PR #139](https://github.com/Rofikali/imgengine/pull/139) opened for F6-01A, fifth/final recorded attempt (5/5); GOV-FREE-SCOPE-01 remains 4/5. Five local homepage palette roles and static computed-style checks are staged for review. Exact-head candidate CI pending; verify actual five selected jobs and seven skipped. No sixth attempt, deployment or release. F5 disposition, manual visual/AT evidence and broader theme acceptance remain open.

**30 November 2026 — F6-01A final-attempt development candidate (4/5 opened):** #138 merged at `0615b90668b2c33b4d6c989013cc1f20b9860008`; [exact-head full CI](https://github.com/Rofikali/imgengine/actions/runs/46426415745) attempt 2 passed all 12 jobs; #137 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46425616838) succeeded. #138 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46433551592) in progress at inspection. GOV-FREE-SCOPE-01 ledger 4/5, F6-01A 4/5 until next PR actually opened. Candidate restores the five homepage palette roles as scoped `--free-home-*` variables in existing `free-static/pages/landing.vue`; values, markup, route and behavior preserved. Shared tokens.css and app.vue deliberately unchanged because shared consumers require broader frontend verification. Source round-trip verified; static browser spec adds computed description/focus/background/border/restoration assertions. Candidate build/browser/CI NOT RUN. No new route, dependency, folder move, API, upload, native code, deploy or cost. F5 live provenance/account/legal/owner gates remain open.

**30 November 2026 — #137 merged / GOV-FREE-SCOPE-01 development candidate:** PR #137 merged at `6ffe0347d7223a2f42db7a56dc1c470813d4c4f5`; [exact head CI](https://github.com/Rofikali/imgengine/actions/runs/46423558425) five succeeded, seven unrelated jobs skipped. Main run [46425616838](https://github.com/Rofikali/imgengine/actions/runs/46425616838) still running at inspection; seven unrelated jobs skipped. Palette baseline only; deferred token code remains in history. Reconcile #136 and #137 ledger; F6-01A 4/5, GOV-FREE-SCOPE-01 3/5 until a PR is actually opened. This branch candidate updates exact reviewed existing Free shell/config/landing paths and non-executable metadata paths, with selector fixtures. No product code moves, new dependencies, workflows, gate changes, deployment or cost. Candidate Node tests and CI NOT RUN. Do not open policy PR until owner explicitly accepts one-time full trusted-base verification; ordinary Free work remains static-only.

**Professional structure rule:** use ownership and dependency direction, not folder count. Existing Nuxt `pages/` are route discovery; `free-static/{config,site,pages}` owns Free-only content and shell; `components/free` owns shared editor presentation; `utils/local-*`, `composables/useLocal*`, `workers/local-*` own browser-local operation and resource lifetime. Shared app/CSS and editor modules used outside Free retain normal frontend verification; `server/api`, server-render components and API client remain separate. Keep `infra/docker-compose.free-frontend-dev.yml` / `Dockerfile.free-frontend-dev` and pinned browser harness. See [F6 shared UI HLD/LLD](../../docs/engineering/F6_SHARED_UI_HLD_LLD.md).

**Remote-write clarification:** Owner authorized GitHub branches, source/docs updates and existing CI. This supersedes the local-only restriction for authorized repository work, not protected-main, merge/release/security controls or deployment/spending approval. `go ahead` remains a manual continuation command.

**30 November 2026 — F6-01A / PR #137 scope repair (4/5):** Owner explicitly authorized GitHub source/docs/CI work and requires isolated Free-static verification. Prior candidate `3ec42ea06c9ba9ee468708bcec9476d5aed048fd` retained in branch history; full CI [46422536353](https://github.com/Rofikali/imgengine/actions/runs/46422536353) selected `shared-policy-unknown-or-high-risk`, and unrelated Rust/Docker jobs failed downloading Ubuntu apt indexes. This same PR now contains only the already-allowlisted static browser spec and planning docs; five-token implementation, new standalone HLD and machine ledger changes are deferred, not merged or discarded. Record attempt #137 (fourth) in this manual checkpoint; machine ledger needs later reconciliation. Exact-head CI NOT RUN at preparation. F5 disposition remains open; no release/deploy.

Use existing `infra/docker-compose.free-frontend-dev.yml` and `infra/Dockerfile.free-frontend-dev` with service `free-frontend`, `--no-deps`; Ubuntu 24.04 Node/Corepack only, separate pinned Playwright browser image. Preserve frozen install, Nuxt prepare/typecheck, local units, security/license audit, static build/verification, publication preflight, full four-profile static matrix and three always-on CI jobs. No native, Rust, SaaS/P7, P8 or unrelated Docker execution for approved isolated Free changes.

Apply DRY, KISS, YAGNI, SOLID as appropriate, composition, HLD/LLD/ADR, DSA, explicit ownership, secure-by-default fail-closed validation and risk-proportional L1–L7/CISSP/CCIE/Linux-SRE/CA-MBA-management review. Preserve current five-tool release and independent privacy boundaries.

Keep tool guide copy alongside the controls it describes. Use it for the visible introduction and SEO description.

**29 November owner boundary:** Commit frontend work locally only. Do not push, create/update PRs, merge or deploy without a new explicit owner instruction.

**F6 modular boundary:** use `free-static` shell components with `tools.ts`/`products.ts` typed configuration. Keep image workflows, workers, validation and privacy controls separate; no Nuxt Layer/package extraction before a second real consumer. [HLD/LLD](../../docs/engineering/F6_SHARED_UI_HLD_LLD.md).

**F6-02C local verification:** the extracted footer passed typecheck, 115 units, audit, static verifier and all 220 four-browser cases from the Linux-volume runner. It remains unpushed and undeployed.

**F6-02D local verification:** the landing-page privacy orientation passed typecheck, 115 units, audit, static verifier and all 220 four-browser cases from the Linux-volume runner. Keep it source-backed and local only; do not add a one-consumer shared component.

**F6 modular batch:** `free-static/config`, `free-static/site`, `free-static/pages` and `components/free` partition configuration, shell, route content and real shared editor presentation. F6-02E/F6-03A are unverified pending the owner-directed consolidated Docker run; preserve every existing test and static/privacy contract.

**28 November browser-cache checkpoint:** The exact CI image is cached and verified. Frozen install and Free static verification pass inside it; the serial desktop-Chromium suite has order-sensitive source-selection timeouts, while affected tests pass alone. Treat this as local **FAIL / Docker Desktop diagnosis**; do not alter product code, test deadlines, or no-upload assertions to make the matrix appear green.

**Live endpoint boundary (28 November):** the owner-reported Workers URL reached all intended static routes and has a real 404 plus restrictive response headers. It is not evidence of its deployed source SHA, a completed browser no-upload test, Cloudflare account configuration or release approval; use the [F5 reconciliation record](../../docs/releases/free/v1.0.0/F5_LIVE_RECON_2026-11-28.md).

**F6-02B active scope (28 November):** extend the existing shared Free header with typed availability only: `Free` may link to `/`; `Pro` and `Studio` must display as planned non-links. Retain the five tools, native Tools disclosure, no-upload/static isolation and all existing route tests. Use the Docker Linux-volume browser runner; the Windows bind mount is not a valid browser verification filesystem on this host.

**F6-02B verification (29 November):** implementation is `READY_FOR_REVIEW`: the typed Products disclosure links only Free, labels Pro/Studio planned, and returns focus after Escape. 220 static browser cases passed across Chromium desktop/mobile, Firefox and WebKit from the Linux-volume runner. Commit `95bd596` is pushed to `docs/free-docker-postmerge-134`; it has no PR, main merge or live Workers deployment.

The `free-frontend` Compose service is available on main through #134. The [task board](../../next.md) tracks the outstanding local Playwright verification.

**Free frontend local-first Docker — COMPLETED locally / not integrated (27 November 2026):** The local branch adds a one-service Ubuntu 24.04 environment for isolated Free checks; P7 remains available for integration. Do not start `rust-api`, compile native code, or use a Windows toolchain. Browser/a11y/privacy/no-upload evidence requires the separate CI-pinned Playwright image; absent image acquisition means **NOT RUN**. `verify:free-publication-ready` validates compiled candidate properties and does not authorize release. [Commands and evidence boundary](../../docs/engineering/FREE_FRONTEND_LOCAL_DOCKER_PROPOSAL.md).

**Current checkpoint — 27 November 2026, F6-00 synthetic route baseline:** #132 merged as `bbb99511867bccc579dad21d2f40e72307603b1b`, [PR CI 45979999252](https://github.com/Rofikali/imgengine/actions/runs/45979999252) passed; #131 merged-main CI 45979597557 passed. #132 merged-main CI 45991316023 still running at inspection. CI-EFF-01 five opened attempts #128–#132 exhausted; no sixth CI-EFF PR. Independent F6-00 baseline change adds synthetic browser navigation/asset/layout measurements to the nine existing static-route tests (no new test or shard, no production code). The expected trusted selection is two frontend jobs and three always-on jobs, seven skipped; actual selection and measurement NOT RUN at preparation. Record exact source/run, all profiles and results; do not claim field CWV, CDN transfer, mobile memory, performance gains or release. Owner-reported live Workers URL inaccessible again; F5 hosting/provenance/cost/legal evidence remains open. No shell migration or Products dropdown until prerequisite disposition. Existing five Free tools and nine routes unchanged. #131 included F6-00 baseline docs (conservatively fourth attempt); this independent F6-00 candidate is the fifth at most once PR assigned. Reconcile numeric ledger at next eligible broader checkpoint; do not edit its non-allowlisted path to trigger unrelated CI on this isolated change. No new service, dependency, paid feature or C/Rust/Wasm work.


**Current checkpoint — 27 November:** #131 merged as `cc4041e6e1738b7a0e1bf2271ec597996a4baa07`; [PR CI 45977976019](https://github.com/Rofikali/imgengine/actions/runs/45977976019) succeeded; [main CI 45979597557](https://github.com/Rofikali/imgengine/actions/runs/45979597557) running at inspection. Owner-approved detached portfolio documentation cafbc734 is integrated into this development candidate against the identical merged tree. CI-EFF-01 / GOV-FREE-SCOPE-01 candidate: exact reviewed local-tool source/test and shared frontend paths can select both Nuxt jobs; only existing isolated static presentation and static-specific spec opt into Free-static mode. Protected ordinary main pushes use previous main as trusted selector/gate checkout, verify exact base/head and fast-forward ancestry, and select only known frontend/planning paths; unknown/native/policy/mixed/deleted/renamed/invalid changes and merge queue remain full. Main runs no longer cancel earlier main runs, preventing loss of prior required coverage. Policy rollout itself requires full CI under old trusted base. New candidate fixtures and actual eligible PR/main runs NOT RUN; no claimed savings. Free release remains independently gated. F5 live evidence and F6 baseline outstanding; no paid product, deploy, C/Rust/Wasm or cost change.


**Owner-approved architecture direction — 27 November 2026:** One protected `main`, short-lived product-scoped feature branches, five product families with independently versioned, tested and released artifacts. Free remains the only active product; reuse visual UI without implementing paid logic. No permanent per-product branches, bulk directory moves, new toolchains, public paid source, new services or spending. This decision approves architecture direction and documentation, not releases or new product implementation. #130 merged `92703496208572f1ff07ec1cedb065bcf9b5b8af`, [main CI passed](https://github.com/Rofikali/imgengine/actions/runs/45976692568). #131 exact head `8818d6fa2258a3f4acfb066050535a7e008eb07d` has policy and frontend verification PASS, browser quality running at inspection ([run](https://github.com/Rofikali/imgengine/actions/runs/45977976019)). Preserve active CI; this documentation candidate is staged as an unreferenced commit for later integration, not pushed to the active branch or main. Candidate tests NOT RUN. See [approved portfolio direction](../../docs/ADR_PORTFOLIO_FIVE_PRODUCT_RELEASE_STRATEGY_2026-11-19.md).

Use current paths; no new C/Rust/Wasm dependency for Free, no bulk restructuring. Shared visual components only; enforce no-upload and independent product builds. Extract shared packages only after real reuse evidence.


**Owner directive — 27 November 2026, Free-only execution (supersedes older broad development-test instructions):** All agents and engineers working on IMGENGINE Free must install, build, run and test only its browser-local Nuxt/Vue/TypeScript/JavaScript/HTML/CSS/Canvas/Worker dependencies and frontend verification. Do not run C/C17, ABI, Rust/FFI, WASM, native sanitizers/fuzz, SaaS backend, Pro/Studio processing, database or unrelated infrastructure for ordinary isolated Free development. Reusable Free/Pro/Studio visual UI is permitted; paid/runtime logic is not. Keep required policy/doc-sync/aggregate checks, frontend security/license audit, static build/allowlist/CSP/no-upload/privacy, typecheck, applicable units and browser/accessibility coverage. Shared runtime/API/native/dependency/security/CI policy changes and ambiguous diffs require impact assessment and applicable broader gates; no bypass or false PASS. Current merged selector recognizes only three exact modified Free presentation paths; main push and merge queue still force full CI, and PR #131 selected full because test configuration/scripts and engineering policy docs are not approved narrow paths. This is a known mismatch, not a claim of implemented wider selection. After repairing and integrating #131, next bounded CI task is to extend exact verified Free-only scope to isolated new UI, tests, CSS and local browser tools, and design trusted previous-main diff classification for ordinary Free-only main pushes, with conservative full fallback and independent exact-artifact Free release verification. No policy rollout before tests and owner review; no production deployment, spending or weakening required checks.

**PR #131 correction:** Exact previous head `07c6d76df515e1fa2b7ee7419d84fd5b823611b1`, [policy job 140432993303](https://github.com/Rofikali/imgengine/actions/runs/45977554584/job/140432993303): 121/121 policy tests and doc-sync passed; git diff --check failed for trailing whitespace on line 7 of the F6 shared UI roadmap and acceptance matrix. Remove those trailing spaces, record this owner scope clarification in the same PR, retain all other candidate changes. New head CI NOT RUN at preparation; no new feature PR or branch. Main #130 post-merge CI was in progress at inspection. Parallel experiment unverified.

**CI-EFF-01 opt-in parallel browser experiment — 27 November 2026:** Candidate prepared on existing `codex/free-frontend-f6-batch`; main #130 post-merge CI 45976692568 still running at inspection. Static Firefox (55 shards) uses loopback port 3101; Chromium desktop/mobile and WebKit (55 shards) use 3100. All 112 invocations retained, with one-test Firefox/WebKit process isolation, separate result directories and lane logs, strict same-origin/no-upload assertions bound to explicitly validated test origin. Default serial launcher remains required and unchanged in behavior; experiment only via `node scripts/run-free-static-browser-parallel-experiment.mjs` inside approved Ubuntu 24.04 Playwright Docker after audited static build, no CI workflow switch. Fixture command `node --test scripts/run-free-static-browser-parallel-experiment.node-test.mjs`; fixture, typecheck, browsers and measured savings NOT RUN. Compare serial vs parallel elapsed/runner resource and failure coverage on same SHA/artifact; reject if any privacy, correctness, flaky, cleanup or output isolation regression. No extra PR attempt yet; five-PR ceiling unchanged. F5 live URL retrieval failed again; no live or release assertion. F6 shell and Products dropdown remain gated. No new dependencies, paid service, native/Rust or deployment changes.


**Current checkpoint — 27 November 2026 (supersedes dated status below):** #130 merged as `92703496208572f1ff07ec1cedb065bcf9b5b8af`; exact PR head `a5908eca8a8d14806a8754791a3cd77ea42dfefa` passed 12/12 in [CI 45974115518](https://github.com/Rofikali/imgengine/actions/runs/45974115518). Head-to-merge comparison has no changed files; [main CI 45976692568](https://github.com/Rofikali/imgengine/actions/runs/45976692568) was still running at inspection. Isolated Free-only execution remains unproven by an eligible later PR. #128/#129 already merged; do not reopen them. F5 live retrieval failed again; no live TLS/headers, artifact provenance, account costs or release approval verified. F6-00 bundle evidence is partial; shell migration remains gated. The owner's approved Products disclosure / shared Free-Pro-Studio UI requirement is staged as F6-02B and UI-PLATFORM-01, not a paid feature. Preserve the five Free tools and scope; no new PR until a coherent eligible integration batch. Domain, finance and monetization remain deferred.

Owner add-on: typed Products disclosure and reusable Free/Pro/Studio presentation only; Pro/Studio planned non-links, no paid logic or new routes; see ../../docs/IMGENGINE_F6_SHARED_UI_DOMAIN_MONETIZATION_ROADMAP.md.


**Owner directive — 27 November, Free frontend only / serial integration:** `go ahead` is the only continuation shortcut; next.md remains the live board. Resolve/verify the one active PR and obtain required owner merge before advancing; continue each stable feature until verified acceptance; repair the existing PR first. #128 merged 4d25bf5; #129 merged 74b4eed (12/12 CI run 45971678620); #130 is the sole active F6 integration, reconciled with repaired main. Do not modify/test unrelated Pro, Studio, C17, ABI, Rust, FFI, database or infra during Free-only work. Candidate selector restricts Free-only submode to three existing Free presentation paths plus known docs; shared/unknown/security/config/dependency changes retain broader gates. Preserve Free static build, full browser matrix, privacy/CSP/404, security/license, relevant units and shared TS compile checks. Main/merge queue/full release verification and owner approvals unchanged. See [Free scope policy](../../docs/IMGENGINE_FREE_FRONTEND_TEST_SCOPE.md) and [five-step policy](../../docs/IMGENGINE_FIVE_STEP_CONTINUATION_POLICY.md). Candidate NOT RUN; no deployment. Domain, finance and monetization deferred.

**27 November — resume-first correction, F6-00 / PR #129:** #128 exact head 95b85f0 passed 12/12 ([run 45969914525](https://github.com/Rofikali/imgengine/actions/runs/45969914525)); owner merge pending. #129 head 919fbef failed the measurement step ([job 140410107345](https://github.com/Rofikali/imgengine/actions/runs/45970668283/job/140410107345)): Git dubious ownership in Playwright container, then missing exact source SHA. Repair on existing #129 branch only: command-local trust for the exact GitHub checkout directory, separately check the obtained HEAD equals GITHUB_SHA before measuring. No wildcard/global trust or skipped tests. Candidate fix NOT RUN; CI must verify it. **Serial integration rule:** one active integration milestone/PR; resolve and verify its failures, then obtain required owner merge and reconcile dependent work before advancing. No new feature/branch/PR merely because CI is slow. Existing #130 is held until #128 and #129 are integrated; it must incorporate #129 repair and be retested. Five-PR ceiling is not a target; same-PR fixes consume no extra slot. Keep security and release gates; domain/commercial work deferred.

**F6-00 — CI evidence wiring candidate (27 November):** Add measurement fixture execution to the existing Nuxt verification job and retain a detached JSON asset inventory from the already-built, audited Free static distribution in the existing browser job. No new build, dependency, browser matrix or job; no timing or measured bundle-size claim yet. PR #128 exact head 95b85f0 remains untouched during its [integration run](https://github.com/Rofikali/imgengine/actions/runs/45969914525). New dependent branch changes are NOT RUN, NOT MERGED. See [baseline and measurement procedure](../../docs/IMGENGINE_FRONTEND_F6_BASELINE_AND_TOKENS.md). F5 release reconciliation, existing gates and owner approvals remain binding.

**F6-00 measurement preparation — 27 November:** PR #127 merged as cfb7886; PR #128 head 95b85f0 is under integration CI ([run 45969914525](https://github.com/Rofikali/imgengine/actions/runs/45969914525)). Prepare a dependent, non-PR development branch with read-only compiled asset sizing and fixtures; do not disturb active CI. No dependencies or workflow changes. Tests and actual artifact measurements NOT RUN. See [baseline and tokens](../../docs/IMGENGINE_FRONTEND_F6_BASELINE_AND_TOKENS.md). F5 live host retrieval returned DisabledError; release/hosting verification and owner approvals remain open. No further shell/layout migration until F5 disposition and required baseline.

**F6-00 / F6-01A — 27 November, development candidate:** PR #127 head 9937aee passed all 12 jobs ([run 45967764812](https://github.com/Rofikali/imgengine/actions/runs/45967764812)); owner merge pending. Source-only baseline and first seven shared palette/font tokens prepared on separate batched development branch; static CSS value round-trip checked, browser/build tests NOT RUN for this candidate. See [baseline and tokens](../../docs/IMGENGINE_FRONTEND_F6_BASELINE_AND_TOKENS.md). F5 live reconciliation remains open (live URL retrieval unavailable); do not deploy or claim release. Preserve all routes, HTML, privacy, CSP, runtime and processing behavior. Full candidate CI and baseline runtime metrics outstanding; no new dependencies or spending.

**CI-EFF-01 — development batching and trusted scope refinement (27 November, IMPLEMENTED on development branch; NOT VERIFIED):** Owner requested faster iterations. Batch bounded commits on a non-main branch with no open PR, then open/update one integration PR at a meaningful checkpoint; do not use `[skip ci]`, force-push main, disable required checks, or treat untested work as complete. Proposed exact-path selector classifies ordinary agent/status and named planning Markdown as docs-only, and four known frontend shell/tool-registry paths as frontend-only. Always-on policy/doc-sync and aggregate checks remain; native, unknown, CI, release/security, dependency, infrastructure, deletions/renames and malformed diffs retain fail-closed full scope. Main push and merge queue remain full; exact release candidate full verification and owner approvals remain mandatory. Trusted-base selector means this policy change itself runs full CI and becomes effective only after reviewed merge. Measure real job elapsed time and runner cost, not assumed speedup. See [CI efficiency work package](../../docs/engineering/CI_EFFICIENCY_DEVELOPMENT_BATCHING.md).

**Owner priority override — 27 November:** Execute original phases 1 → 2 → 3 → 5 → 8 first (live safety reconciliation, shared frontend, website/editor UX, hostname-independent performance/SEO/accessibility, and reusable Free/Pro/Studio UI foundation). Move original phases 4 → 6 → 7 to the bottom (custom domain, finance/marketing, monetization). Domain ownership is not confirmed; use the existing hostname for approved development/verification. Do not select DOM, commercial FIN/MKT or MON work on ordinary `go ahead` (sole manual continuation keyword) until the owner reopens it. Hostname-dependent canonical/sitemap/redirect/Search Console work waits for the permanent hostname. Existing F5 security, billing safety, approvals and cost controls still apply; no paid product implementation or speculative package extraction is implied by shared UI work.

**27 November — shared frontend direction:** [F6 shared UI/domain/monetization roadmap](../../docs/IMGENGINE_F6_SHARED_UI_DOMAIN_MONETIZATION_ROADMAP.md). Use shared semantic tokens, native CSS, Vue components and configurable shell/layouts; preserve Free allowlist, empty server, CSP and browser-local processing. No speculative UI library or cross-product business logic. New About/Contact routes require explicit static verifier and browser coverage. `go ahead` (sole manual continuation keyword) resume current approved work, not deployment or spending.

Free navigation and homepage implemented for review. All nine Free routes share a labelled header with Home, desktop tool links and a native mobile Tools disclosure. Keyboard checks cover Enter, Tab, Escape and focus restoration. The homepage presents five descriptive cards. Canonical URLs and the sitemap await the permanent public hostname decision.

Free v1.0.0 uses the owner-adopted solo assessment for the five browser-local tools. Build with pnpm run build:free-static from imgengine-saas/frontend in Ubuntu 24.04, then run pnpm run verify:free-publication-ready on that build. Upload only .output/public after separate exact-artifact deployment authorization. The compiled-output gate checks notices, headers/CSP, static boundaries, secret patterns and the reviewed client license report against the installed production inventory.

> **F5-HOST-HDR-01 MERGED (#85) — static Pages header contract:** Keep building `_headers` after `nuxt generate`, hash executable inline Nuxt scripts, forbid script `unsafe-inline`/eval and all Pages Functions or server APIs. Only root `_headers` is allowed; `_worker.js`/`_routes.json` remain blocked. Local Playwright must enforce generated CSP across four browser profiles. The [12/12 passing PR-head run](https://github.com/Rofikali/imgengine/actions/runs/44722531833) does **not** verify live Cloudflare hosting or approve public release. `pnpm audit --prod` moderate advisories require named reviewer disposition; never weaken the current high/critical failure gate or turn the legacy withdrawn-picomatch exception into launch approval. The legal notices are drafts and publication preflight fails by design.

> **F5-TRUST-01 (2026-11-20) — Free-only trust pages:** The Free-only `/privacy`, `/terms` and `/support` pages are **PRE-LAUNCH DRAFT** until owner/legal contact and security/hosting checks are complete. Build/prerender and test all nine static routes in Docker while preserving normal server Nuxt pages and every C/Rust source. The independent publication preflight currently refuses release. Cloudflare/provider analytics and headers still need real live-host evidence; no public deploy authorized.

> **F5-STATIC-01 — separate Free deployment artifact (2026-11-20):** Public Free v1.0.0 is a **static HTML/CSS/browser-JavaScript artifact ONLY**. A dedicated `IMGENGINE_FREE_STATIC_BUILD=1` Nuxt generation selects six Free routes and an isolated empty `serverDir`; only `.output/public` may ever be considered for a separately approved Cloudflare Direct Upload. Never include Nitro/Node, Functions/`_worker.js`, legacy server layout UI, API proxy, credentials or Rust/C binaries in public output. Preserve all backend/native repository sources and normal Nuxt server build. Verify static output with `pnpm run verify:free-static` and every local-tool Playwright case **against the test-only static server** in Ubuntu 24.04 Docker; CI PASS does not approve release. [Free release dossier](../../docs/releases/free/v1.0.0/README.md).

> **REQUIRED ON EACH NEW FRONTEND/TEST SESSION (2026-11-19):** Follow [Docker-only Ubuntu 24.04 policy](../../docs/IMGENGINE_DOCKER_ONLY_DEVELOPMENT_POLICY.md), root AGENTS, Git/worktree state and the active `next.md` row. **Before Node/pnpm/Playwright/typecheck/build**, inspect `infra/Dockerfile.p7-frontend-dev`, `infra/docker-compose.p7-frontend-dev.yml`, `.devcontainer/devcontainer.json` and `package.json` as relevant, then run tools only inside Linux Docker containers and named dependency volumes. No workspace-local Windows `node.exe`, no host fallback, no guessed PASS. **Compress #72 and Convert #76 are merged; F5 release review is the next Free gate**, not permission to reset/restart, deploy, or release. `go ahead` resumes its current blockers first; load only relevant docs and provide concise exact-SHA evidence.

> **F2C-PORTABILITY-01 + FULL REVIEW + GO-AHEAD (2026-11-19):** [PR #72](https://github.com/Rofikali/imgengine/pull/72) is under repair; merge conflict was resolved, but Firefox EXIF/GPS portability and full browser/privacy evidence must pass on the **latest** head. Apply the repository's **seven engineering levels L1–L7, CISSP privacy/security, CCIE network/no-upload, senior Linux/Ubuntu CI, CA finance, MBA product and management** review lens, proportional to changes. The canonical [model](../../docs/SEVEN_LEVEL_ENGINEERING_OPERATING_MODEL.md) and [12 F2c gates](../../docs/FRONTEND_F2C_CI_QUALITY_GATES.md) govern. When owner says **“go ahead”**, continue the first unblocked task in [next.md](../../next.md), repairing this PR before F4 if checks fail. Do not treat GitHub mergeability as passing tests or merge without owner's separate decision.

> **F6 FRONTEND EXCELLENCE PROGRAM — OWNER-REQUESTED ROADMAP, NOT IMPLEMENTED (2026-11-19):** See [F6 strategy](../../docs/IMGENGINE_FRONTEND_EXCELLENCE_PROGRAM_F6.md) and [detailed acceptance matrix](../../docs/IMGENGINE_FRONTEND_EXCELLENCE_F6_ACCEPTANCE_MATRIX.md) for the future F6-00…F6-10 design system/navbar, UX/a11y, SEO, latency, Worker/Wasm evaluation, browser CI and privacy-safe business instrumentation. **Current Free priority and exact milestone status come from [next.md](../../next.md), not the historical F1/M1.2 comments below.** Minimum Free F5 browser/privacy/security/a11y/SEO acceptance cannot be postponed to F6. No Wasm, Tailwind, telemetry, app-backend expansion or other new dependency is preapproved by this documentation. Preserve five Free tools and all seven required CI jobs.

> **LIVE FRONTEND DIRECTION (2026-11-16, overrides dated M1.2 task notes below):** F0 browser-first ADR [PR #55](https://github.com/Rofikali/imgengine/pull/55) is MERGED; M1.2 editor and M1.3 parity are already merged (PRs #47/#49). **Next task is F1 browser-local JPEG/PNG Resize** with strict privacy, resource, output and accessibility tests; no image upload, mandatory Rust/Wasm engine or server fallback. The owner-selected [four-product portfolio](../../docs/IMGENGINE_FOUR_PRODUCT_PORTFOLIO.md) names Free (**first five tools exactly Crop, Resize, Compress, Rotate, Convert**), later Pro creator workflows, Studio print workflows and independently metered Developer API; [live task states](../../next.md) outrank stale historical instructions below. Do not implement subscriptions, accounts, paid entitlements, ads, billing or more Free tools without separate decisions. [Skill 19](../../skills.md) and [commercial gates](../../docs/IMGENGINE_COMMERCIAL_READINESS_AND_UNIT_ECONOMICS.md) guide subsequent product PRs. Keep current seven GitHub CI checks and no automatic merge/deploy.

> **Current frontend status and authority (2026-11-15, post merged [PR #43](https://github.com/Rofikali/imgengine/pull/43)):** This directory contains Nuxt 4.6.4/Vue 3.5.44 TypeScript P5/P8/P12 workflows, the three same-origin proxies, and **M1.1 validated P13 crop transport in the sheet proxy**. The **browser crop UI, typed user-selection/serialization, M1.3 parity, browser-local Wasm, production accessibility/E2E, PDF, tenancy and billing remain unimplemented or unverified**. Recorded seven passing CI jobs: [PR #43 head](https://github.com/Rofikali/imgengine/actions/runs/43683324448), not a live release. Consult [source-based frontend/backend audit](../../docs/FRONTEND_LEGACY_BACKEND_AUDIT_2026-11-14.md), [Rust API contract](../../docs/api.md), [P12](../../docs/P12_PHYSICAL_SHEET_CONTRACT.md), [P13](../../docs/P13_INTERACTIVE_CROP_CONTRACT.md), [next.md](../../next.md), and [optional skills.md](../../skills.md). Current source and versioned contracts take precedence over historical P7.0 design descriptions.

> **Binding backend selection (2026-11-14):** The only approved **new IMGENGINE API/backend** is Rust/Axum under `backend/`, with safe FFI to C17. **Never** introduce or route a new frontend feature through Python/FastAPI, Django/DRF, Flask, Celery, Redis or PostgreSQL; the older backend is retained solely for authorized legacy maintenance/rollback. The existing Nuxt server-side proxy is a credential-protecting browser adapter, **not** permission to build a second independent backend. See [approved technology ADR](../../docs/TECHNOLOGY_AND_REPOSITORY_POLICY.md), [Rust-scoped AGENTS](../../backend/AGENTS.md), current [API contract](../../docs/api.md) and [next queue](../../next.md).

> **Astra frontend M1.2 start — READY:** Read the [source-backed frontend editor task](../../docs/ASTRA_P13_M1_2_FRONTEND_READY_HANDOFF_2026-11-15.md) and [Astra Track B](../../docs/ASTRA_ENGINEERING_START_HERE.md). **M1.1 is already merged**; do not reimplement Rust/Axum/proxy transport. The four existing `crop_*` fields are documented in [P13](../../docs/P13_INTERACTIVE_CROP_CONTRACT.md). **Browser `SheetRenderInput` and `createSheetRenderForm` currently do not serialize them**; add typed all-or-none optional fields plus an accessible crop UI in a focused M1.2 PR. Omitted crop preserves P12 centered fill. Test keyboard/touch/mobile, validation, result preview cleanup, and report exact SHA/CI. M1.3 image parity remains later.

**F2c browser-local Compress verification (2026-11-18):** Before implementing or declaring F2c complete, use the [canonical 12-gate F2c acceptance matrix](../../docs/FRONTEND_F2C_CI_QUALITY_GATES.md). Browser privacy/no-upload, EXIF/GPS stripping, decoded 4 MP and 4 MiB bounds, Worker cancellation/cleanup, JPEG quality and PNG-white-alpha behavior must have exact-SHA test evidence. Existing CI's frontend unit/typecheck/build does not yet run F2c Playwright tests; this pointer is documentation, not a CI implementation. Current feature state is only in [next.md](../../next.md).

## 1. Scope

These instructions apply to `imgengine-saas/frontend` and supplement the repository-level `AGENTS.md`.

The frontend is the presentation and client-experience layer of IMGENGINE. It must consume documented backend capabilities; it must not redefine backend architecture.

## 2. Current Backend Boundary

The implemented Rust HTTP capabilities are:

```
POST /api/v1/render
multipart/form-data: file
JPEG/PNG -> completed JPEG

POST /api/v1/layout-render
multipart/form-data: file, width, height, unit, dpi?, copies, columns?, gap, margin, output_format
FIT-only grid -> completed JPEG + native plan accounting

POST /api/v2/sheet-render
multipart/form-data: file, sheet_width_mm, sheet_height_mm,
  photo_width_mm, photo_height_mm, dpi?, copies, margin_mm,
  gap_x_mm, gap_y_mm, output_format,
  crop_x?, crop_y?, crop_width?, crop_height?  # ALL FOUR or NONE
physical sheet: omitted crop = P12 centered-fill; complete crop = P13 selected crop (ABI 2.3)
completed JPEG + native plan accounting
```

All three routes require server-side `X-API-Key` authentication and run synchronously through the Rust request lifecycle and bounded admission path. They are ephemeral; the API does not create durable jobs or output URLs.

The P12 sheet contract defaults to 300 DPI, accepts DPI 1..=1200, accepts millimetre decimals up to three fractional digits, and rejects a request when the exact requested copy count cannot fit. JPEG is the only output format in this slice.

Do not assume the following exist in the Rust API unless a later contract explicitly implements them:

- job creation/polling
- durable job IDs
- `/api/jobs`
- `/api/presets`
- PDF output
- durable output URLs
- job logs
- Idempotency-Key semantics
- client-supplied API credentials
- backend cancellation
- persistent image storage

Legacy FastAPI functionality may remain during migration, but frontend migration must be contract-driven and reversible.

## 3. Frontend Owns

The frontend owns:

- Nuxt/Vue application structure
- pages and routing
- UI/UX
- upload interaction
- client-side validation and user-friendly error presentation
- HTTP API client/adapters
- loading, success, failure, overload, timeout, and disconnect UX
- accessibility
- responsive behavior
- browser-compatible state management
- frontend tests
- frontend build/dependency hygiene
- presentation telemetry that contains no secrets or image contents

## 4. Frontend Must Not Own

Never move these responsibilities into browser code:

- C scheduler
- native engine lifecycle
- Rust request lifecycle
- Rust admission/concurrency control
- FFI
- workspace creation/cleanup
- server resource limits
- native security policy
- server-side authentication enforcement
- API-key validation
- secrets
- persistence
- image retention policy

The browser is untrusted.

## 5. Secrets

Never expose `IMGENGINE_API_KEYS` or any server credential to client-side JavaScript.

Nuxt runtime configuration must distinguish public browser configuration from private server configuration. A value needed only by the Rust backend must never be placed in `runtimeConfig.public`, serialized into HTML, embedded in client bundles, or logged.

The preferred production browser model is a same-origin or controlled server-side API boundary where credentials remain server-side.

## 6. API Client Rules

Do not scatter raw `$fetch` calls across components.

Create a typed API boundary with:

- explicit request/response types
- stable error classification
- timeout/abort handling where supported by the contract
- no secret handling in browser code
- no assumptions about legacy job persistence
- tests for HTTP status and problem-type mapping

Do not silently translate a synchronous response into a fake job model.

## 7. File Handling

Uploaded images are untrusted.

The frontend may perform convenience checks such as file selection, accepted media type, and user-facing size validation, but server validation is authoritative.

Do not read entire images into long-lived application state unnecessarily.

Do not persist uploaded image bytes in localStorage, IndexedDB, analytics payloads, URLs, or logs unless a separately approved product requirement explicitly requires it.

## 8. UX State Model

The first Rust render flow should have explicit states such as:

```
idle
-> validating
-> uploading
-> processing
-> success
-> error
```

Overload, authentication failure, invalid image, unsupported media, request too large, deadline exceeded, disconnect, and unavailable/shutdown responses must remain distinguishable when the backend contract exposes them.

Do not invent progress percentages when the backend has no progress telemetry.

## 9. Accessibility and Quality

New UI must be:

- keyboard usable
- semantically structured
- label-associated
- understandable without color alone
- responsive
- usable on common desktop/mobile widths
- explicit about asynchronous state and errors

Avoid unnecessary UI libraries unless their cost and value are justified.

## 10. Dependencies

Prefer the smallest dependency set.

Before adding a package, document:

1. problem solved,
2. why native Nuxt/Vue APIs are insufficient,
3. bundle/build impact,
4. maintenance/security implications.

Do not add a state-management library, UI framework, upload library, or HTTP abstraction merely for convenience.

### Current frontend security and performance boundaries

- Three Nuxt server routes perform bounded multipart parsing, private credential forwarding, and safe error mapping; they are *similar but not interchangeable*. Preserve each P5/P8/P12 contract and test before considering any DRY refactor.
- Client-side AbortController and temporary object-URL release are **not native C cancellation**. The Rust request lifecycle may finish native work after a browser disconnect.
- Never interpret a server-to-server shared API key as end-user authentication, tenant isolation, or paid quota enforcement.
- **P13 M1.1 is implemented/merged:** `server/api/sheet-render.post.ts` accepts and forwards the exact four `crop_x`, `crop_y`, `crop_width`, `crop_height` fields; `types/api.ts` and `utils/render-form.ts` still need M1.2 browser selection + serialization. Do not invent additional HTTP fields or imply M1.2/M1.3 complete.
- Browser-local image processing, when later approved, must not upload original image bytes or silently switch to server processing. Worker/Wasm remains **planned**.
- Frontend-only implementation should run focused Vitest/typecheck/build and relevant browser/a11y tests; do **not** manually rebuild the native C core or run its full sanitizer/fuzz suite unless a native/shared boundary changed. Required GitHub CI and release checks remain mandatory.
- Track dependency-audit findings and review Nuxt devtools behavior in production. Previous P14 dependency results are dated evidence, not a fresh vulnerability scan.

## 11. Testing

**CI-first output requirement:** Use [minimal-AI-context test-log policy](../../docs/CI_FIRST_MINIMAL_AI_CONTEXT_POLICY.md) and [change-scoped verification](../../docs/CHANGE_SCOPED_VERIFICATION.md). For Nuxt UI, run relevant local component/browser/a11y tests and avoid manual native re-verification without a shared C/FFI change; when a PR is published, let existing GitHub Actions run all seven jobs and read only their exact-SHA statuses or focused failed-step excerpts. A local unpushed test report is not GitHub CI evidence.

Frontend changes should use layered verification appropriate to the change:

- type checking
- build
- component/unit tests where behavior warrants them
- API contract tests for the client boundary
- accessibility checks for important user flows
- browser/E2E tests for critical upload/render/download paths when the tooling is introduced

The authoritative Linux integration environment remains Ubuntu 24.04 in Docker.

## 12. Documentation

Clearly distinguish:

- Planned
- Implemented
- Validated

Frontend documentation must reference the authoritative backend contract instead of copying stale legacy API assumptions.

## 12.1 Work-tracking and evidence handoff

**This file defines scoped frontend engineering rules; it is not the project backlog.** Before a frontend milestone, read [root next.md](../../next.md) for the current F/H/O/P status ID and next acceptance gate, the [source-backed frontend/backend audit](../../docs/FRONTEND_LEGACY_BACKEND_AUDIT_2026-11-14.md), [change-scoped verification](../../docs/CHANGE_SCOPED_VERIFICATION.md), the authoritative versioned API contract, and optional [skills.md](../../skills.md). Do not duplicate whole roadmaps or speculative routes here.

- A feature can be **planned**, **implemented in Nuxt**, **verified at a specific SHA**, or **released**; state precisely which. A merged docs-only PR is not frontend functionality or public release.
- For a change to P5/P8/P12, preserve the exact multipart fields, server-only credential, server-confirmed counts and safe error semantics. P13 M1.1 Rust/Axum/typed **server proxy** crop transport is already implemented; M1.2 must wire the **browser type/form/workflow/editor** and keep omitted crop as P12 centered-fill. M1.3 separately verifies full browser/native pixel parity.
- For browser-local work proposed after M1, the frontend may own ephemeral in-browser processing and state, but **must not** claim the work stays private until no-image-upload, telemetry, memory cleanup and optional server-fallback consent have been verified. The prohibition on server persistence in section 4 does not prohibit explicitly approved local, ephemeral user editing.
- When a milestone lands, update the relevant **next.md** ID with exact status, PR, test-head SHA, concrete verification and unresolved issues; update the relevant API/product document, not this AGENTS rulebook with an entire test report.
- Product/CA-MBA check: document customer task success and accessibility, device and network cost, bundle size, support/maintenance cost and any new server processing cost before adding broad image-editor dependencies or monetization features.
- **Testing scope:** for Nuxt-only changes, run focused frontend tests/typecheck/build and browser accessibility tests when relevant. Do not manually rerun native CMake/ASan/UBSan/fuzz without a shared native/FFI change. Existing required CI and release checks are never waived.

## 13. Git

Keep frontend changes scoped.

Before commit:

- inspect status and diff
- run relevant checks
- check for secrets
- check generated files
- avoid unrelated backend/native changes

Never push without explicit user authorization.

## 14. Architecture Rule

The frontend adapts to the backend contract:

```
Nuxt/Vue/TypeScript
        |
        v
Typed frontend API boundary
        |
        v
Rust Axum API
        |
        v
Request lifecycle
        |
        v
Bounded admission
        |
        v
C scheduler + native engine
```

The frontend must not recreate any lower-layer state machine.

## 15. P12/P13 Authority Principle

The P12 physical-sheet UI adapts to the verified ABI 2.2/Rust contract and the **additive P13 ABI 2.3 optional user crop**. It may collect physical dimensions, copy count and a **user-selected normalized source-relative crop rectangle** as preview/interactions, but it must not calculate **authoritative decoded-image crop pixel coordinates**, placement, resource budgets, or success counts; the server/native engine remains authoritative. Omitting all four P13 fields preserves the centered-fill P12 path. Display server-confirmed canvas dimensions and execution counts. Keep P8 FIT distinct from P12/P13 sheet workflows. A local crop-preview operation does **not** make the eventual Render request browser-only: source photo bytes are submitted to the existing server on user action.
