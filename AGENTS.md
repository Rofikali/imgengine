# AGENTS.md — IMGENGINE Engineering Constitution

**CORE-01 engine and thread records, 14 December 2026.** Charge the handle, registry, caller record and worker array before allocation. Keep worker count fixed and reclaim partial scheduler startup through normal teardown. Check [cache and record ownership](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#core-01-engine-and-thread-records) across failed key binding, failed clear, worker shutdown and thread exit.

**CORE-01 JPEG fallback, 14 December 2026.** Follow the [stb workspace contract](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#jpeg-fallback-workspace). Recheck the four PNG and fourteen JPEG allocation slots on reader changes. Keep header and full decode accounting separate, release on the same thread and test a progressive four-component input. For direct TurboJPEG, [measure internal workspace](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#core-01-turbojpeg-workspace) separately. Keep linker hooks test-only and verify codec build, sampling, scan mode, orientation and handle lifetime before proposing budgets.

**Native observability, 14 December 2026.** Follow the [source audit and migration gates](docs/OBSERVABILITY.md#native-instrumentation-audit-14-december-2026) in existing CORE order. Keep descriptor and bitmap charges live through teardown. Compare exact diagnostic totals after joining writers. Protect the silent ABI, fixed labels and bounded storage. No raw paths, customer data, credentials or images in diagnostics. Require concurrency and lifecycle evidence before enabling or retiring either C logging path. Application telemetry belongs to Rust after C-EXIT.

**CORE-01 public JPEG records, 14 December 2026.** Reserve the validated payload and private record together before registration. Check exact fit, rollback and cross-thread release. Keep both [C23 checks](docs/M0_C17_PORTABILITY_AND_WASM_ADR.md#output-and-queue-checks-14-december-2026) isolated from production objects and installed headers. Explicit opt-in must fail if either compiler lacks a required feature.

**CORE-01 placement storage, 14 December 2026.** Keep caller rectangles borrowed through the synchronous call. Validate the owned snapshot before submitting a worker task. [Placement ownership and measurements](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#public-placement-storage) cover all four entry points. Changes to public API implementations require C and Rust verification even with unchanged installed headers.

**CORE-01 PNG growth, 14 December 2026.** Preserve [the preflight and growth contract](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#png-growth-and-simultaneous-allocations). Review the four simultaneous PNG allocations and same-thread cleanup on any stb change. Keep C-only tests for the private bridge, exercise allocation rejection and successful reuse, and distinguish requested bytes from RSS.

**CI-NATIVE-SCOPE, 14 December 2026.** #196 merged at `3ff2524`. Verify [Rust-only selection](docs/CI_SCOPE_02_SELECTION_GATE.md) against the successful main SDK. Keep ABI v1 smoke checks on one engine per process. Never substitute an arbitrary archive or skip a required job on a cache miss.

Resume from the [native handoff](docs/ASTRA_NATIVE_FIRST_HANDOFF.md#resume-the-native-program-after-14-december-2026) and live board. Keep production C17 and C11 compatibility. Isolate C23 experiments from public headers. Apply [trusted diff selection](docs/CI_SCOPE_02_SELECTION_GATE.md#native-verification-by-language) to the entire change, including policy and dependency paths.

For [PNG workspace](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#core-01-png-workspace), verify the planner against the bundled codec and preserve empty IDAT handling. A vendored fix requires full GitHub CI even when local checks are C-only.

Preserve the separate ordinary and bounded JPEG return contracts while sharing [destination ownership](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#core-01-ordinary-jpeg-destinations). Verify byte identity against the codec directly and measure transient as well as retained storage.

For [layout memory](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#core-01-layout-job-storage), track job state separately from borrowed slab capacity. Keep the source alive through worker completion, validate crop bounds before direct row copies and check pixel parity with padded source strides.

Use the shared [worker start and join path](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#core-01-worker-stacks) for native scheduler workers. Keep the configured stack and guard charged until join. When boot fails, verify previously started threads are joined before freeing queues, the shared pool and the registry.

Keep [queue storage](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#core-01-queue-storage) aligned and account for every allocation through teardown. Verify rollback when a later worker queue fails and preserve the existing admission, FIFO and shutdown rules.

For stb decoder changes, preserve validated input bounds and [temporary RGB ownership](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#core-01-temporary-rgb-ownership). Test an exhausted destination, decode failure, counter overflow and recovery before changing the order of allocations.

For public JPEG outputs, follow [capacity ownership](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#core-01-public-jpeg-ownership) from compression through release. Verify overlap during shrink, failure to compact or register, engine shutdown and cross-thread release. Preserve raw caller frees and the installed ABI.

For bounded JPEG changes, retain the full destination preflight and failure rollback. Check byte equivalence and distinguish encoder reservations, caller-held allocations and resident memory in the [ownership contract](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#core-01-bounded-jpeg-destination-capacity).

For native thread caches, verify key creation before access and successful detachment before freeing a registered value. Cover initialization failure, explicit release and thread exit in separate test lifetimes.

For slab and arena changes, preserve [backing reservation accounting](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md#core-01-combined-backing-reservations) across partial setup, caller reuse and teardown. Check failure rollback before adding any budget enforcement.

For native codec caches, check reuse, registration failure and thread exit. Join short-lived callers before leak detection and distinguish output release from caller teardown in memory measurements.

For allocator and queue stress tests, check partial thread creation at every launch position. Join each created thread before releasing its context or shared storage.

For a slab change, verify that the backing size, allocation bitmap and release range all cover the same number of complete blocks. See the [ownership contract](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md).

For native changes, use the trusted diff and the [CI scope matrix](docs/CI_SCOPE_02_SELECTION_GATE.md) to select C or C plus Rust. A public C API change needs its Rust consumer. Preserve every selected check and the aggregate gate.

When evaluating CORE-01 memory budgets, record the engine worker count, caller lifetime and serialization of the measured entry point alongside process peak RSS.

For CORE-01 arena changes, review absolute pointer alignment, padding, reservation size and offset after rejection. The [ownership contract](docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md) records the current engine and per-job resource inventory.

For native PRs, apply the [CI scope contract](docs/CI_SCOPE_02_SELECTION_GATE.md). The active main ruleset requires both CI policy validation and the aggregate gate. For a focused native selection, check that the Docker job completed the phase selected by the trusted base.

**2026-12-11 — Phase gates synchronized:** C-EXIT now explicitly precedes new Rust features in the native ADR, roadmap and infra runbook; NATIVE-EXIT precedes future separately approved frontend. Existing Rust regression checks remain mandatory where selected. Documentation only; no implementation or fresh runtime acceptance claimed.

**2026-12-11 — Astra native-first execution entry point:** [Master handoff](docs/ASTRA_NATIVE_FIRST_HANDOFF.md) and [native-first agent skill](.agents/skills/imgengine-native-first/SKILL.md) are the current startup/continuation instructions for the native program, subject to integration and existing approval rules. Read linked contracts and live status; old frontend-first plans are historical for this phase. CORE-00 / PR #178 reconciliation candidate, then infrastructure and CI scope, C core/ABI/CLI/C SDK, explicit C-EXIT before new Rust features, NATIVE-EXIT before separately approved frontend. Historical C/Rust CI is not acceptance; fresh head checks pending. Preserve Free history, no runtime code, spending or deployment in this documentation change.

**2026-12-11 — PR #178 reconciliation:** preserve both main `5dc82adb90045b98d17fbf378d53949a0b3fe084` Free-release history and native-first branch `26b064914d2305d4af21457cb1391d42a8ca129a`. Historical exact-head CI [12/12](https://github.com/Rofikali/imgengine/actions/runs/48719242964) and [C-only/Rust artifact consumer](https://github.com/Rofikali/imgengine/actions/runs/48719243023) passed on the latter head; new integrated manual lane skipped. No local Docker tests or new acceptance claimed. Free release approval remains independent; new frontend work deferred. Fresh checks required on reconciled head.

**2026-12-11 — INFRA-NATIVE-PHASE-01:** owner requests real separate C-only, Rust artifact-consumer and combined C/Rust Docker lanes. [Native phase runbook](infra/NATIVE_PHASES.md) governs explicit accepted C artifact checksum/source handoff and future integration. New candidate config/scripts/workflow; existing full CI, Free/P7/P8/P14, backend runtime and deployment rules unchanged. No frontend, public listener, spend, release or local Docker runtime proof. Reconcile exact-head CI before acceptance.

**2026-12-11 — CORE-00 candidate CI correction:** [Initial PR #178 run 48717543411](https://github.com/Rofikali/imgengine/actions/runs/48717543411) policy job 149755662231 passed 131/131 policy tests and DOCSYNC (16 paths), then failed git diff --check for a new blank line at EOF in the frontend integration document. Remove only that extra blank line; new exact-head CI pending; no runtime or policy change. Initial run is not acceptance.

**2026-12-11 — Native-first program (owner-directed; documentation candidate).** See [native-first ADR](docs/ADR_NATIVE_FIRST_2026-12-11.md), [A–Z roadmap](docs/NATIVE_FIRST_ENGINEERING_ROADMAP.md), [product contracts](docs/NATIVE_FIRST_PRODUCT_CONTRACTS.md) and [deferred Product Platform integration](docs/NATIVE_FIRST_FRONTEND_INTEGRATION.md). Upon integration, current IMGENGINE engineering scope is C17 core, C-only CLI, C SDK, Rust FFI/SDK/supervisor/local API and headless Pro/Studio. Earlier Free-only sequencing is superseded for this scope only; preserve Free and original frontend, no frontend changes until native exit and separate web approval. No spend, upstream source import, public release or deployment. Existing safety, CI and licensing gates remain. Start CORE-00 then CORE-01/02; exact candidate runtime/CI evidence not yet available. Prior dated entries are historical, not overrides.

**Same-PR review, 8 December:** Ensure publisher regression tests run in the existing detached-evidence CI on PR/push, without installing tooling or invoking deploy. Immediately before upload, compare audited full tree digest to the signed value (reject unlisted extra files) and recheck attached configuration. Earlier main 2207b630 integration run 48059334181 completed successfully; prior candidate run evidence is not this new head. Exact new-head CI and real Wrangler preflight NOT RUN at preparation. [Final stabilization](docs/releases/free/v1.0.0/FINAL_PUBLICATION_STABILIZATION.md).

**8 December 2026 — F5 final stabilization / owner-directed maximum progress (candidate IMPLEMENTED, NOT VERIFIED).** Existing PR #177 records eight owner observations; extend the same branch with shared local/production hosting checks and source-backed Wrangler discovery reconciliation. No policy weakened or deployment authorized. [Final publication stabilization](docs/releases/free/v1.0.0/FINAL_PUBLICATION_STABILIZATION.md) controls next steps; complete exact-head CI then freeze one reviewed source, retain detached evidence and actual legal/license dispositions. Earlier local/unpushed claims and old candidate hashes below are historical; latest baseline main is `2207b630`. New-head tests NOT RUN at preparation.

**8 December 2026 — F5-TRUST-FINAL owner acceptance update (owner-reported).** The owner reports completion of all eight requested observations: account-wide MFA/recovery readiness, billing/spend review, satisfactory nine-tool device testing, physical sheet print/dimensions, independent PDF reader check, keyboard/assistive-technology acceptance, notice review and independent legal/licensing review. Do not infer missing measurements, billing amounts, reviewer dispositions, artifact identity or deployment consent. Earlier statements of missing owner observations are superseded only to this extent. Independent evidence assembly and exact-artifact authorization remain separate. Documentation-only; no release or provider action; new-head CI NOT RUN. [Owner acceptance record](docs/releases/free/v1.0.0/OWNER_ACCEPTANCE_2026-12-08.md).

**8 December 2026 — F5 Workers local candidate checkpoint.** PRs #170–#175 are merged; main 37161cdbf0c1fa85ad16ce9dda28b6965c4b2d9a passed 12/12 in [47820357254](https://github.com/Rofikali/imgengine/actions/runs/47820357254). Local source $sha corrects the published host disclosure and stabilizes browser interaction timing. Ubuntu 24.04 Docker: typecheck, 26 files/173 unit tests, static build/guard, and zero-finding release dependency audit passed; Chromium desktop/mobile, Firefox and WebKit each passed 89/89 on the exact rebuilt static output. Review-only candidate: 80 files/1,051,343 bytes; tree $tree; archive $tar; SBOM 21 components ($sBom). This branch is unpushed, so exact-head trusted CI/preflight is still pending. Current static asset request/storage terms are free within Workers Free limits; account accrued balance remains unknown. Candidate is not approved. Legal/license/provenance/owner gates, account evidence, manual acceptance and exact-artifact deployment approval remain open. Preserve white-tooth-f003; no push, deployment, credentials, spend, tag or release approval is authorized.

**6 December 2026 — F5 Workers publication engineering IN_PROGRESS.** PR #170 initial head `202985bbe237e2c458bebdf243fc1be81b1c13b6` passed 12/12 required integration checks in [47647481433](https://github.com/Rofikali/imgengine/actions/runs/47647481433), including the four-browser and required gate; detached contract run [47647481445](https://github.com/Rofikali/imgengine/actions/runs/47647481445) passed. Manual preflight [47648104079](https://github.com/Rofikali/imgengine/actions/runs/47648104079) failed its combined static generation/Workers smoke step and skipped later candidate checks; the same PR now splits those diagnostics. Docker publisher install/audit and 12 focused tests passed. No deployment, credential, paid service or tag. Preserve all nine tools and trusted CI. See [current Workers plan](docs/releases/free/v1.0.0/WORKERS_STATIC_PUBLICATION_PLAN.md).

**6 December 2026 — F5-HOST-WORKERS-01 (documentation candidate; implementation not started).** Owner requests recording the Cloudflare evidence and Workers Static Assets Free migration plan. Dedicated `imgengine` target; preserve `white-tooth-f003`; retain nine browser-local tools and zero hosting expenditure target. Owner-supplied screenshots/report show Workers Free, no invoices/payment method and free entitlements; total accrued charges and inaccessible inventories remain unverified, MFA enforcement still pending. Existing Pages machine contract and verifier remain unchanged; no deployment to either host, no new features, spend, credentials, analytics, ads or domain. Main `732793af` integration 12/12 and preflight 3/3 passed on 5 December; candidate NOT APPROVED. New-head CI NOT RUN at preparation. [Canonical migration and owner evidence](docs/releases/free/v1.0.0/WORKERS_STATIC_PUBLICATION_PLAN.md). NEXT: review documentation, then migrate manifest/schema/verifier/configuration/CI together with negative tests; prior Pages instructions below are historical for migration planning, not deployment authority.

**5 December 2026 — POST-MERGE VERIFIED.** PR #167 merged at 78414f0c0d554921038049cac48db909e53353b8. PR head 711b2472949e7e595ab670436143153137881a69 passed all 12 selected integration checks, Free artifact/evidence checks and zero-moderate security audit. A separate desktop-WebKit regression test passed early file selection. Merged-main checks are pending. The production audit reported zero at every severity after cross-spawn 7.1.1 and minimatch 11.0.10. Free remains unreleased. Exact artifact approval, actual account evidence, font-rights and legal reviews, printing, real-device and assistive-technology acceptance remain open.

**5 December 2026 — security audit repair.** CI on main identified GHSA-w3gc-668g-rf8f in cross-spawn 7.1.0. Its indirect consumer is build-only @nuxt/devtools through execa, not the production browser tree. The existing overrides now resolve cross-spawn 7.1.1 and minimatch 11.0.10. Ubuntu 24.04 frozen-lock install and zero moderate-or-higher audit passed. PR #167 reruns the full selected CI and release preflight.

**5 December 2026 — Free post-merge acceptance.** #166 merged as 560bd66c77d1f06d994331eb671b4ee85d6ac2d5. Main integration run 47318226016 passed all 12 jobs on retry. The first attempt lost a crop selection on desktop WebKit. During hydration, consume any file already selected in the HTML input. Preserve the normal change handler and cancellation checks. See the Phase 3 publication handoff for artifact reconciliation.

**4 December 2026 — Phase 3 release review.** The Free candidate plan names nine tools. The compiled-output guard compares those capabilities with audited routes. Keep the operator signature and private review records detached. Release and tag require separate authorization. See the Phase 3 section of the publication handoff.

**4 December 2026 — FREE-PUBLISH-HANDOFF-01 / Phase 3:** Owner selects IMGENGINE Free publication preparation in Codex. #165 merged at `2d50b20375b0656fed5cc681acdff7b93dbb789d`; main integration 47247308162 (12/12), evidence 47247308125 and security 47247308048 passed. Nine tools implemented, all four browser profiles passed; manual print/device/AT/PDF viewer and F5 acceptance remain. [Current Codex publication handoff](docs/releases/free/v1.0.0/CODEX_PUBLICATION_HANDOFF.md) controls next work; reconcile stale five-tool release plan and Pages/Workers discrepancy, no inferred final scope or deployment approval. Maximum-progress Free-only, no new arbitrary PDF parsing before separate admission, no unrelated native/Pro work, no CI bypass, spend, schedule or unauthorized deployment. Prior #165 failures historical. Documentation-only candidate, new CI not yet run.


**3 December 2026 — FREE-PDF same-PR recovery and harness adoption:** PR #165 head `335966ad38b172bc03106fa3e8453a238fe95db7` failed [browser matrix](https://github.com/Rofikali/imgengine/actions/runs/47024275036/job/143973286442) (seven desktop Chromium failures: PDF route 48px overflow at 320px, shared navigation 22px overflow in six tests); 10/12 integration jobs, detached evidence and lockfile audit passed. Hypothesis: nine desktop links exceed available flex width; PDF intrinsic file control and full-width action sizing overflow narrow workspace. Allow desktop header wrapping without hiding links; constrain PDF label/input/fieldset and border-box actions within available width. Retain all existing browser assertions and profiles; later profiles not run on failed head. Candidate runtime NOT RUN; require fresh exact-head CI, then main evidence. Owner requested methodology transfer; [Free engineering contract](docs/engineering/FREE_HARNESS_CONTINUATION.md) applies only verified planning/checkpoint principles, not autonomous dispatch. No native/Pro work, new dependency, publication or expense.


**3 December 2026 — FREE-IMAGE-PDF-01 same-PR typecheck and license recovery:** #165 head `2b7d7eb593856b1d7016b39770a57b61cbf39403` evidence 46890540007 passed; integration 46890540090 and security 46890540025 failed. Local-tool browser job 143493200933 ran 132/132 passing across all four profiles; static artifact scan passed (79 files, 1,045,907 bytes), publication readiness check correctly rejected old exact license fingerprint; remaining static matrix NOT RUN. Frontend 143493200811 and security 143493114036 failed TypeScript test-only `PDFRawStream` lookup overload; use untyped context lookup plus explicit runtime instanceof guard, retain stream Filter/Width assertions. Read-only diagnostic [47024032183](https://github.com/Rofikali/imgengine/actions/runs/47024032183) at `4986f0f44c6b9c00b97ec6a5849552bf6a9cf6bf` passed frozen install, production audit, static build/scan, production inventory match for all 16 base + five PDF entries. Reviewed actual appended installed license/notice texts in job 143972451756. Original report SHA256 `e3c00e1a449a0af05aa57b90189b39857e8f0b1e0d54357262ee17c07dc0c25e` exactly preserved as prefix; new complete report SHA256 `559e2a268b3bf0cac9b49678d7e63608731e70cc1f80d8041e19ff5ca837a629` pinned, explicit five worker package/version/license and production inventory checks added, duplicate/missing/changed entries fail closed. No automatic acceptance of changed hashes, no workflow/security bypass, no changed lock or runtime feature scope. License reconciliation is technical inventory evidence, not legal signoff; font-data and nested copyright/license obligations remain subject to independent legal review. Temporary diagnostic workflow never merge. Candidate local typecheck/runtime NOT RUN; full exact-head and main required; 89 static tests per profile unchanged. Independent renderer/device/AT/printing/F5 remain open. **NOW:** verify repaired #165 and fix remaining failures on same branch before arbitrary-PDF research/implementation. No spend, Pro/native/API, release or deployment.

**2 December 2026 — FREE-IMAGE-PDF-01 integrated candidate / application photo verified handoff:** #164 corrected exact head `f572f53279e6e2df8fadb6a2f6be49cfdacc31a4` integration 46882136504 and evidence 46882136505 passed; merged `58a80e7b925235c283e1b9eaa86cc1b3480cba6a`. Main [CI 46885313747](https://github.com/Rofikali/imgengine/actions/runs/46885313747) all 12 jobs and evidence 46885313702 passed. Application photo automated acceptance verified; manual gates open. FREE-IMAGE-PDF-01 ninth Free route `/image-to-pdf` adds ordered 1–8 still JPEG/PNG images, per-file 4 MiB/4MP/8192 edge, aggregate 16 MiB/16MP, sequential stored-raster header checks before decoding, EXIF strip for stored orientation, fresh browser JPEG quality 85 and white alpha compositing, A4/US Letter portrait/landscape, 0–72 pt margins, one centered aspect-fit image/page, no original metadata/filenames copied, provisional 20 MiB aggregate encoded JPEG/24 MiB PDF limits. Dedicated one-operation worker, 60s timeout, termination and generation/URL cleanup, no main-thread fallback, no arbitrary PDF input, embedded user text/fonts, scripting, OCR or existing PDF editing. Existing pdf-lib 1.17.1 MIT selected for bounded creation only; upstream inactivity and reported parseDate ReDoS issue #1773 are maintenance/security risks, not solved by a zero-advisory audit. No production use of PDFDocument.load; test-only load of freshly generated synthetic output. Disposable read-only probe 46889330463 frozen ignore-scripts install and all-zero production audit passed; license inspection stopped on tslib package export restriction. Corrected [probe 46889525810](https://github.com/Rofikali/imgengine/actions/runs/46889525810), head `72531fc0d32b72cff8971b985aa57821d07b7c2d`, succeeded: all-zero audit, five exact package license records, synthetic 812-byte 1-page A4 PDF re-read. Real pnpm 10.34.9 lock transferred by exact 9-hunk reconstruction and independent SHA256 `a14bf118c1eeaf9ff13d529a0c616d40d742222e283d304a17f4da255f1884e4`; temporary workflow must never enter main. One new direct dependency and four new transitive packages; Nuxt/Vue unchanged. Static prepare verifies exact PDF dependency versions/license IDs, appends installed license and notice texts to artifact (worker bundles may be missing from main Vite report); actual output/license review pending. Route/SEO/navigation/terms/static payload and evidence inventory synchronized, expected 89 static shards (83+4 route-generated+2 explicit browser tests). Unit tests on layout, byte limits, result and cancellation; browser tests on ordered two-page JPEG stream widths, page sizes, download, privacy, axe, cancellation, invalidation. Candidate typecheck/build/browser/discovery/docs checker and independent PDF rendering NOT RUN locally. No new server/paid service/expenditure, native/API, Pro or deployment. Manual representative-device heap/latency, independent PDF renderer/print, AT and license/legal release acceptance required. Existing F5 freeze and physical print remain separate. See `docs/engineering/FREE_IMAGE_PDF_ACCEPTANCE.md`. **NOW:** verify same-PR exact CI and full main, correct any failures, then evaluate PDF-to-image and arbitrary-PDF parsing under separate dependency/threat/resource gate. Maximum-progress Free-only rule retained.

**2 December 2026 — FREE-APPLICATION-PHOTO-01 same-PR static content recovery:** #164 head `d5543659a75d28364dc3171fafcc91f630f3eb61` passed detached evidence 46881071310 and 10/12 integration jobs including frontend, native and Docker; [browser job 143460079373](https://github.com/Rofikali/imgengine/actions/runs/46881071454/job/143460079373) failed the desktop Chromium static introductory-guide contract (`download` missing), with 82/83 desktop static tests passing, including application crop/target/cancellation tests. Remaining static browser profiles NOT RUN after fail-closed stop; aggregate gate failed. Correct shared visible introduction and SEO description in application-photo.vue to explicitly state local JPEG download. Preserve existing exact guide/metadata assertion, all browser profiles and expected 83 shards, no algorithm/dependency/security policy changes or test skips. Local runtime NOT RUN; require exact-head CI, then main CI. No new expenditure, deployment, release, native or Pro work. **NOW:** verify corrected #164; fix any further failures on the same branch before progressing to PDF work. Manual device/AT/printing and F5 gates remain open.

**2 December 2026 — FREE-APPLICATION-PHOTO-01 integrated candidate / FREE-SIGNATURE-01 and SEC-NPM handoff:** #162 exact head `aad14abb820be7368492952fa038fe83f4dc98eb` passed integration 46811569843, evidence 46811569865 and security 46811569909, merged `42e54240164ce18a980c5bec1d988c07d7441a48`. Main [full CI](https://github.com/Rofikali/imgengine/actions/runs/46839885990) (12 jobs), evidence 46839886018 and security 46839886021 all passed. Signature automated acceptance verified; manual device/touch/AT remain open. Security recovery verified within current audit/build scope, no guarantee against future advisories. Diagnostic PR #163 closed unmerged (temporary workflow must never enter main). Candidate eighth Free route `/application-photo` combines validated stored-raster JPEG/PNG import (4 MiB/4MP, 8192 source edge), user-defined output 1–4096 pixels per edge/4MP, decimal KB maximum 1–4096, aspect-cover framing with x/y 0–100 and zoom 100–400%, schematic crop guide, white alpha compositing, dedicated one-operation worker with 30-second timeout and termination on cancel/error/success, existing finite 12-quality JPEG ladder, encoder output header/dimension/byte checks and guarded URL publication/cleanup. Keep source bitmap alive through encode; no main-thread fallback, fail closed on unsupported browser. Defaults 200×300/50 KB illustrative only; no named official presets, biometric analysis, face detection, automatic background replacement, minimum-size or acceptance guarantee. User must compare receiving authority instructions. Existing tools preserved; terms scope updated; static route/payload allowlists, navigation, SEO, evidence fixture inventories and locked matrix synchronized. Expected 83 isolated shards (77+4 route-generated+2 explicit browser tests). Unit tests cover geometry/validation/cancellation/over-target refusal; browser tests check actual center/right crop pixels, dimensions, size, download, axe, invalidation, cancellation and privacy. Candidate runtime/typecheck/discovery/docs checker NOT RUN; exact-head and full main checks mandatory, repair same PR if needed. No new dependencies, servers, native/API, Pro, paid service, expenditure, deployment or release. F5 and physical print/device evidence remain open; reconcile historical release scope independently. See `docs/engineering/FREE_APPLICATION_PHOTO_ACCEPTANCE.md`. **NOW:** verify candidate, correct failures on same PR, merge on exact required success and verify main; then evaluate image-to-PDF under separate security/licensing/design acceptance. Maximum-progress Free-only rule retained, no PR quota.

**2 December 2026 — FREE-SIGNATURE-01 same-PR browser recovery:** #162 head `3899af295ed93330481efc497d28dcf249729875` passed [lockfile security](https://github.com/Rofikali/imgengine/actions/runs/46809560175), [detached candidate evidence](https://github.com/Rofikali/imgengine/actions/runs/46809560261) and 10/12 integration jobs including Nuxt frontend, Docker and Rust; [browser job 143216247781](https://github.com/Rofikali/imgengine/actions/runs/46809560166/job/143216247781) reported 112 passed, four failures, final gate failed. All four draw/undo cases passed. Import test Chromium desktop/mobile and Firefox passed alpha readback but timed out on exact Format label; WebKit returned alpha 0 rather than 255 at the center. Correct source/format/background accessible naming with explicit aria-labelledby, keep exact role/name selection. Suspected deferred canvas source lifetime (not proven): replace cross-canvas cropped scaling with bounded pixel-center bilinear resampling of cleaned ink alpha into caller-owned destination ImageData; exact black-over-white compositing, validate dimensions/bounds/buffer ownership, retain imported image until source readback, clear input only after materializing source pixels, put destination pixels directly. O(source pixels + output pixels) raster work; no new pixel ceiling or measured heap/latency claim. Unit tests check interpolation, white/alpha values and invalid/aliased buffers. Browser tests retain exact transparent margin and opaque center checks, strengthen draw nonblank and JPEG white/dark pixel readback; no skip, timeout expansion or shard count change (77 expected). Candidate local runtime NOT RUN, real four-browser and full main verification required. Keep exact security-patched lockfile and no new dependencies/paid services/native or Pro work/deployment. Manual device/AT/print and F5 remain open. Rollback as a unit without reverting known vulnerable dependencies. **NOW:** verify repaired #162, correct remaining failures on same PR; merge only when exact-head gates pass, then verify main. Maximum-progress Free-only rule retained.

**2 December 2026 — SEC-NPM-2026-12-02 / FREE-SIGNATURE-01 same-PR recovery:** PR #162 head `d0bad45e6d295f5c8fb323010af7a5e74244c9b5` failed production audit (run 46808909542, job 143213933444: critical=0/high=19/moderate=3/low=1). Existing locked dependency tree, no evidence of a signature source defect from this audit. Isolated read-only workflow on diagnostic branch (never merge) run 46809256677 generated a real lock with pnpm 10.34.9 and frozen ignore-scripts install; high=1/low=1 remained (tar GHSA-7c32-79xj-j3jp >=8.0.2, node-forge GHSA-w73w-hhm4-q25p >=1.4.4). Second [probe 46809345175](https://github.com/Rofikali/imgengine/actions/runs/46809345175), head `c8a28fb69729b3c4325e887b91500b7d74215fd3`, passed lock regeneration, frozen ignore-scripts install and existing zero-moderate production audit: critical/high/moderate/low all zero. Candidate updates matching package.json overrides minimatch 11.0.8, ws 8.23.0, tar 8.0.2, terser 5.51.3, node-forge 1.4.4; actual runner-generated pnpm lock transferred by applying all 63 logged diff hunks with exact context and count checks and independently matching SHA-256 `d1c6c64f765b7d61b8a4aaaadea308aa9588467e6b431888207c1486fa8d5fa5`. Existing Nuxt/Vue/direct dependency versions unchanged. Tar major override requires compatibility evidence; isolated probe is not normal build/typecheck/browser acceptance. No audit bypass, no permanent diagnostic workflow, no production deployment, no paid service or new direct dependency. Local registry unavailable; exact-head normal and lockfile security CI, full browser matrix and main verification pending. Keep PR #162 open and repair on same branch; do not merge until required gates pass. FREE-SIGNATURE-01 remains PARTIAL. Roll back candidate as a unit if incompatible; do not revert to known vulnerable lock for release. F5 gates unchanged.

**NOW:** verify updated PR #162 exact head and fix any real compatibility or browser failures; then merge only on full required success and verify main. Maximum-progress Free-only rule retained.

**2 December 2026 — FREE-SIGNATURE-01 integrated visual signature candidate / FREE-TARGET-KB-01 verified handoff:** #161 exact-head CI 46644173451 passed all 12 jobs; squash merged at `e14ebda5760e2daa3142e530b8972d606e8d9646`. Main run 46651854209 attempt 1 failed Ubuntu archive connectivity during APT index retrieval (job 142657917217; native Docker tests not executed); failed-job retry accepted, [attempt 2](https://github.com/Rofikali/imgengine/actions/runs/46651854209/attempts/2) completed success, all 12 jobs including Docker and aggregate gate. No CI policy bypass or source change for recovery. Target-KB accepted within automated scope, manual near-limit device measurements remain open. FREE-SIGNATURE-01 candidate adds `/signature-maker`, bounded 800×300 drawing pad (128 strokes/8192 points), undo/clear, local validated JPEG/PNG import (4 MiB/4MP), black-ink extraction using integer luminance/alpha and explicit near-white cutoff, automatic bounding-box trim, aspect-preserving fit and 5% short-edge padding, 2048-edge/1MP output, transparent or white PNG, white JPEG, optional existing 1–4096 decimal KB quality ladder, local preview/download and cancellation generation guards. This is a visual image tool for authorized signatures, not signature authentication or certified electronic signing. Main-thread Canvas processing is bounded by pixels, not measured latency or heap; outstanding native encode slot remains occupied until callback settles even after cancel/20-second timeout; browser reload may be necessary if callback never returns. Keyboard-only users can import rather than draw; manual touch/OS/AT/device acceptance remains open. Route registry, SEO, navigation, explicit static and payload allowlists, evidence fixtures and static browser matrix synchronized; expected 77 isolated shards (71+4 route-generated+2 explicit tests); unit and browser tests written, candidate discovery/runtime/typecheck/docs checker NOT RUN. Require exact-head and full main CI; fix same active PR on failures. No new dependencies, backend/native API, Pro, paid services, spend, release or deployment. Existing release plan remains historical five-tool scope; reconcile separately before exact-source freeze. FREE-SHEET-01 physical print/device gates remain open. See `docs/engineering/FREE_SIGNATURE_ACCEPTANCE.md`. Rollback as a unit.

**NOW:** verify FREE-SIGNATURE-01 exact-head and main; address defects within same PR, then pursue independent application-photo and PDF work as gates allow. Maximum-progress `go ahead` binding; no quota. Older NOW statements historical.

**1 December 2026 — FREE-TARGET-KB-01 integrated compression candidate / FREE-SHEET-01 handoff:** #160 merged at `2236f699e2ddf61c15e85c3b605c9f0e314f1eb3`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46637906255) and [main CI](https://github.com/Rofikali/imgengine/actions/runs/46640782262) passed. Maximum-progress owner rule is binding. Six-tool static site and PNG physical-density implementation accepted within automated test scope; physical printer, representative device memory and manual OS/AT acceptance remain NOT RUN, not waived; continue independent Free work without claiming release or sheet completion. Candidate FREE-TARGET-KB-01 adds a target-file-size mode to existing `/compress-image` (no seventh route), decimal KB = 1000 bytes, 1–4096 KB, quick 20/50/100/200 KB presets, fixed source dimensions, descending 95..40 quality ladder in steps of five (12 attempts maximum per operation), single in-flight encode, accept first valid candidate at or below byte target without assuming monotonicity or promising optimum/exact size, reject unreachable target with resize guidance. Reuse existing validated preview, worker bitmap transfer and local Canvas fallback; white alpha compositing, stored-pixel orientation and no upload remain. New target encode phase provisional 20-second timer, cancellation/stale generation checks, clear prior output on settings change, show actual bytes and achieved quality, preserve manual-quality default and existing range. Bitmap transfer ownership terminates worker before target encoding; no second ladder after handoff. New unit tests cover exact boundary, nonmonotone results, attempt ceiling, cancellation, invalid inputs/encoding; browser tests cover real target output, synthetic unreachable target and stale callback after cancellation. Expected 71 static shards (68+3); discovery/runtime/typecheck/docs checker NOT RUN in connector session; require exact-head and main CI. No new dependencies, backend/native, routes, network, Pro, paid services or spending; no release/freeze/deploy. Existing historical five-tool release plan requires independent F5 reconciliation and exact-source evidence. Rollback as a unit. See `docs/engineering/FREE_TARGET_KB_ACCEPTANCE.md`.

**NOW:** verify candidate exact-head and main, fix existing PR on failures; continue compatible Free work under maximum-progress instruction. FREE-SHEET-01 remains PARTIAL for manual evidence; do not assert physical print or measured heap guarantees. No quota; older NOW statements historical.

**Binding owner instruction — maximum-progress `go ahead` (1 December 2026):** On each manual continuation, inspect live work and current CI; complete as much safely compatible Free-only work as the session permits, including implementation, tests, review, corrections, documentation and integration when all required checks and authorization allow. Batch related changes on one non-main branch, keeping one active integration PR; no arbitrary PR count or one-small-change-per-turn restriction. Fix an existing active PR before opening another. Do not stop merely after one subtask while further authorized work is safe and feasible; stop at genuine pending verification, access/tool limits, unresolved risk, independent acceptance or release gates. Record exact evidence, remaining blocker and next action; do not claim asynchronous work or promise later delivery. Preserve all trusted CI/security policies, no paid services, Pro work or production deployment/release without separate authorization. This supersedes historical numerical quotas and narrower continuation wording; does not override safety or independent release gates.

**1 December 2026 — FREE-SHEET-01 print-density and acceptance batch:** #159 merged at `bd9b0d0ad4bcedf33df6cfba5029a0cdfec067ef`; [PR CI](https://github.com/Rofikali/imgengine/actions/runs/46622742257), [PR candidate-evidence checks](https://github.com/Rofikali/imgengine/actions/runs/46622742121), [main full CI](https://github.com/Rofikali/imgengine/actions/runs/46625320508) (all 12 jobs) and [main candidate-evidence checks](https://github.com/Rofikali/imgengine/actions/runs/46625320509) passed. Sixth Free route accepted in tested scope. This candidate batches `local-sheet-density.ts` bounded PNG chunk structure scan and pHYs replacement with CRC, 150/300 DPI (5906/11811 pixels/m), preserved compressed image data via Blob slices, 64 KiB read window, 8192-chunk and existing 48 MiB encoded-output ceilings; no claim of full PNG validation or exact browser heap. `local-sheet-png.ts` integrates metadata before returning, tests cover replacement/idempotence, malformed structure, cancellation, size ceiling, window crossing and CRC fixtures. Editor guides actual-size printing and warns of printer margins/density support. Extend real browser 150 DPI density readback and add A4 300 DPI synthetic dimensions/density/size/timing case; expected static shard count 68, discovery/runtime/typecheck/docs checker NOT RUN in connector session. No real physical print or heap evidence claimed. See repository-relative checklist `docs/engineering/FREE_SHEET_PRINT_ACCEPTANCE.md`. No dependency, native/API, backend, Pro, spending or deployment changes. Release evidence must be regenerated on independent exact freeze; F5/manual OS/AT, physical printing and memory acceptance remain open. Rollback as a unit.

**NOW:** verify candidate exact head and main; fix same PR if needed; obtain actual print/device evidence and reconcile release scope; then continue other authorized Free improvements where independent gates allow. No quota; older NOW statements historical.

**1 December 2026 — FREE-SHEET-01 sixth-route integration candidate:** #158 merged at `961ff99150dd38ba129dc5d5824a9beb49559e25`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46615142716) and [main full CI](https://github.com/Rofikali/imgengine/actions/runs/46617584799) passed. Component/settings parser accepted in tested scope. Candidate `/photo-sheet` page connects FreePhotoSheetEditor; adds SEO description matching visible intro, existing tool registry/navigation, normal-home link, related tool links, six-tool copy and explicit static/prerender and payload allowlists. Candidate evidence/archive test inventories updated; no broad route exception or CSP relaxation. Browser matrix expands existing route, privacy, related-link and CSP assertions; adds two local-sheet tests (real worker PNG pixel/white-margin readback, download, axe, settings invalidation, request privacy and mocked pending worker cancellation/URL cleanup). Expected locked isolated shard count 67 (61 + four route-generated tests + two explicit tests), synchronized runner and node checks; actual Playwright discovery and execution NOT RUN in connector session. Normal/static builds, artifact validation, exact-head CI, all four browser profiles, worker capability and full main verification required. If a browser cannot execute the worker, fail closed and resolve compatibility, not skip coverage. Existing five tools preserved. Current release plan and evidence are historical five-tool scope; this six-tool development candidate is not frozen, approved or deployed; reconcile release scope and regenerate detached exact-source evidence only at independent F5 gate. Physical print density, measured memory, manual OS/AT and legal/hosting/owner approval remain open. No dependency, native/API, backend, paid infrastructure or Pro change. No release/deploy/spend. Rollback as a unit.

**NOW:** verify candidate exact-head and main; fix any browser/static contract failures on same PR; then pursue physical print/PNG density and measured acceptance. Free-only; no numerical PR quota; older NOW statements historical.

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

**1 December 2026 — binding owner amendment: completion-based delivery.** The former five-PR ceiling and mandatory five-step continuation cycle are revoked for all IMGENGINE features, jobs and milestones. No numerical PR-attempt quota, cap, exhaustion rule or forced feature switch. Continue the same stable feature across as many justified PRs and manual `go ahead` turns as needed until its agreed acceptance criteria pass. Fix an existing open PR first; retain one active integration PR, exact-head tests, review, post-merge evidence and rollback. Open a follow-up PR only for a genuine independently reviewable increment or necessary correction; do not create artificial PRs. Record PR history and actual remaining gaps, not a count-to-limit or percentage of PRs. A feature is DONE only on evidence, not a number of merges. If genuinely blocked by authorization, safety, environment or dependency, record the specific blocker and resume the same feature when resolved; do not bypass gates or retry indefinitely without new evidence. Preserve scoped CI, privacy, security, finite test/compute/resource limits, owner release/spend authority and Free-first direction. Historical dated checkpoints below are evidence only; all old PR ceilings, exhaustion directions and mandatory five-step procedures in them are non-operative. See the [completion-based continuation policy](docs/IMGENGINE_FIVE_STEP_CONTINUATION_POLICY.md)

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

**Professional structure rule:** use ownership and dependency direction, not folder count. Existing Nuxt `pages/` are route discovery; `free-static/{config,site,pages}` owns Free-only content and shell; `components/free` owns shared editor presentation; `utils/local-*`, `composables/useLocal*`, `workers/local-*` own browser-local operation and resource lifetime. Shared app/CSS and editor modules used outside Free retain normal frontend verification; `server/api`, server-render components and API client remain separate. Keep `infra/docker-compose.free-frontend-dev.yml` / `Dockerfile.free-frontend-dev` and pinned browser harness. See [F6 shared UI HLD/LLD](docs/engineering/F6_SHARED_UI_HLD_LLD.md).

**Remote-write clarification:** Owner authorized GitHub branches, source/docs updates and existing CI. This supersedes the local-only restriction for authorized repository work, not protected-main, merge/release/security controls or deployment/spending approval. `go ahead` remains a manual continuation command.

**30 November 2026 — F6-01A / PR #137 scope repair (4/5):** Owner explicitly authorized GitHub source/docs/CI work and requires isolated Free-static verification. Prior candidate `3ec42ea06c9ba9ee468708bcec9476d5aed048fd` retained in branch history; full CI [46422536353](https://github.com/Rofikali/imgengine/actions/runs/46422536353) selected `shared-policy-unknown-or-high-risk`, and unrelated Rust/Docker jobs failed downloading Ubuntu apt indexes. This same PR now contains only the already-allowlisted static browser spec and planning docs; five-token implementation, new standalone HLD and machine ledger changes are deferred, not merged or discarded. Record attempt #137 (fourth) in this manual checkpoint; machine ledger needs later reconciliation. Exact-head CI NOT RUN at preparation. F5 disposition remains open; no release/deploy.

Use existing `infra/docker-compose.free-frontend-dev.yml` and `infra/Dockerfile.free-frontend-dev` with service `free-frontend`, `--no-deps`; Ubuntu 24.04 Node/Corepack only, separate pinned Playwright browser image. Preserve frozen install, Nuxt prepare/typecheck, local units, security/license audit, static build/verification, publication preflight, full four-profile static matrix and three always-on CI jobs. No native, Rust, SaaS/P7, P8 or unrelated Docker execution for approved isolated Free changes.

Apply DRY, KISS, YAGNI, SOLID as appropriate, composition, HLD/LLD/ADR, DSA, explicit ownership, secure-by-default fail-closed validation and risk-proportional L1–L7/CISSP/CCIE/Linux-SRE/CA-MBA-management review. Preserve current five-tool release and independent privacy boundaries.

F6 consolidated verification uses the checked-out workflow files for release fixtures. Run Nuxt prepare before Vitest when starting with a fresh Linux source volume.

The Free header scopes its native disclosure state to the current page path.

F6-03A cross-editor links use the typed tool paths and the shared link color token.

Free header disclosures share the native HTML group name. Check switching directly from one open menu to the other during narrow viewport verification.

F6-07 route reflow checks run after the configured profile’s baseline sample.

F6-05 route measurements belong in the browser harness. Keep the compression settings in the detached asset inventory.

F6-04A uses each tool’s visible guide for its prerendered description. Check the original HTML response during consolidated verification.

F6-03B keeps shared editor announcements presentational. Tool composables supply the message and error strings.

F6-02E local checkpoint. Publication checks follow the modular notice paths. Candidate evidence and browser fixtures cover eleven routes and 61 cases per profile. Runtime verification is pending the consolidated F6 run.

**Remote-write boundary (owner directive, 29 November 2026):** Commit future work locally only. Do not push branches, create/update PRs, merge, deploy, tag, alter provider settings or spend without a new explicit owner instruction. Existing pushed branch `docs/free-docker-postmerge-134` may be inspected read-only.

**Local browser checkpoint (28 November 2026):** Docker Desktop Linux, Ubuntu 24.04.5, Node v24.22.3, pnpm 10.34.9 and the exact CI-pinned Playwright digest `sha256:6446946a...` are verified. Frozen install and a 49-file static verifier passed in that image. The complete desktop-Chromium matrix is **FAIL / not release evidence**: order-sensitive five-second source-selection timeouts occur after earlier tests, while the same EXIF and Canvas cases pass in isolation. Do not weaken tests or infer a product regression; retain the merged-main CI pass at `69aad3a` and diagnose the local Docker Desktop execution separately.

**F5 live reconciliation (28 November 2026):** The owner-reported Workers endpoint is reachable with the intended routes, true 404 and strict static headers, but it is not yet bound to an exact source/artifact or verified Cloudflare account settings. [Evidence and remaining gates](docs/releases/free/v1.0.0/F5_LIVE_RECON_2026-11-28.md). Treat the online endpoint as deployment evidence only; it does not waive browser/privacy, provenance, legal, billing, approval or noindex-review gates.

**F6 local browser runner (28 November 2026):** On this Windows host, copy only `imgengine-saas/frontend` (excluding dependencies/generated output) to a disposable Docker-managed Linux volume before Playwright execution. With the CI image, Node/pnpm, `--network none` and `/dev/shm` unchanged, that runner passed 55/55 desktop-Chromium static tests; do not credit Windows bind-mount results when they exhibit the known timeout.

**F6-02B checkpoint (29 November 2026):** The typed Products disclosure is locally verified in all four browser profiles. It links only Free and labels Pro/Studio as planned non-links; Escape restores focus to the disclosure that was closed. Commit `95bd596` is pushed to `docs/free-docker-postmerge-134`; it has no PR, remote CI or deployment yet.

**F6 shared-UI architecture (29 November 2026):** Follow the [incremental HLD/LLD](docs/engineering/F6_SHARED_UI_HLD_LLD.md): shared shell components consume immutable typed configuration; tool workflows and processing remain separate. Do not perform a speculative bulk folder rewrite, Nuxt Layer or package extraction without a second real consumer and compatibility evidence.

**F6-02C local checkpoint (29 November 2026):** Shared Footer is `READY_FOR_REVIEW` locally. The typed tool/product configuration and real legal/license links passed units, typecheck, audit, static verification and all 220 four-browser cases. It is not pushed, merged or deployed.

**F6-02D local checkpoint (29 November 2026):** The Free landing page now adds concise, truthful browser-local guidance without a new route, package, request, account flow or product claim. It passed 115 units, typecheck, zero-advisory audit, a 49-file static verifier and 220 pinned four-browser cases from the Linux-volume runner. It is local only.

**F6 modular batch (29 November 2026):** F6-02E and F6-03A are being implemented as one local-only batch: static About/Contact routes plus `config`/`site`/`pages` ownership folders and the five-consumer `FreeToolLinks` component. The owner directed that final dependency, browser and aggregate verification wait until the eligible batch is complete. Treat this batch as **UNVERIFIED**; no release, push, PR, merge or deployment is authorized.

Use the [merged-main route baseline](docs/IMGENGINE_FRONTEND_F6_BASELINE_AND_TOKENS.md) for F6-00 comparisons at `69aad3a`.

PR #134 merged on `main` at `69aad3a`. Use the dedicated Free Compose service for browser-local frontend work. See [current verification](next.md).

**FREE-FRONTEND-DOCKER-LOCAL-01 — COMPLETED / NOT INTEGRATED (27 November 2026):** At current `main` `99ca654`, PR #133 and its main-push CI are complete. The local branch implements a one-service Ubuntu 24.04 Free frontend environment; it preserves P7 and uses the CI-pinned Playwright image separately for browser checks. Local units/typecheck/audit/static output passed; the local browser image remains unavailable. The compiled-candidate checker is not release authorization; F5 owner/legal/hosting/provenance gates remain blocked. No backend startup, push, deployment, release, spend, or provider action occurred. See [proposal](docs/engineering/FREE_FRONTEND_LOCAL_DOCKER_PROPOSAL.md).

**Current checkpoint — 27 November 2026, F6-00 synthetic route baseline:** #132 merged as `bbb99511867bccc579dad21d2f40e72307603b1b`, [PR CI 45979999252](https://github.com/Rofikali/imgengine/actions/runs/45979999252) passed; #131 merged-main CI 45979597557 passed. #132 merged-main CI 45991316023 still running at inspection. CI-EFF-01 five opened attempts #128–#132 exhausted; no sixth CI-EFF PR. Independent F6-00 baseline change adds synthetic browser navigation/asset/layout measurements to the nine existing static-route tests (no new test or shard, no production code). The expected trusted selection is two frontend jobs and three always-on jobs, seven skipped; actual selection and measurement NOT RUN at preparation. Record exact source/run, all profiles and results; do not claim field CWV, CDN transfer, mobile memory, performance gains or release. Owner-reported live Workers URL inaccessible again; F5 hosting/provenance/cost/legal evidence remains open. No shell migration or Products dropdown until prerequisite disposition. Existing five Free tools and nine routes unchanged. #131 included F6-00 baseline docs (conservatively fourth attempt); this independent F6-00 candidate is the fifth at most once PR assigned. Reconcile numeric ledger at next eligible broader checkpoint; do not edit its non-allowlisted path to trigger unrelated CI on this isolated change. No new service, dependency, paid feature or C/Rust/Wasm work.


**Candidate safety refinement:** use a unique main-push concurrency group per SHA (GitHub can cancel pending runs even with cancel-in-progress disabled); require prior main to equal the new head's first parent so the selected range matches the existing diff guard. Multi-commit pushes stay full. Zero previous SHA uses current checkout and full fallback. No local/CI tests executed for this candidate.

**Current checkpoint — 27 November:** #131 merged as `cc4041e6e1738b7a0e1bf2271ec597996a4baa07`; [PR CI 45977976019](https://github.com/Rofikali/imgengine/actions/runs/45977976019) succeeded; [main CI 45979597557](https://github.com/Rofikali/imgengine/actions/runs/45979597557) running at inspection. Owner-approved detached portfolio documentation cafbc734 is integrated into this development candidate against the identical merged tree. CI-EFF-01 / GOV-FREE-SCOPE-01 candidate: exact reviewed local-tool source/test and shared frontend paths can select both Nuxt jobs; only existing isolated static presentation and static-specific spec opt into Free-static mode. Protected ordinary main pushes use previous main as trusted selector/gate checkout, verify exact base/head and fast-forward ancestry, and select only known frontend/planning paths; unknown/native/policy/mixed/deleted/renamed/invalid changes and merge queue remain full. Main runs no longer cancel earlier main runs, preventing loss of prior required coverage. Policy rollout itself requires full CI under old trusted base. New candidate fixtures and actual eligible PR/main runs NOT RUN; no claimed savings. Free release remains independently gated. F5 live evidence and F6 baseline outstanding; no paid product, deploy, C/Rust/Wasm or cost change.


**Owner-approved architecture direction — 27 November 2026:** One protected `main`, short-lived product-scoped feature branches, five product families with independently versioned, tested and released artifacts. Free remains the only active product; reuse visual UI without implementing paid logic. No permanent per-product branches, bulk directory moves, new toolchains, public paid source, new services or spending. This decision approves architecture direction and documentation, not releases or new product implementation. #130 merged `92703496208572f1ff07ec1cedb065bcf9b5b8af`, [main CI passed](https://github.com/Rofikali/imgengine/actions/runs/45976692568). #131 exact head `8818d6fa2258a3f4acfb066050535a7e008eb07d` has policy and frontend verification PASS, browser quality running at inspection ([run](https://github.com/Rofikali/imgengine/actions/runs/45977976019)). Preserve active CI; this documentation candidate is staged as an unreferenced commit for later integration, not pushed to the active branch or main. Candidate tests NOT RUN. See [approved portfolio direction](docs/ADR_PORTFOLIO_FIVE_PRODUCT_RELEASE_STRATEGY_2026-11-19.md).


**Owner directive — 27 November 2026, Free-only execution (supersedes older broad development-test instructions):** All agents and engineers working on IMGENGINE Free must install, build, run and test only its browser-local Nuxt/Vue/TypeScript/JavaScript/HTML/CSS/Canvas/Worker dependencies and frontend verification. Do not run C/C17, ABI, Rust/FFI, WASM, native sanitizers/fuzz, SaaS backend, Pro/Studio processing, database or unrelated infrastructure for ordinary isolated Free development. Reusable Free/Pro/Studio visual UI is permitted; paid/runtime logic is not. Keep required policy/doc-sync/aggregate checks, frontend security/license audit, static build/allowlist/CSP/no-upload/privacy, typecheck, applicable units and browser/accessibility coverage. Shared runtime/API/native/dependency/security/CI policy changes and ambiguous diffs require impact assessment and applicable broader gates; no bypass or false PASS. Current merged selector recognizes only three exact modified Free presentation paths; main push and merge queue still force full CI, and PR #131 selected full because test configuration/scripts and engineering policy docs are not approved narrow paths. This is a known mismatch, not a claim of implemented wider selection. After repairing and integrating #131, next bounded CI task is to extend exact verified Free-only scope to isolated new UI, tests, CSS and local browser tools, and design trusted previous-main diff classification for ordinary Free-only main pushes, with conservative full fallback and independent exact-artifact Free release verification. No policy rollout before tests and owner review; no production deployment, spending or weakening required checks.

**PR #131 correction:** Exact previous head `07c6d76df515e1fa2b7ee7419d84fd5b823611b1`, [policy job 140432993303](https://github.com/Rofikali/imgengine/actions/runs/45977554584/job/140432993303): 121/121 policy tests and doc-sync passed; git diff --check failed for trailing whitespace on line 7 of the F6 shared UI roadmap and acceptance matrix. Remove those trailing spaces, record this owner scope clarification in the same PR, retain all other candidate changes. New head CI NOT RUN at preparation; no new feature PR or branch. Main #130 post-merge CI was in progress at inspection. Parallel experiment unverified.

**CI-EFF-01 opt-in parallel browser experiment — 27 November 2026:** Candidate prepared on existing `codex/free-frontend-f6-batch`; main #130 post-merge CI 45976692568 still running at inspection. Static Firefox (55 shards) uses loopback port 3101; Chromium desktop/mobile and WebKit (55 shards) use 3100. All 112 invocations retained, with one-test Firefox/WebKit process isolation, separate result directories and lane logs, strict same-origin/no-upload assertions bound to explicitly validated test origin. Default serial launcher remains required and unchanged in behavior; experiment only via `node scripts/run-free-static-browser-parallel-experiment.mjs` inside approved Ubuntu 24.04 Playwright Docker after audited static build, no CI workflow switch. Fixture command `node --test scripts/run-free-static-browser-parallel-experiment.node-test.mjs`; fixture, typecheck, browsers and measured savings NOT RUN. Compare serial vs parallel elapsed/runner resource and failure coverage on same SHA/artifact; reject if any privacy, correctness, flaky, cleanup or output isolation regression. No extra PR attempt yet; five-PR ceiling unchanged. F5 live URL retrieval failed again; no live or release assertion. F6 shell and Products dropdown remain gated. No new dependencies, paid service, native/Rust or deployment changes.


**Current checkpoint — 27 November 2026 (supersedes dated status below):** #130 merged as `92703496208572f1ff07ec1cedb065bcf9b5b8af`; exact PR head `a5908eca8a8d14806a8754791a3cd77ea42dfefa` passed 12/12 in [CI 45974115518](https://github.com/Rofikali/imgengine/actions/runs/45974115518). Head-to-merge comparison has no changed files; [main CI 45976692568](https://github.com/Rofikali/imgengine/actions/runs/45976692568) was still running at inspection. Isolated Free-only execution remains unproven by an eligible later PR. #128/#129 already merged; do not reopen them. F5 live retrieval failed again; no live TLS/headers, artifact provenance, account costs or release approval verified. F6-00 bundle evidence is partial; shell migration remains gated. The owner's approved Products disclosure / shared Free-Pro-Studio UI requirement is staged as F6-02B and UI-PLATFORM-01, not a paid feature. Preserve the five Free tools and scope; no new PR until a coherent eligible integration batch. Domain, finance and monetization remain deferred.


**Owner directive — 27 November, Free frontend only / serial integration:** `go ahead` is the only continuation shortcut; next.md remains the live board. Resolve/verify the one active PR and obtain required owner merge before advancing; continue each stable feature until verified acceptance; repair the existing PR first. #128 merged 4d25bf5; #129 merged 74b4eed (12/12 CI run 45971678620); #130 is the sole active F6 integration, reconciled with repaired main. Do not modify/test unrelated Pro, Studio, C17, ABI, Rust, FFI, database or infra during Free-only work. Candidate selector restricts Free-only submode to three existing Free presentation paths plus known docs; shared/unknown/security/config/dependency changes retain broader gates. Preserve Free static build, full browser matrix, privacy/CSP/404, security/license, relevant units and shared TS compile checks. Main/merge queue/full release verification and owner approvals unchanged. See [Free scope policy](docs/IMGENGINE_FREE_FRONTEND_TEST_SCOPE.md) and [five-step policy](docs/IMGENGINE_FIVE_STEP_CONTINUATION_POLICY.md). Candidate NOT RUN; no deployment. Domain, finance and monetization deferred.

**27 November — resume-first correction, F6-00 / PR #129:** #128 exact head 95b85f0 passed 12/12 ([run 45969914525](https://github.com/Rofikali/imgengine/actions/runs/45969914525)); owner merge pending. #129 head 919fbef failed the measurement step ([job 140410107345](https://github.com/Rofikali/imgengine/actions/runs/45970668283/job/140410107345)): Git dubious ownership in Playwright container, then missing exact source SHA. Repair on existing #129 branch only: command-local trust for the exact GitHub checkout directory, separately check the obtained HEAD equals GITHUB_SHA before measuring. No wildcard/global trust or skipped tests. Candidate fix NOT RUN; CI must verify it. **Serial integration rule:** one active integration milestone/PR; resolve and verify its failures, then obtain required owner merge and reconcile dependent work before advancing. No new feature/branch/PR merely because CI is slow. Existing #130 is held until #128 and #129 are integrated; it must incorporate #129 repair and be retested. Five-PR ceiling is not a target; same-PR fixes consume no extra slot. Keep security and release gates; domain/commercial work deferred.

**F6-00 — CI evidence wiring candidate (27 November):** Add measurement fixture execution to the existing Nuxt verification job and retain a detached JSON asset inventory from the already-built, audited Free static distribution in the existing browser job. No new build, dependency, browser matrix or job; no timing or measured bundle-size claim yet. PR #128 exact head 95b85f0 remains untouched during its [integration run](https://github.com/Rofikali/imgengine/actions/runs/45969914525). New dependent branch changes are NOT RUN, NOT MERGED. See [baseline and measurement procedure](docs/IMGENGINE_FRONTEND_F6_BASELINE_AND_TOKENS.md). F5 release reconciliation, existing gates and owner approvals remain binding.

**F6-00 measurement preparation — 27 November:** PR #127 merged as cfb7886; PR #128 head 95b85f0 is under integration CI ([run 45969914525](https://github.com/Rofikali/imgengine/actions/runs/45969914525)). Prepare a dependent, non-PR development branch with read-only compiled asset sizing and fixtures; do not disturb active CI. No dependencies or workflow changes. Tests and actual artifact measurements NOT RUN. See [baseline and tokens](docs/IMGENGINE_FRONTEND_F6_BASELINE_AND_TOKENS.md). F5 live host retrieval returned DisabledError; release/hosting verification and owner approvals remain open. No further shell/layout migration until F5 disposition and required baseline.

**F6-00 / F6-01A — 27 November, development candidate:** PR #127 head 9937aee passed all 12 jobs ([run 45967764812](https://github.com/Rofikali/imgengine/actions/runs/45967764812)); owner merge pending. Source-only baseline and first seven shared palette/font tokens prepared on separate batched development branch; static CSS value round-trip checked, browser/build tests NOT RUN for this candidate. See [baseline and tokens](docs/IMGENGINE_FRONTEND_F6_BASELINE_AND_TOKENS.md). F5 live reconciliation remains open (live URL retrieval unavailable); do not deploy or claim release. Preserve all routes, HTML, privacy, CSP, runtime and processing behavior. Full candidate CI and baseline runtime metrics outstanding; no new dependencies or spending.

**CI-EFF-01 — development batching and trusted scope refinement (27 November, IMPLEMENTED on development branch; NOT VERIFIED):** Owner requested faster iterations. Batch bounded commits on a non-main branch with no open PR, then open/update one integration PR at a meaningful checkpoint; do not use `[skip ci]`, force-push main, disable required checks, or treat untested work as complete. Proposed exact-path selector classifies ordinary agent/status and named planning Markdown as docs-only, and four known frontend shell/tool-registry paths as frontend-only. Always-on policy/doc-sync and aggregate checks remain; native, unknown, CI, release/security, dependency, infrastructure, deletions/renames and malformed diffs retain fail-closed full scope. Main push and merge queue remain full; exact release candidate full verification and owner approvals remain mandatory. Trusted-base selector means this policy change itself runs full CI and becomes effective only after reviewed merge. Measure real job elapsed time and runner cost, not assumed speedup. See [CI efficiency work package](docs/engineering/CI_EFFICIENCY_DEVELOPMENT_BATCHING.md).

**Owner priority override — 27 November:** Execute original phases 1 → 2 → 3 → 5 → 8 first (live safety reconciliation, shared frontend, website/editor UX, hostname-independent performance/SEO/accessibility, and reusable Free/Pro/Studio UI foundation). Move original phases 4 → 6 → 7 to the bottom (custom domain, finance/marketing, monetization). Domain ownership is not confirmed; use the existing hostname for approved development/verification. Do not select DOM, commercial FIN/MKT or MON work on ordinary `go ahead` (sole manual continuation keyword) until the owner reopens it. Hostname-dependent canonical/sitemap/redirect/Search Console work waits for the permanent hostname. Existing F5 security, billing safety, approvals and cost controls still apply; no paid product implementation or speculative package extraction is implied by shared UI work.

**27 November owner direction — future frontend/domain/commercial milestones:** Follow the [F6 shared UI/domain/monetization roadmap](docs/IMGENGINE_F6_SHARED_UI_DOMAIN_MONETIZATION_ROADMAP.md) with the existing seven-level engineering, CISSP, CCIE, Linux/SRE, CA, MBA and management review. One lightweight shared UI for Free/Pro/Studio; native CSS and minimal JS; separate product/security boundaries. Owner commands `go ahead` (sole manual continuation keyword): re-read live board, main and PR/CI; repair relevant unfinished work first, then next approved unblocked milestone. Do not bypass owner-only merge, spend, domain, deploy, ads, analytics or release decisions. First reconcile the owner-reported live Workers URL with F5 evidence; no release claim from a URL alone.

Free navigation and homepage implemented for review. All nine Free routes share a labelled header with Home, desktop tool links and a native mobile Tools disclosure. Keyboard checks cover Enter, Tab, Escape and focus restoration. The homepage presents five descriptive cards. Canonical URLs and the sitemap await the permanent public hostname decision.

Free v1.0.0 uses the owner-adopted solo assessment for the five browser-local tools. Build with pnpm run build:free-static from imgengine-saas/frontend in Ubuntu 24.04, then run pnpm run verify:free-publication-ready on that build. Upload only .output/public after separate exact-artifact deployment authorization. The compiled-output gate checks notices, headers/CSP, static boundaries, secret patterns and the reviewed client license report against the installed production inventory.

26 November 2026. The owner selected operator self-assessment for the proposed static Free release. The governance implementation and completed assessment are pending review. See the [compliance register](docs/releases/free/v1.0.0/owner-compliance-register.md).

See the [26 November owner decision](docs/releases/free/v1.0.0/evidence-matrix.md) for the mailbox retention proposal and previously supplied Cloudflare billing evidence.

The #121 merge includes the static-mode launcher repair. Use the [release matrix](docs/releases/free/v1.0.0/evidence-matrix.md) to identify which source produced each candidate and whether its tar was retained.

When verifying a release candidate, check both the required browser job and the manual preflight for the exact source. The static matrix launcher selects the Free homepage contract for every caller.


For notice changes, record the PR revision and browser job before transferring CI evidence to the release dossier.

**Start here every session.** Every agent and engineer, including anyone returning after a handoff or a long absence, must follow the [Docker bootstrap](docs/IMGENGINE_DOCKER_ONLY_DEVELOPMENT_POLICY.md) before downloading project tools or dependencies, building, or testing. Use local Git to find the checked-out revision's Docker configuration. Verify Docker Desktop's Linux engine and the selected Ubuntu 24.04 runtime. If either check fails, stop runtime work and record the blocker.

When the required Ubuntu image cannot be acquired locally, publish the review branch and use required PR CI. Record the PR, commit, job and relevant step outcome in `next.md` and the engineering activity log. Follow the [CI evidence procedure](docs/CI_FIRST_MINIMAL_AI_CONTEXT_POLICY.md).

**Hosting decision — 23 November 2026.** Cloudflare Pages is primary. Netlify is deferred. The release manifest and privacy draft already name Cloudflare. Workers Free subscription settings were verified by the owner on 23 November. Account inventory and RUM site count are verified. Billable Usage and production evidence remain pending. See the [consolidated matrix](docs/releases/free/v1.0.0/evidence-matrix.md). Use the [read-only evidence worksheet](docs/releases/free/v1.0.0/CLOUDFLARE_LAUNCH_GATE_AND_SMOKE_TEST.md). PR #115 records a proposal. Governance, artifact and deployment approvals remain separate and publication is BLOCKED.

**23 November 2026 — governance proposal prepared, publication BLOCKED.** The [owner compliance register](docs/releases/free/v1.0.0/owner-compliance-register.md) records source evidence, legal uncertainties, synthetic Gmail decisions and account checks awaiting verification. Independent legal review remains required pending a separate governance decision.

**Free browser bundle licenses (22 November 2026).** Vite emits client dependency licenses to _nuxt/third-party-licenses.txt and Terms links to them. The local review matched all 16 MIT-labelled package versions to the production inventory. Independent notice and artifact approval remain pending.

**Free notices — IMPLEMENTED for independent review.** The three draft pages share operator and pending-date metadata. The 12-month support retention proposal requires a manual rehearsal and operator approval. Three local notice/guard tests passed. See the [operator review packet](docs/releases/free/v1.0.0/operator-review.md) for Gmail handling, Indian commencement dates and Cloudflare verification.

**Convert picker VERIFIED and candidate review (22 November 2026).** [PR #111](https://github.com/Rofikali/imgengine/pull/111) passed all 12 jobs at 9242d51 and [merged-main CI](https://github.com/Rofikali/imgengine/actions/runs/44990709168) passed at 27ee446. The review build contains 47 static files. The detached candidate tar SHA-256 is 2fb4da2bf5c5dd18b9e70675024db1d277f33ace1d3498d2fd5edf8b2beb618b. The local production dependency inventory covers 511 package versions. Final artifact freeze, shipped-license review, approved notices and hosting gates remain open.


**Free launch notices — IMPLEMENTED, publication BLOCKED (22 November 2026).** Rofik Ali approved the operator identity, Gmail contact and intended date on the three Free notices. Before freezing the artifact, confirm actual mailbox and host retention, obtain independent legal review, and update all notice dates and their test to the publication date if it changes. The publication guard still applies.

**Firefox static privacy verification — COMPLETED (2026-11-21).** All 12 jobs passed on merged main `aa5b834f97e7e000ee86aaa17b127e66f979f1d4`, including the Nuxt browser matrix and required verification gate. Free v1.0.0 remains blocked. [post-merge CI](https://github.com/Rofikali/imgengine/actions/runs/44914244032)

> **2026-11-21 milestone checkpoint.** F5-SUPPLY-05 landed in [PR #97](https://github.com/Rofikali/imgengine/pull/97). The frontend lockfile at main revision `70d6e610635e63795db2a3fb9f7b01b594483f06` matches the merge revision `c1141f1`. [Main CI](https://github.com/Rofikali/imgengine/actions/runs/44909116504) failed the Nuxt browser matrix and its required verification gate. Free v1.0.0 remains blocked.

> **MANDATORY — DOCS ARE WRITTEN BY THE ENGINEER, NOT BY A PR BOT (2026-11-21).** From the **start** of every substantive task, Codex/any software engineer must record `IN_PROGRESS` with actual changed paths in [next.md](next.md) and [engineering activity log](docs/engineering/live-status.md); update these while working; record truthful `BLOCKED`, `IMPLEMENTED`, `VERIFIED` and `COMPLETED` when evidence warrants. Before a task checkpoint or handoff, the **same agent directly updates** `AGENTS.md`, `next.md`, `README.md`, `skills.md` and affected contracts as part of the implementation. **No GitHub PR event, merged state, scheduled status generator or separate docs PR can do this for the engineer.** PRs are only optional transport/review; a read-only CI guard can check missing docs, not write them. [Binding procedure](docs/engineering/DOCUMENTATION_SYNC_CONTRACT.md).
>
> **Actual DOCSYNC-ACTIVITY-01 task (2026-11-21):** `COMPLETED` — the PR/scheduled status generator and generated `next.md` region were retired in #106. Exact `main` source `ad8b4a0a3ca5db71af86702b02cec2c8c8acaf92` passed all selected CI checks, including browser quality and the CI verification gate, in [run 44906583851](https://github.com/Rofikali/imgengine/actions/runs/44906583851). Stale bot PR #107 was closed unmerged. No runtime feature/release is claimed; Free v1.0.0 remains `NOT_RELEASED`.

> **ARCHIVED CHECKPOINTS BELOW:** Dated notes describe previous work and may mention PR-derived milestone status. They are historical evidence, **not operating instructions**. This agent-owned activity protocol overrides any contradictory PR/scheduled-bot guidance below.

> **BINDING FOUR-FILE DOCSYNC (2026-11-21):** Every substantive agent/engineer PR must modify root `AGENTS.md`, `next.md` (human-maintained section only), `README.md`, `skills.md` in one reviewed change. CI enforces path presence; reviewers check semantic truth. Only the generated milestone-status snapshot is exempt. Follow [the exact policy, seven-level + CISSP/CCIE/Linux-SRE/CA-MBA lenses and recovery runbook](docs/engineering/DOCUMENTATION_SYNC_CONTRACT.md). GitHub Actions was blocked from creating a status PR on 2026-11-21; no bot may bypass review or push to main.
>
> **Documentation synchronization and actual GitHub checkpoint (2026-11-21):** `main` [`ad8b4a0d`](https://github.com/Rofikali/imgengine/commit/ad8b4a0a3ca5db71af86702b02cec2c8c8acaf92) contains #105 (preflight build-order repair) and #106 (agent-owned documentation governance). Its [exact-main CI run 44906583851](https://github.com/Rofikali/imgengine/actions/runs/44906583851) passed all selected checks, including browser quality and the CI verification gate. The obsolete bot proposal [PR #107](https://github.com/Rofikali/imgengine/pull/107) was closed unmerged; it must not be revived. **Free v1.0.0 remains NOT RELEASED**, with independent legal, supply-chain/frozen-artifact, hosting and owner approval outstanding. All future material changes must use the [mandatory four-file documentation policy](docs/engineering/DOCUMENTATION_SYNC_CONTRACT.md) and CI gate; no automatic release or merge is authorized.

> **CURRENT F5-DOCSYNC GOVERNANCE (2026-11-21):** [PR #91](https://github.com/Rofikali/imgengine/pull/91) **MERGED** the PR-status generator. [Scheduled run 44840635463](https://github.com/Rofikali/imgengine/actions/runs/44840635463) succeeded, but [initial PR creation 44780901126](https://github.com/Rofikali/imgengine/actions/runs/44780901126) was explicitly denied by GitHub Actions workflow permissions. [Status PR #92](https://github.com/Rofikali/imgengine/pull/92) was manually opened from the bot branch; F5-DOCSYNC-02 proposes fail-closed retry repair. Agents register only truthful milestone IDs, PR numbers and dependencies; generated NOW/NEXT/WORKING/COMPLETED content is owner-reviewed. Neither automation nor a merge of docs releases Free v1.0.0, changes security/CI policy, authorizes hosting/spending or replaces human-reviewed AGENTS/skills/architecture contracts. [Operating runbook](docs/engineering/MILESTONE_AUTOMATION.md).

> **F5-SUPPLY-05 CURRENT RELEASE HANDOFF (2026-11-20):** [#89](https://github.com/Rofikali/imgengine/pull/89) merged as `6c9e5ff7846d6d4e3b4ec63d62b19ac0d3af3008` with [post-merge main CI SUCCESS](https://github.com/Rofikali/imgengine/actions/runs/44771824270); its release-only zero-moderate audit is an **enforcement check, not remediation**. The next bounded implementation is [permanent transitive dependency remediation](docs/releases/free/v1.0.0/dependency-remediation-handoff.md) using a package-manager-generated lockfile in Ubuntu 24.04 Docker. Following a merge, reconcile actual merge SHA and affected status docs; do not rewrite unrelated durable agent rules. No security waiver, silent test skip, production deploy, spending or release tag. [Live next.md](next.md) overrides dated snapshots below.

> **F5-HOST-HDR-01 MERGED (#85, 2026-11-20) — Cloudflare Pages static security headers:** Preserve full C17/Rust/Nuxt sources and CI. Generate/verify only `.output/public/_headers` for Free-only output, hash executable inline Nuxt scripts and prohibit Functions/Workers/Nitro, broad script `unsafe-inline` or `unsafe-eval`. [12/12 PR-head CI](https://github.com/Rofikali/imgengine/actions/runs/44722531833) passed; local Playwright header simulation is **not** live Cloudflare, TLS, rollback or owner consent. The publication guard remains intentionally BLOCKED for three PRE-LAUNCH DRAFT notices. Current moderate production audit items, the withdrawn picomatch/legacy exception, and operator/legal/privacy/support approval remain separate review gates. [Free dossier](docs/releases/free/v1.0.0/README.md).

> **F5-TRUST-01 (2026-11-20) — public notices are draft-only and release-blocked:** Maintain the approved source/release distinction: F5-STATIC-01 #83 is merged but Free is NOT RELEASED. [Free evidence matrix](docs/releases/free/v1.0.0/evidence-matrix.md) owns outstanding legal/operational/security risk. Visible draft-only /privacy, /terms and /support pages are allowed in review builds, but `verify:free-publication-ready` must fail until real owner/private contact/effective notices, current production dependency audit and separate post-freeze approval are verified. Never create a Cloudflare project or deploy on a general `go ahead`.

> **RELEASE-DOCS-01 — versioned evidence, independent deployment consent (2026-11-20):** [Shared release governance](docs/releases/README.md) and [Free v1.0.0 dossier](docs/releases/free/v1.0.0/README.md) establish the static-only target with evidence/rollback/owner gate. The **complete C17/Rust/Nuxt repository remains intact**; only independently verified `.output/public` browser assets may be eligible for a **separately approved** Cloudflare Direct Upload. Never confuse a docs PR, green feature CI or `go ahead` with authorization to create a public Pages deployment, tag, change security/billing, or expose server image APIs. The production artifact, security exceptions and actual run IDs require fresh exact-SHA verification; next implementation is F5-STATIC-01 after this documentation PR is reviewed.

> **CI-SCOPE-02 SELECTIVE CI — REVIEW CANDIDATE (2026-11-19):** [Canonical change-scoped verification and fail-closed gate](docs/CI_SCOPE_02_SELECTION_GATE.md): ordinary frontend-only PRs select Nuxt + real Chromium desktop/mobile, Firefox and WebKit browser CI, without unrelated native fuzz/sanitizer jobs; backend/FFI/ABI, shared policy, CI, infra, lockfiles, unknown, malformed or renamed/deleted files conservatively select the full nine. Every `main` push and merge queue remains full. The **always-on `CI verification gate`** must verify each selected job actually passed, not merely that skipped checks display green. Until new CI PR exact-head verification and main branch's required status rules are approved, this is **not a release/security waiver**. Existing Docker-only and milestone documentation/go-ahead rules remain binding.

> **MILESTONE DOCUMENTATION CHECKPOINT (2026-11-19):** After each bounded milestone reaches focused PASS or CI green, reconcile its **exact tested SHA** and state in [next.md](next.md) and review affected root/scoped AGENTS, `skills.md`, README/docs index, contract/HLD/LLD/ADR, CI/security/privacy, Linux/ops, finance/CA/MBA/management docs **only when relevant facts changed**. Follow the [canonical milestone transaction](docs/AGENT_MILESTONE_CONTINUATION_RUNBOOK.md) and [PR checklist](.github/pull_request_template.md); explain N/A rather than rewriting all docs. CI PASS means `READY_FOR_REVIEW`, **not MERGED or RELEASED**. After owner merge, the next separately authorized PR updates actual merge SHA and next READY task. Keep short model context, full required CI and no automatic push/merge/deploy/spending.

> **NEW SESSION / DOCKER-ONLY BOOTSTRAP (2026-11-19, owner-directed):** Every new coding/agent session checks root binding rules (do not reread injected instructions), local Git + worktrees, active `next.md` row, and only scoped AGENTS/source required. **Before any install/build/test**, consult [Docker-only Ubuntu 24.04 policy](docs/IMGENGINE_DOCKER_ONLY_DEVELOPMENT_POLICY.md) and relevant existing P7 Docker/Dev Container files. Windows = VS Code/Git/Docker orchestration only; Node/pnpm/Playwright/C/Rust and dependencies/tests run **inside Ubuntu Docker**, never a Windows `node.exe` (even workspace-local). If Docker is unavailable, report BLOCKED/NOT RUN instead of substituting Windows or old CI evidence. `go ahead` repairs/resumes the highest-priority approved READY job; **F2c #72 and F4 #76 are MERGED; F5 readiness is next**. Keep low-context reads and all owner no-push/no-merge/no-deploy/spend gates.

> **BINDING REVIEW + "GO AHEAD" CONTINUATION (2026-11-19):** Treat every material job through **seven engineering levels (L1 Junior, L2 Mid, L3 Senior, L4 Staff, L5 Senior Staff, L6 Principal, L7 Distinguished)** and the proportional independent **CISSP security/privacy, CCIE networking, top-level Linux/SRE, CA finance/accounting, MBA/product strategy and management/CTO** lenses. This replaces shorthand like “Principal/Staff engineering” *as a review scope* in current task handoffs; it does not erase the real L4/L6 titles or rewrite historical audit names. [Canonical full model](docs/SEVEN_LEVEL_ENGINEERING_OPERATING_MODEL.md). **When the owner types “go ahead”**, re-read live [next.md](next.md), current open PRs/CI and scope rules; repair the same blocked/in-progress milestone first, then select its next approved + unblocked task. Never restart completed work or require the owner to reissue the same constraints. After evidence-backed merge, reconcile the board before starting F4. Do not automatically merge/deploy, spend, alter accounts or weaken security gates.

> **FRONTEND EXCELLENCE F6 — OWNER-REQUESTED POST-FREE PROGRAM (2026-11-19):** [F6 strategy](docs/IMGENGINE_FRONTEND_EXCELLENCE_PROGRAM_F6.md) and [F6 acceptance matrix](docs/IMGENGINE_FRONTEND_EXCELLENCE_F6_ACCEPTANCE_MATRIX.md) define proposed post-Free work on design tokens, accessible navbar/editor UX, SEO, latency/memory measurement, targeted Rust/Wasm/Worker feasibility, additive browser CI and privacy-safe product metrics. **Documentation only; F6 is NOT READY or RELEASED** and must not displace F2c Compress → F4 Convert → F5. Before F5, all mandatory browser/privacy/a11y/security/SEO/hosting gates still apply; do not defer them to F6. No automatic dependencies, server uploads, telemetry, billing, merge, deployment, weakened seven CI gates, or Wasm adoption without separately reviewed evidence/approval. The live status is [next.md](next.md), and scoped frontend rules remain binding.

> **FIVE-PRODUCT RELEASE DESIGN — PROPOSED DOCS ONLY (2026-11-19):** Review [ADR-PORTFOLIO-005](docs/ADR_PORTFOLIO_FIVE_PRODUCT_RELEASE_STRATEGY_2026-11-19.md) and [five-family release/compatibility matrix](docs/IMGENGINE_FIVE_PRODUCT_RELEASE_COMPATIBILITY_MATRIX.md) alongside the existing four-product portfolio. The proposed fifth SDK/Desktop family contains **separately releasable** native SDK, API client SDK and desktop packaging work; it is **not implemented, approved for commercial launch, or a new Free v1 feature**. Prefer one `main` and short-lived feature branches, not five permanent product branches; product/app SemVer, C ABI, HTTP API contract and installer versions must remain distinct. No agent may treat a merged docs/feature PR as a public release, claim SDK/.a availability from internal builds, enable billing/uploads/API keys, bypass required CI/C-A0/P14, or tag/deploy without the separate required owner go/no-go. [next.md](next.md) remains the status authority.

> **F2c CI QUALITY CONTRACT (2026-11-18):** [F2c 12-category test and acceptance matrix](docs/FRONTEND_F2C_CI_QUALITY_GATES.md) is the single detailed specification for Compress coverage, privacy and browser evidence. The existing seven unconditional GitHub CI jobs are **not** twelve tested categories; the 12-gate workflow is **not implemented** by this documentation change. Agents must report each applicable gate against an exact SHA; never convert NOT RUN, an old job result, or a user-reported local implementation to PASS. Current state only in [next.md](next.md).

> **POST-MERGE STATUS (2026-11-19):** [Live `next.md`](next.md) + actual GitHub PR/CI facts outrank dated notes below. **F1 Resize #57, F2a Crop #59, F2b Rotate #62, F2c Compress #72 and F4 Convert #76 MERGED; Free v1 5/5 features merged, NOT RELEASED; F5 release review NEXT.** [PR #65](https://github.com/Rofikali/imgengine/pull/65) merged only a temporary **frontend CI, non-production picomatch GHSA-fc5q-39xc-vjpf risk acceptance** plus native Ubuntu 24.04 runner labels. Vulnerability still exists; [decision record](docs/FRONTEND_PICOMATCH_TEMPORARY_NONPROD_RISK_ACCEPTANCE_2026-11-18.md) expires **2026-12-02 00:00 UTC**; no production release, no other high/critical waiver, no weakened native/Rust/Docker gates. [Real Codex Skill/lean AGENTS #63](https://github.com/Rofikali/imgengine/pull/63) remains **DRAFT, unmerged**. Milestone PRs must propose `next.md` plus relevant documentation; after external merge, create a *reviewable* small docs sync PR for true merge SHA and affected README/skills/AGENTS/docs indexes. Do not claim Markdown auto-updates, merge, deploy or spend without approval. [Runbook](docs/AGENT_MILESTONE_CONTINUATION_RUNBOOK.md).

> **CODEX VS CODE — SIX-RULE COST POLICY (owner-requested 2026-11-17):** Use [local-first six-rule Codex operating policy](docs/CODEX_VSCODE_LOW_CONTEXT_SIX_RULES.md): (1) local VS Code/Git for source/edit/tests, (2) short `next.md` plus relevant docs only, (3) GitHub tool only for remote PR/CI/merge and concise metadata—not repeated full local-source downloads, (4) short PASS/FAIL checks and failure-only diagnostics while retaining every existing required CI/security gate, (5) select available standard/lower-effort mode for routine tasks *only when suitable and supported*, higher reasoning for native/FFI/security, and (6) privately measure account allowance after reset instead of guessing token bills. **No silent model/account setting changes, no bypassed CI, no private Usage records in public repo.** Follow [Skill 22](skills.md) and [CODEX-COST-01](next.md). Root/scoped security and approval instructions still take precedence.

> **PRODUCT MILESTONE ≠ FEATURE PR (owner-requested 2026-11-17):** Track four separate product parents in [short live next.md](next.md): `PRODUCT-FREE-01` (five tools only: Crop, Resize, Compress, Rotate, Convert), `PRODUCT-PRO-01`, `PRODUCT-STUDIO-01`, `PRODUCT-API-01`. Feature merges update only their child; a parent can become `READY_FOR_RELEASE_REVIEW` only after all scope and gates pass, and `RELEASED` only after a real, explicitly approved public launch. F1 #57, F2a #59 and F2b #62 are merged; **F2c Compress is next**, not repeating earlier code. Independently track `INFRA-P7/P8/P12/P14` by exact host, commit and test evidence—no automatic propagation from Docker simulation to production. [Product/infra hierarchy + Codex usage protocol](docs/IMGENGINE_PRODUCT_INFRA_MILESTONE_AND_CODEX_USAGE_PROTOCOL.md) and [Skill 21](skills.md). **Codex Usage after allowance reset:** measure read-only local-only vs GitHub-tool-only sessions privately with matched model/effort; do not store personal usage percentages/screenshots in a public repository or claim automatic measurement. Preserve all CI, safe privacy, native/FFI and release gates. Select the next READY task from current GitHub evidence, not stale historic paragraphs.

> **COST-01: short-context first (2026-11-17):** Before any “go ahead” read the compact [live `next.md`](next.md) and current GitHub PR/CI facts; its full former text is archived [on demand](next-history.md), **not a live task queue**. Limit other reads to the changed files, contract, relevant scoped AGENTS and focused tests. Avoid wholesale re-reading `skills.md`, all AGENTS/PRDs/history, entire CI/Docker success logs, verbose seven-persona narratives and repeated CI polls. Show exact SHA and short check summaries; examine only failed steps. Keep every binding security, native/ABI, seven-job CI, reviewer and public-release gate. **This guidance controls discretionary reads, not automatic context loaded by a provider; no guaranteed AI credit savings are claimed.** [Infra/AI usage audit](docs/INFRA_EXPERIMENTS_AND_AI_CONTEXT_COST_AUDIT_2026-11-17.md) and [Skill 20](skills.md) contain the scope/economics recipe. Do not confuse GitHub Actions runtime with paid AI/Copilot credits or GitHub Pro subscriptions.

> **OWNER-SELECTED FOUR-PRODUCT PORTFOLIO (2026-11-16, planning only):** Treat [IMGENGINE Four-Product Portfolio](docs/IMGENGINE_FOUR_PRODUCT_PORTFOLIO.md) as the product-scope reference once its review PR merges: **Free** initially contains **exactly five** browser-local tools (Crop, Resize, Compress, Rotate, Convert); **Pro** offers repeatable creator workflows; **Studio** serves print/service operators; **Developer API** is a *future* independently metered B2B product. The [API billing/capacity blueprint](docs/IMGENGINE_DEVELOPER_API_USAGE_BILLING_CAPACITY_BLUEPRINT.md) and [commercial release/finance checklist](docs/IMGENGINE_COMMERCIAL_READINESS_AND_UNIT_ECONOMICS.md) are design and decision gates, **NOT** authorization for public API access, account storage, advertisements, subscriptions, billing providers, tax claims, domains or cloud spend. Never mark any paid tier IMPLEMENTED or RELEASED from a docs PR. Preserve five-tool focus: no Flip, extra photo-sheet tool, SDK or AI feature in the first Free launch without a new approved milestone. Keep [F0 accepted sequencing](docs/F0_BROWSER_FIRST_SEQUENCING_ADR.md): select the next READY browser-local task from `next.md` (**F2c Compress** at this dated checkpoint), not Rust/Wasm/API infrastructure by default. For server-backed commercial work, require explicit identity/entitlement/billing/storage ADR, C-A0 and P14 real-host security/capacity gates, actual measurements, approval and existing CI. Agents must update the live [next.md](next.md) with exact-PR evidence and not repeat merged tasks. See [Skill 19](skills.md).

> **PERMANENT MILESTONE STATUS / NO REPEATED WORK (owner-approved 2026-11-16):** At every agent start, after each bounded implementation or verification milestone, after opening a PR, after its CI conclusion, and at the next session following a merge, **reconcile `next.md` with the latest GitHub main/PR/check evidence**. Update the relevant task ID, priority, owner-decision state, implementation state, next action, PR URL, exact tested head SHA, CI status/link, merge SHA (only after confirmed merge), remaining blockers, and release state (only after actual release). Use `APPROVED/READY` for a decision to do work; `IN_PROGRESS`, `PR_OPEN/CI_PENDING`, `READY_FOR_REVIEW`, `MERGED`, and `RELEASED` for different facts. **Do not reimplement work already present in verified merged source**, even when an old historical paragraph still says “next” or “in review.” Keep prior evidence under historical notes; update the short **NOW / NEXT / LATER** board first. A PR may carry a proposed status edit, but it **does not update `main` until merged**; after an external merge, record the new merge SHA in the next authorized reconciliation PR/checkpoint. No fabricated checks or automatic merge/deploy. Follow [milestone continuation runbook](docs/AGENT_MILESTONE_CONTINUATION_RUNBOOK.md) and [Skill 18](skills.md).

> **P8-SIM-02 SIMULATION VERIFICATION:** For P8 Docker workload or P12/P13 server sheet/crop changes, use [P8-SIM-02 suite and evidence guide](docs/P8_SIM_02_SHEET_CROP_RESOURCE_EVIDENCE.md) along with infra-scoped AGENTS, [P13 M1.3 pixel parity](docs/P13_M1_3_CROP_PARITY.md) and [CI-first log policy](docs/CI_FIRST_MINIMAL_AI_CONTEXT_POLICY.md). Never confuse bounded HTTP/PNG/JPEG smoke with all-pixel browser parity, real 1 GiB VPS capacity or production approval. The simulation must be run on an actual Docker engine before claiming PASS. [Skill 17](skills.md) documents the recipe.

> **ROOT MAKEFILE COMMAND POLICY:** The repository-root [Makefile](Makefile) is a *safe GNU Make command menu* for C17/CMake, Rust/Cargo, Nuxt/pnpm/Playwright and opt-in full Ubuntu verification; it is not a new build authority or a replacement for required seven-job GitHub CI. Use [root Makefile guide](docs/ROOT_MAKEFILE_ENGINEERING_GUIDE.md) and [Skill 16](skills.md) to select focused tests from the diff. Default `make` prints help; full verification and cleanup require explicit confirmation. No implicit installs, `sudo`, deployment, public exposure or destructive generic cleanup. Agents report exact-SHA PASS/FAIL/NOT RUN and minimal logs.

> **PERMANENT MILESTONE CONTINUATION / NEW-SESSION RECOVERY:** Read [Milestone Continuation Runbook](docs/AGENT_MILESTONE_CONTINUATION_RUNBOOK.md) at every startup and milestone boundary. Do **not** make the owner repeatedly write the next task prompt: inspect current source/PR/CI/`next.md`, mark stale statuses as historical, select the next eligible approved milestone, implement a small PR if authorized, and persist a concise exact-SHA handoff. **Documentation does not restart a stopped AI session**: a new session or an explicitly configured agent runner/event trigger is required. Never autonomously merge, deploy, pay, change secrets or bypass a required human decision. [Skill 15](skills.md) provides the repeatable task-selection recipe.

> **PERMANENT CI-FIRST / MINIMAL-CONTEXT TESTING RULE (all Astra, Codex, AI and human contributors):** Read [CI-first minimal-AI-context log policy](docs/CI_FIRST_MINIMAL_AI_CONTEXT_POLICY.md) before test execution or retrieving GitHub Actions results. Let required CI execute **all relevant tests**, keep full successful logs in CI artifacts/local files, and show the AI only exact SHA, job names, `PASS/FAIL/NOT RUN/PENDING`, links and small **failed-step-only** excerpts. For unpublished work, run local focused tests; GitHub cannot test an unpushed SHA. Never manually duplicate the seven automatic PR jobs just for a summary; do not weaken native/FFI/sanitizer/fuzz/release gates, declare skipped checks passing, or merge/deploy without owner approval. Separate model tokens from CI runner minutes. [Skill 14](skills.md) is the repeatable recipe.

> **Change-scoped testing and AI token budget (2026-11-15; docs proposal):** Before running tests, classify the complete PR/worktree diff, use [Test Lanes, Milestone Gates & Agent Budget](docs/TEST_LANES_CI_OPTIMIZATION_AND_AGENT_BUDGET_2026-11-15.md) and [Change-Scoped Verification](docs/CHANGE_SCOPED_VERIFICATION.md), and report only concise PASS/FAIL/NOT RUN evidence at exact SHA. For isolated Nuxt UI or future browser-only Rust/Wasm changes, run targeted frontend/Worker/browser/privacy tests **without manually rebuilding all C17 native/sanitizer/fuzz/Ubuntu suites** unless a shared native/ABI/FFI boundary changes. **Today, `.github/workflows/ci.yml` still launches seven jobs on every PR; never skip its required checks or confuse AI context tokens with CI runner minutes.** A [separate CI-SCOPE-01 proposal](docs/ASTRA_CI_SCOPE_01_IMPLEMENTATION_HANDOFF_2026-11-15.md) plans conservative path-aware CI with required-check safety; it is not yet implemented or authorization to change workflow/branch rules. Release gates and human merge/deploy approval remain mandatory.

> **STRAT-00/F0 status (verified 2026-11-16):** Browser-first priority was owner-approved and **F0 architecture/sequencing PR #55 MERGED** as `e26a9194a3c9f58059fcd81c8bd78cffd2199c33` with successful exact-PR-head CI at `073a16ab84901f67d78f5964622aed524adbc089`. **F1 Resize #57, F2a Crop #59 and F2b Rotate #62 MERGED**; F2c Compress and F4 Convert remain unmerged, F3 optional measured Worker/Rust-Wasm is not a prerequisite, and F5 public release has separate owner approval. The other three product identities are owner-selected, but pricing, billing, customer accounts and live products remain unimplemented. No new Python or unapproved C/ABI, deployment or spending; preserve P0 C-A0 and P14 security gates.

> **Seven-level engineering and cross-functional reviews (2026-11-15):** Use the [Seven-Level Engineering Operating Model](docs/SEVEN_LEVEL_ENGINEERING_OPERATING_MODEL.md) for proportional Junior → Mid-Level → Senior → Staff → Senior Staff → Principal → Distinguished review, plus security/SRE/product/CA-MBA management checks. For bounded Astra/Codex tasks use the [Agent Milestone Handoff Template](docs/AGENT_MILESTONE_HANDOFF_TEMPLATE.md). This adds a decision/review process, **not** seven autonomous agents or permission to change architecture, merge, deploy, spend money or bypass existing tests. Root and deeper scoped AGENTS, current contracts, and [next.md](next.md) remain authoritative.

> **Binding product-stack decision (2026-11-14):** For **all new IMGENGINE product/backend development**, use **C17 native core + Rust/Tokio/Axum HTTP/application layer + safe C FFI + existing Nuxt/Vue/TypeScript frontend**. **No new Python, FastAPI, Django/DRF, Flask, Celery, Redis, PostgreSQL, or Python-based tooling** for the target architecture; do not substitute a new queue/database automatically. Existing legacy Python/services and Python verification scripts remain temporarily only for safe maintenance and migration. **Changing this decision requires the user's explicit approval and a new ADR.** See [approved technology and repository structure](docs/TECHNOLOGY_AND_REPOSITORY_POLICY.md) and [Rust-scoped AGENTS](backend/AGENTS.md). A new Rust service belongs under `backend/`, not the legacy `imgengine-saas/backend/` tree.

> **Current repository-status checkpoint (2026-11-14):** The Rust backend migration [PR #37](https://github.com/Rofikali/imgengine/pull/37) is **merged** and [7/7 CI checks passed](https://github.com/Rofikali/imgengine/actions/runs/43618598771) at its PR-head revision. C17 remains in `imgengine/`, Rust/Axum in `backend/`, Nuxt in `imgengine-saas/frontend/`, and Python backend in retained legacy `imgengine-saas/backend/`. Previous “complete/validated” milestone claims are scoped to their dated test evidence, **not blanket production/security approval**. Begin bounded Astra work from [the engineering start guide](docs/ASTRA_ENGINEERING_START_HERE.md) and [next.md](next.md); do not assume P13 crop or P14 VPS release is finished.

> **Infrastructure scope checkpoint (2026-11-15):** For `infra/` configuration, scripts, Caddy, Compose and P14 deployment governance, follow [infra/AGENTS.md](infra/AGENTS.md), [infra security/operations audit](docs/INFRA_SECURITY_OPERATIONS_AUDIT_2026-11-15.md), [P14 runbook](docs/P14_ACTUAL_VPS_EVIDENCE_RUNBOOK.md), and [next.md](next.md). Static hardening is **not** real-host deployment evidence. The separate `imgengine-saas/infra/` tree is retained legacy. No new Python tooling; existing `infra/scripts/verify-production-compose.py` remains until parity-preserving replacement. Do not deploy, rotate secrets or change DNS without explicit approval.

> **Native C17 principal audit checkpoint (2026-11-15):** The [C17 source/LLD/DSA/security audit](docs/C17_CORE_PRINCIPAL_SOURCE_LLD_DSA_SECURITY_AUDIT_2026-11-15.md) and [native README](imgengine/README.md) describe implemented C ABI/algorithms, source-backed concurrency/metrics review findings and the first bounded Astra C-A0 task. For C work also follow [native AGENTS](imgengine/AGENTS.md). Do not mistake historical design-pattern sketches, 2-ms targets or previously passing limited tests for blanket race-freedom, cross-platform portability or production release. No C source change is authorized solely by this docs audit.

# 1. Purpose

This file defines the global engineering rules for the IMGENGINE repository.

These instructions apply to the entire repository unless a deeper `AGENTS.md` provides more specific rules for a directory.

IMGENGINE is being developed as a production-grade image-processing SaaS with:

* a high-performance native C engine,
* a stable C ABI,
* a safe Rust control/orchestration layer,
* a Rust/Axum backend,
* a Nuxt/Vue/TypeScript frontend,
* ephemeral image processing,
* low-cost infrastructure,
* strong security boundaries,
* measurable performance,
* and a business model capable of becoming profitable.

The goal is not merely to make the code compile.

The goal is:

> Correct + Secure + Fast + Observable + Maintainable + Testable + Economically Viable.

---

# 2. Current Repository Architecture

The proven architecture and implemented first-slice transport boundary are:

```
Nuxt 4 + Vue + TypeScript (P5/P8/P12 current)
                |
                v
Rust HTTP/application layer (implemented P5 Axum adapter; production not claimed)
                |
                v
      Rust request lifecycle
                |
                v
 Rust bounded admission/control
                |
                v
           C scheduler
                |
                v
        libimgengine C ABI v1
                |
                v
         IMGENGINE C core
                |
                +--> SIMD / AVX2
                +--> TurboJPEG
                +--> decoding
                +--> layout/rendering
                +--> JPEG output; PDF encoder remains internal/not public P12
```

The C scheduler and C engine remain the performance-critical execution plane.

Rust owns the control plane: request/application lifecycle and bounded
admission/control. The supervisor is not a scheduler replacement.

The frontend remains a separate presentation layer.

---

# 3. Technology Direction

## Keep

* Strict ISO C17 for the public C ABI and portable native core; C23 only as
  an isolated, capability-gated enhancement after separate evidence.
* C for proven performance-critical image-processing code.
* SIMD/AVX2 where benchmarks justify it.
* TurboJPEG and existing native codec investment.
* Rust for infrastructure, orchestration, validation, lifecycle, concurrency, and FFI safety.
* Axum/Tokio for the target HTTP backend.
* Nuxt/Vue/TypeScript for the frontend.
* Linux as the production target.
* Docker for reproducible environments.

## Retire progressively

The following are legacy technologies and must not be reintroduced into the target MVP architecture:

* Python
* FastAPI
* Celery
* Redis
* PostgreSQL for any new target-product persistence (not just job-only persistence)
* permanent image storage
* S3/MinIO for the MVP image path
* unnecessary ELK/Jaeger infrastructure

Existing legacy code and historical Python-based verification helpers may remain temporarily during migration; this is not authorization to use them for new backend work. Do not remove required verification tools until an equivalent non-Python replacement has proven CI/release parity.

Do not remove legacy components merely because the target architecture says they will eventually disappear.

Retirement requires:

1. replacement,
2. contract parity,
3. verification,
4. rollback window,
5. explicit retirement decision.

---

# 4. Current Migration State

Priority 1 — Security and Correctness:

```
COMPLETE / VALIDATED
```

Priority 2 — Stable C ABI v1:

```
IMPLEMENTED / VALIDATED
```

Priority 3 — Safe Rust FFI:

```
IMPLEMENTED / VALIDATED
```

Rust supervisor foundation:

```
COMPLETE / VALIDATED
```

Rust bounded admission/control:

```
COMPLETE / VALIDATED
```

Scheduler characterization:

```
COMPLETE / VALIDATED
```

Rust request-lifecycle boundary:

```
IMPLEMENTED / VALIDATED
```

The measured architectural decision is:

> Rust owns request/application lifecycle and bounded admission/control. The
> existing C scheduler remains the execution-plane scheduler unless future
> measured evidence explicitly justifies revisiting this decision.

This is an evidence-based decision, not a permanent prohibition on future
investigation. Queue saturation must produce explicit overload behavior. ABI
v1 has no mid-operation native cancellation; client/request cancellation is
application-level response abandonment, not a claim that native work stopped.
The transport-neutral request lifecycle remains independently testable from
HTTP.

Implemented: the smallest authenticated Axum adapter around the lifecycle
contract, with P6 transport/limit evidence. Planned: production-service
evidence and contract expansion, legacy retirement after a rollback window,
P13 accessible crop completion, and measured production economics/scale. Do not mark those
planned phases as implemented merely because the first vertical slice exists.

---

# 5. Engineering Philosophy

## 5.1 Correctness before optimization

Never sacrifice correctness for a benchmark result.

The order is:

```
Correctness
    ->
Security
    ->
Reliability
    ->
Performance
    ->
Cost optimization
```

A faster incorrect image engine is a failed product.

---

## 5.2 Evidence over assumptions

Do not say:

* "this should be faster"
* "this should be safe"
* "this should scale"
* "this should use less memory"
* "this should be production ready"

unless the statement is backed by appropriate evidence.

Prefer:

* tests,
* benchmarks,
* sanitizer results,
* fuzzing,
* profiling,
* load tests,
* security tests,
* resource measurements,
* CI evidence,
* production telemetry.

---

# 6. Business Engineering Principle

IMGENGINE is not only a programming project.

Every major architectural decision must eventually answer:

1. What problem does this solve?
2. Who benefits?
3. What does it cost?
4. What does it make faster?
5. What does it make safer?
6. What operational complexity does it introduce?
7. Can the business afford it?
8. Does it improve the product?
9. Can it scale economically?

Engineering metrics should eventually include:

* requests/second,
* images/second,
* processing latency,
* P50/P95/P99 latency,
* CPU per image,
* memory per request,
* peak RSS,
* failure rate,
* timeout rate,
* crash rate,
* cleanup failure rate,
* infrastructure cost,
* cost per processed image,
* revenue per processed image,
* gross margin,
* active users,
* paid users,
* conversion,
* churn,
* MRR/ARR.

Do not optimize for "millions of users" before measuring the economics of one request.

First establish:

```
cost(request)
cost(image)
capacity(server)
revenue/customer
```

Then model scale.

---

# 7. Security Rules

Treat uploaded images and request data as untrusted.

Never assume:

* file extensions are trustworthy,
* MIME types are trustworthy,
* dimensions are trustworthy,
* metadata is trustworthy,
* paths are trustworthy,
* client-generated filenames are trustworthy,
* request sizes are safe,
* image dimensions are safe.

Validate at the correct boundary.

Never trust client-provided dimensions when actual decoding can establish dimensions.

Never expose:

* filesystem paths,
* internal diagnostics,
* stack traces,
* secrets,
* environment variables,
* internal identifiers,
* image bytes,
* private filenames.

Logs must be sanitized.

---

# 8. Ephemeral Data Policy

The target MVP must not permanently store user images or generated outputs.

Each request should use an isolated temporary workspace.

Target policy:

* random private request directory,
* restrictive permissions,
* server-generated filenames,
* bounded temporary storage,
* cleanup on success,
* cleanup on failure,
* cleanup on timeout,
* cleanup on cancellation,
* cleanup on client disconnect,
* startup stale-directory sweeper,
* stale retention no greater than five minutes.

Do not introduce a database merely to track temporary image jobs.

Metrics and carefully redacted logs are separate from image retention.

---

# 9. Observability

Production behavior must be measurable.

Lifecycle events should use structured logging.

Where appropriate, record:

* request ID,
* trace ID,
* route,
* operation,
* result class,
* duration,
* safe size buckets,
* safe pixel buckets,
* engine result.

Never log raw image content.

Never log secrets.

Never log arbitrary filesystem paths.

Never expose internal error details to clients.

Metrics should include:

* request count,
* success count,
* failure count,
* timeout count,
* overload count,
* processing duration,
* queue/concurrency utilization,
* memory pressure,
* native failures,
* cleanup failures.

---

# 10. Codex Operating Model

Codex is an implementation/review assistant.

The human developer remains responsible for:

* architecture,
* requirements,
* acceptance criteria,
* security decisions,
* business decisions,
* release decisions,
* final merge/push authorization.

Codex must not silently redefine product architecture.

For significant work, follow:

```
Understand
   ->
Inspect
   ->
Plan
   ->
Implement
   ->
Test
   ->
Review
   ->
Adversarial review
   ->
Fix
   ->
Verify
   ->
Commit
   ->
Ask before push
```

Do not immediately edit a large system without first understanding the current implementation.

---

# 11. Codex Planning Rules

For non-trivial tasks, Codex should first identify:

* current behavior,
* affected files,
* architectural boundary,
* risks,
* dependencies,
* tests,
* rollback strategy,
* documentation impact.

A good implementation task should contain:

```
Problem
Current behavior
Desired behavior
Constraints
Acceptance criteria
Tests
Documentation
Git requirements
```

---

# 12. Definition of Done

A task is not complete merely because compilation succeeds.

For production-impacting work, Definition of Done normally includes:

* implementation complete,
* relevant unit tests,
* relevant integration/regression tests,
* sanitizer verification where applicable,
* security verification where applicable,
* benchmark comparison where performance matters,
* documentation updated,
* migration notes updated where applicable,
* no unrelated changes,
* git diff reviewed,
* commit created when requested/appropriate,
* push performed only after explicit user authorization.

---

# 13. Git Policy

The current branch is **not fixed by this document**. Inspect `git status -sb`, current HEAD SHA, worktree cleanliness, remotes and open PRs before making changes.

Remote:

```
origin -> GitHub repository
```

Git policy:

> Codex may create commits, but Codex must NEVER push to a remote repository without explicit user approval.

Before committing:

1. inspect `git status`,
2. inspect the diff,
3. verify tests,
4. ensure no secrets are staged,
5. ensure no unrelated files are included,
6. use a clear commit message.

After committing:

* report commit hash,
* report working tree state.

Before pushing:

* stop and ask for permission.

Never force-push unless explicitly instructed.

Never rewrite published history without explicit authorization.

---

# 14. Linux and Docker Environment

Production target:

```
Ubuntu 24.04 Linux
```

Development/verification environment:

```
Windows 11
  +
Ubuntu 24.04
  +
Docker Desktop
```

Linux/Docker is the authoritative environment for Linux release verification.

Do not waste migration work attempting to make POSIX-specific native code behave like a Windows-native build unless portability is explicitly part of the task.

Native Windows compatibility may be treated as separate work.

---

# 15. Testing Philosophy

Tests must validate behavior, not merely implementation details.

Prefer layered verification:

```
Unit tests
    ->
Integration tests
    ->
Regression tests
    ->
Sanitizers
    ->
Fuzzing
    ->
Security tests
    ->
Performance tests
    ->
End-to-end tests
```

When changing a boundary, add a regression test for the boundary.

When fixing a bug, preserve the bug as a regression test whenever practical.

---

# 16. ABI and API Stability

Public interfaces are contracts.

Never expose internal implementation structures merely for convenience.

Public native interfaces should prefer:

* opaque handles,
* explicit lifecycle,
* explicit ownership,
* fixed-width types where appropriate,
* explicit error/status codes,
* documented allocation/free rules,
* versioning,
* symbol visibility,
* compatibility tests.

The installed public header must not accidentally depend on private implementation headers.

---

# 17. Rust Safety

Rust FFI is an unsafe boundary.

Keep `unsafe`:

* small,
* localized,
* documented,
* reviewed.

Do not automatically mark native handles as `Send` or `Sync`.

Only implement thread-safety traits when the underlying C object is proven safe for that usage.

Never hide ownership ambiguity behind convenient wrappers.

The safe Rust API must make invalid states difficult to represent.

Request/application code must preserve ABI v1 process scope, explicit output
ownership/release, and no-mid-operation-cancellation semantics. A dropped
client response must not be represented as cancellation of native execution.

---

# 18. Performance Rules

Do not rewrite C code in Rust merely because Rust is preferred architecturally.

Keep C when:

* it is performance-critical,
* benchmarks justify it,
* the implementation is well-tested,
* the code has established codec/SIMD integration,
* migration risk exceeds expected benefit.

Consider Rust when:

* ownership is difficult to prove in C,
* orchestration dominates,
* filesystem/process management is involved,
* HTTP/API handling is involved,
* concurrency safety is improved,
* lifecycle management becomes clearer.

Every performance migration must compare:

* correctness,
* latency,
* throughput,
* CPU,
* memory,
* binary size where relevant,
* operational complexity.

---

# 19. No Premature Infrastructure

Do not introduce:

* Kubernetes,
* Kafka,
* Redis,
* PostgreSQL,
* service meshes,
* complex distributed queues,
* expensive observability stacks

without a measured requirement.

The initial system should be capable of operating on a low-cost VPS.

Scale architecture should be designed intelligently, but infrastructure should be introduced according to measured demand.

---

# 20. Documentation Rules

Canonical product/engineering behavior belongs in `docs/`. Read [the Astra start guide](docs/ASTRA_ENGINEERING_START_HERE.md) for the current three-track frontend/Rust/C17 source/contract/test handoff. Legacy `docs/PRD.md`, `docs/SAAS_CONTRACT.md`, `docs/OBSERVABILITY.md`, and `docs/RELEASE_CHECKLIST.md` belong to the older asynchronous Python product generation; the current Rust/Nuxt first-MVP follows versioned [API](docs/api.md), [P12](docs/P12_PHYSICAL_SHEET_CONTRACT.md), [P13](docs/P13_INTERACTIVE_CROP_CONTRACT.md) and [release checklist](docs/MVP_RELEASE_CHECKLIST.md).

Important documentation currently includes:

* `docs/PRD.md`
* `docs/ENGINE_SPEC.md`
* `docs/SAAS_CONTRACT.md`
* `docs/ENGINEERING_PLAYBOOK.md`
* `docs/architecture.md`
* `docs/migration.md`
* `docs/security.md`
* `docs/threat-model.md`
* `docs/api.md`
* `docs/deployment.md`
* `docs/performance.md`
* `docs/LINUX_VERIFICATION.md`
* `docs/NATIVE_DEVELOPMENT.md`
* `docs/NATIVE_BENCHMARKING.md`
* `docs/RELEASE_CHECKLIST.md`

When behavior changes, update the relevant contract.

Clearly distinguish:

* Planned
* Implemented
* Validated

Do not describe planned functionality as implemented.

Do not advertise benchmark numbers without reproducible evidence.

---

# 21. Migration Discipline

Migration must remain reversible until the retirement phase.

Prefer:

```
Add new path
   ->
Verify
   ->
Compare
   ->
Canary
   ->
Rollback window
   ->
Retire old path
```

Do not delete a working legacy path before replacement parity is proven.

---

# 22. Change Scope

Every task should minimize unrelated changes.

Do not combine:

* ABI migration,
* backend rewrite,
* frontend redesign,
* database removal,
* infrastructure redesign,
* unrelated refactoring

into one uncontrolled change.

One architectural boundary at a time.

---

# 23. Required Engineering Mindset

Think simultaneously as:

### Software Engineer

Does the code work?

### Systems Engineer

What happens under load, failure, concurrency, and resource pressure?

### Security Engineer

What happens when the input is malicious?

### SRE

How will we detect and recover from failure?

### Product Manager

Does this improve the actual product?

### CA / MBA / Business Owner

What does this cost, what does it earn, and what is the economic model?

### Philosopher / Logician

What assumptions are we making?

What evidence supports them?

What would prove us wrong?

---

# 24. Final Rule

Do not optimize for code volume.

Optimize for:

```
Trust
Correctness
Simplicity
Security
Performance
Evidence
Maintainability
Profitability
```

The best implementation is not the one with the most technology.

It is the smallest system that satisfies the real requirements with strong evidence.

For the native C17 and Rust implementation, the [contract-to-evidence matrix](docs/NATIVE_RUST_CONTRACT_EVIDENCE_MATRIX.md) provides a source-linked subsystem/ownership/algorithm/security/performance checklist. It supplements the existing [documentation map](docs/NATIVE_C_RUST_DOCS_MAP.md) and [audit](docs/NATIVE_C_RUST_DOCUMENTATION_AUDIT_2026-11-14.md), and does not authorize code changes or waive required CI.

## Frontend and legacy backend documentation handoff (2026-11-14)

For files inside `imgengine-saas/frontend/` and `imgengine-saas/backend/`, read their **respective scoped AGENTS.md** and the [current frontend/legacy backend audit](docs/FRONTEND_LEGACY_BACKEND_AUDIT_2026-11-14.md). The legacy backend AGENTS.md describes Rust as a *target design* while its directory contains Python/Celery code; the current Rust code lives under `backend/` and follows [backend AGENTS](backend/AGENTS.md) plus root policy; native C ABI rules are under [native AGENTS](imgengine/AGENTS.md). Review [skills.md](skills.md) and [next.md](next.md) for bounded testing and status. Do not confuse source presence, prior CI evidence, browser abort, or local Docker rehearsal with production security or native cancellation.

## Native C/Rust documentation audit handoff (2026-11-14)

For tasks touching `imgengine/` native C, the installed public ABI or `backend/`, first read [the native/Rust documentation map](docs/NATIVE_C_RUST_DOCS_MAP.md) and [dated audit](docs/NATIVE_C_RUST_DOCUMENTATION_AUDIT_2026-11-14.md) **after** this policy and the relevant nested AGENTS.md. Use [next.md](next.md) for task state and [skills.md](skills.md) for optional task recipes. These are **evidence/navigation aids**, not a replacement for actual source review, current API contracts or release checks. Do not treat historical PRD, HLD, LLD or v2 RFC proposals as shipped features or measured performance. No native source change is authorized by a documentation finding alone.
