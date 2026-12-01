# IMGENGINE F6 — Frontend acceptance, tests, benchmark and release evidence matrix

**1 December 2026 — #142 merged / F6-03A file-picker pilot candidate:** #142 merged at `e85803a99ce226d3b25e199e55ecf0686452c508`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46479898119) passed five required jobs, seven unrelated skipped. #141 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46478628936) passed. #142 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46553603439) selected Free-only; policy/frontend passed, browser/gate pending at inspection. Reconcile F6-02B PARTIAL 3/5, F6-02D PARTIAL 3/5, F6-01A exhausted 5/5. Existing F6-03A (1/5 opened) candidate implements resize-only native file chooser plus local drag/drop region, one-file admission, accessible instructions and multi-file rejection preserving current source/output. Native input remains visible and keyboard accessible; existing select/reset/resource/validation/Worker paths unchanged; picker-local rejection does not read files or reset processing. Existing resize browser lifetime test adds simulated multi-file and single-file drops, checks retained output, URL/Worker cleanup and source dimensions. Candidate runtime NOT RUN. Shared resize route also serves normal frontend, so expect both frontend verification modes (`free_only=false`), seven unrelated jobs skipped; no CI scope change, new path, dependency, native/API, paid product, deployment or spending. F5/manual visual/AT gates remain open.

Pilot acceptance: retain native chooser and keyboard focus, reject multi-file drops before processing while preserving existing output/resources, valid single drop replaces current image via same validation and releases prior URLs, remove/route exit release all resources. Synthetic browser drops are not proof of real OS or assistive-tech interaction. Retain existing malformed/size/EXIF/PNG dimensions/network/storage/axe tests and full applicable frontend matrices.

**30 November 2026 — #141 merged / F6-02B responsive header candidate:** #141 merged at `22fb67586a20a446edf18e9c625cb5d40845085d`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46475994311) passed five jobs, seven unrelated skipped. The earlier WebKit full-load timeout did not recur; underlying cause remains unproven. [Main CI](https://github.com/Rofikali/imgengine/actions/runs/46478628936) selected Free-only, policy/frontend passed, browser/gate pending at inspection. Free-only business/PDF strategy is on main, no new product tools or monetization activated. Reconcile F6-02D PARTIAL 3/5; manual visual/AT and F5 disposition remain open. F6-01A exhausted 5/5. Existing F6-02B (2/5 opened) header candidate uses compact Tools navigation below 64rem and five desktop links at/above 64rem; preserves native details, keyboard/active-link behavior, routes, product availability and all existing assertions. Existing browser journey adds 800/1023/1024px navigation visibility and no horizontal overflow checks. No route, editor, shared stylesheet, dependency, native/API, policy, ruleset, deploy or spending changes. Candidate runtime NOT RUN.

Candidate F6-02B acceptance: at 320/640/800/1023 CSS px compact Tools visible and all desktop links hidden; at 1024 CSS px compact hidden and desktop links visible. Existing grid, keyboard, reflow, CSP/no-upload and four-profile tests retained. No claim of actual screenshot or assistive-technology review.

**30 November 2026 — current owner direction / PR #141:** Owner approved documenting a Free-only business strategy with future browser-local PDF and printing utilities; defer Pro, Studio, SDK/Desktop and Developer API commercialization and implementation. No paid plan, ads, analytics, domain purchase, dependency, new route, production deployment or spending approved. Existing F5 safety/release and F6 quality gates remain. #140 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46471940920) passed. F6-02D third attempt #141 opened; [run 46472838136](https://github.com/Rofikali/imgengine/actions/runs/46472838136) passed scope, policy and frontend; seven unrelated jobs skipped. Browser matrix failed in existing desktop-WebKit /rotate-image CSP shard 34/61: full-load navigation exceeded 30s after HTTP 200, not the new homepage layout assertion. Cause unproven; remaining cases not credited. Keep full-load/CSP/privacy assertions and timeout unchanged; new head CI will reverify. If repeated, diagnose isolated WebKit/server lifecycle with evidence; no blanket retries, test omission, ruleset changes or false PASS. F6-02D 3/5; same PR only. F6-01A exhausted 5/5.

**30 November 2026 — #140 merged / F6-02D responsive homepage candidate:** #140 merged at `ba7c3fe4f9b75d8af9c9a2b282007e25c2078452`; [PR CI](https://github.com/Rofikali/imgengine/actions/runs/46469855057) passed five required jobs and skipped seven unrelated. #139 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46468843101) likewise passed. #140 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46471940920) selected Free-only, policy and frontend passed, browser/gate in progress at inspection. Reconcile actual F6-02D attempt #140 (2/5); F6-01A remains PARTIAL and exhausted at 5/5. Next candidate on existing Free landing/spec adds a product kicker, semantic tools heading, explicit responsive one/two/three-column grid at 40rem and 64rem, and aligned trust panel. Preserves existing five links, icons, palette, focus, privacy and no-upload contract; no new routes, libraries, folders, shared stylesheet, API, native code, CI policy, deploy or spend. Browser journey adds computed grid count and no-horizontal-overflow checks at 320/640/1024 CSS px, restores profile viewport before existing focus/palette/navigation assertions. Candidate runtime NOT RUN; no screenshot, speed or release claim.

F6-02D responsive acceptance: semantic heading, one column at 320px, two at 640px, three at 1024px, no horizontal document overflow; restore original viewport and retain palette, keyboard navigation, CSP, no-upload and four-profile browser coverage. Manual screenshot and assistive-technology review not performed.

**30 November 2026 — #139 merged / F6-02D next development candidate:** #139 merged at `5b3829613b9fe054dd78f8113db44e6a823dae8a`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46466651548) passed five required jobs, seven unrelated skipped. [Post-merge CI](https://github.com/Rofikali/imgengine/actions/runs/46468843101) selected Free-only, frontend passed, browser/gate pending at inspection. F6-01A remains PARTIAL at exhausted 5/5 (local palette roles verified; broader theme/manual visual/AT and F5 disposition outstanding). No sixth attempt. GOV-FREE-SCOPE-01 4/5; actual selective PR proof passed. Independent existing F6-02D milestone (1/5 opened) adds five local decorative SVG tool icons through existing typed catalog and landing markup; preserves routes, text, link names, keyboard order, colors and image processing. Existing browser journey asserts visible decorative SVGs, path data and unchanged navigation/palette. Source review only; candidate runtime tests NOT RUN. No new assets, dependencies, directories, native/API code, upload, release, deployment or spending.

F6-02D acceptance: five visible decorative local SVGs, nonempty path data, unchanged named destinations and keyboard order, 320px reflow, existing palette tests, CSP/no-upload and four-profile static matrix; screenshot review remains separate. No claimed speed gain.

**30 November 2026 — PR #139 same-attempt browser repair:** [run 46462334795](https://github.com/Rofikali/imgengine/actions/runs/46462334795), head `53fb7299538b20e2c7d7ba78a686e1bf7ca608a8`: trusted classifier `free_only=true`; seven unrelated jobs skipped; policy and Nuxt frontend passed. Firefox shard 12/61 failed the homepage focused background assertion (expected rgb(24, 44, 72), received rgb(18, 33, 57)) after programmatic focus; remaining tests not credited. Aggregate correctly failed. Repair uses actual Tab/Shift+Tab traversal of adjacent tool links with focus assertions, retaining all CSS color checks and production code unchanged. New head tests NOT RUN at preparation. Ruleset 27825915 requires CI verification gate and CI policy and diff validation, zero mandatory approvals, up-to-date branch, resolved threads; no ruleset change/bypass. F6-01A remains 5/5; fix same PR only, no release/deploy. F5 and manual visual/AT evidence remain open.

**30 November 2026 — F6-01A final-attempt development candidate (4/5 opened):** #138 merged at `0615b90668b2c33b4d6c989013cc1f20b9860008`; [exact-head full CI](https://github.com/Rofikali/imgengine/actions/runs/46426415745) attempt 2 passed all 12 jobs; #137 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46425616838) succeeded. #138 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46433551592) in progress at inspection. GOV-FREE-SCOPE-01 ledger 4/5, F6-01A 4/5 until next PR actually opened. Candidate restores the five homepage palette roles as scoped `--free-home-*` variables in existing `free-static/pages/landing.vue`; values, markup, route and behavior preserved. Shared tokens.css and app.vue deliberately unchanged because shared consumers require broader frontend verification. Source round-trip verified; static browser spec adds computed description/focus/background/border/restoration assertions. Candidate build/browser/CI NOT RUN. No new route, dependency, folder move, API, upload, native code, deploy or cost. F5 live provenance/account/legal/owner gates remain open.

Acceptance: retain all #137 palette assertions, assert description rgb(192, 207, 226), focused surface rgb(24, 44, 72), focused border rgb(137, 182, 255), restored normal surface rgb(18, 33, 57). Test across four profiles; manual screenshots and assistive technology remain separate evidence. No test count increase claimed.

**30 November 2026 — F6-01A / PR #137 scope repair (4/5):** Owner explicitly authorized GitHub source/docs/CI work and requires isolated Free-static verification. Prior candidate `3ec42ea06c9ba9ee468708bcec9476d5aed048fd` retained in branch history; full CI [46422536353](https://github.com/Rofikali/imgengine/actions/runs/46422536353) selected `shared-policy-unknown-or-high-risk`, and unrelated Rust/Docker jobs failed downloading Ubuntu apt indexes. This same PR now contains only the already-allowlisted static browser spec and planning docs; five-token implementation, new standalone HLD and machine ledger changes are deferred, not merged or discarded. Record attempt #137 (fourth) in this manual checkpoint; machine ledger needs later reconciliation. Exact-head CI NOT RUN at preparation. F5 disposition remains open; no release/deploy.

Add palette baseline assertions to existing five-tool homepage journey; no new browser cases, no changes to production source. Assert five card surfaces, border, and trust-panel surface before navigation. Intentional theme changes require reviewed baseline updates and contrast checks. Runtime verification pending.

30 November · The owner reports successful screen-reader use, Tab/Space/Escape navigation, and visible controls and focus at 200% and 400% zoom on the corrected Free preview. Browser and screen-reader names and versions were unspecified. The owner authorized this batch for integration review.

Automated verification completed for corrected artifact `fc28e011…`: 244 cases passed across four profiles, including editor reflow at 320 CSS pixels. Owner observations for keyboard, screen reader and 200%/400% zoom are pending.

## F6 batch walkthrough for candidate `a219bb4`

Record the actual source SHA, static tree hash, browser, assistive technology and zoom level with each observation. All entries below await execution.

| Activity | Evidence to record |
| --- | --- |
| Keyboard navigation | Tab from the skip link into main content. Open Products and Tools with Space, reach Resize with Tab, close with Escape and record where focus lands. Follow Products → Free from an editor. |
| Screen reader | Record the announced landmark names, disclosure state, file input label, progress message and validation alert. Use a synthetic image and observe focus after Remove image. |
| Zoom and reflow | At 200% and 400% desktop zoom, inspect the header, open menus, editor controls and footer. Record clipped controls, horizontal scrolling or obscured focus. |
| Route measurements | Collect one cold-page record for each of 11 routes on each of four profiles. Compare the nine established routes under matching conditions. Establish initial values for About and Contact. Record unavailable historical CSS/JS splits as missing. |
| Verification handoff | Record the audit conclusion, static hash, typecheck, units, four browser process outcomes and any failing case. Associate each repair and rerun with its source revision. |

At 320 CSS pixels, Space opens each header disclosure, opening Tools closes Products, Tab reaches Resize and Escape returns focus to Tools. Coverage is queued for the consolidated run.

F6-07 adds a horizontal overflow assertion at 320 CSS pixels for all eleven Free routes and for both open homepage disclosures. Runtime and manual accessibility evidence are pending.

**Current checkpoint — 27 November 2026, F6-00 synthetic route baseline:** #132 merged as `bbb99511867bccc579dad21d2f40e72307603b1b`, [PR CI 45979999252](https://github.com/Rofikali/imgengine/actions/runs/45979999252) passed; #131 merged-main CI 45979597557 passed. #132 merged-main CI 45991316023 still running at inspection. CI-EFF-01 five opened attempts #128–#132 exhausted; no sixth CI-EFF PR. Independent F6-00 baseline change adds synthetic browser navigation/asset/layout measurements to the nine existing static-route tests (no new test or shard, no production code). The expected trusted selection is two frontend jobs and three always-on jobs, seven skipped; actual selection and measurement NOT RUN at preparation. Record exact source/run, all profiles and results; do not claim field CWV, CDN transfer, mobile memory, performance gains or release. Owner-reported live Workers URL inaccessible again; F5 hosting/provenance/cost/legal evidence remains open. No shell migration or Products dropdown until prerequisite disposition. Existing five Free tools and nine routes unchanged. #131 included F6-00 baseline docs (conservatively fourth attempt); this independent F6-00 candidate is the fifth at most once PR assigned. Reconcile numeric ledger at next eligible broader checkpoint; do not edit its non-allowlisted path to trigger unrelated CI on this isolated change. No new service, dependency, paid feature or C/Rust/Wasm work.


**Owner directive — 27 November 2026, Free-only execution (supersedes older broad development-test instructions):** All agents and engineers working on IMGENGINE Free must install, build, run and test only its browser-local Nuxt/Vue/TypeScript/JavaScript/HTML/CSS/Canvas/Worker dependencies and frontend verification. Do not run C/C17, ABI, Rust/FFI, WASM, native sanitizers/fuzz, SaaS backend, Pro/Studio processing, database or unrelated infrastructure for ordinary isolated Free development. Reusable Free/Pro/Studio visual UI is permitted; paid/runtime logic is not. Keep required policy/doc-sync/aggregate checks, frontend security/license audit, static build/allowlist/CSP/no-upload/privacy, typecheck, applicable units and browser/accessibility coverage. Shared runtime/API/native/dependency/security/CI policy changes and ambiguous diffs require impact assessment and applicable broader gates; no bypass or false PASS. Current merged selector recognizes only three exact modified Free presentation paths; main push and merge queue still force full CI, and PR #131 selected full because test configuration/scripts and engineering policy docs are not approved narrow paths. This is a known mismatch, not a claim of implemented wider selection. After repairing and integrating #131, next bounded CI task is to extend exact verified Free-only scope to isolated new UI, tests, CSS and local browser tools, and design trusted previous-main diff classification for ordinary Free-only main pushes, with conservative full fallback and independent exact-artifact Free release verification. No policy rollout before tests and owner review; no production deployment, spending or weakening required checks.

**PR #131 correction:** Exact previous head `07c6d76df515e1fa2b7ee7419d84fd5b823611b1`, [policy job 140432993303](https://github.com/Rofikali/imgengine/actions/runs/45977554584/job/140432993303): 121/121 policy tests and doc-sync passed; git diff --check failed for trailing whitespace on line 7 of the F6 shared UI roadmap and acceptance matrix. Remove those trailing spaces, record this owner scope clarification in the same PR, retain all other candidate changes. New head CI NOT RUN at preparation; no new feature PR or branch. Main #130 post-merge CI was in progress at inspection. Parallel experiment unverified.

**Current checkpoint — 27 November 2026 (supersedes dated status below):** #130 merged as `92703496208572f1ff07ec1cedb065bcf9b5b8af`; exact PR head `a5908eca8a8d14806a8754791a3cd77ea42dfefa` passed 12/12 in [CI 45974115518](https://github.com/Rofikali/imgengine/actions/runs/45974115518). Head-to-merge comparison has no changed files; [main CI 45976692568](https://github.com/Rofikali/imgengine/actions/runs/45976692568) was still running at inspection. Isolated Free-only execution remains unproven by an eligible later PR. #128/#129 already merged; do not reopen them. F5 live retrieval failed again; no live TLS/headers, artifact provenance, account costs or release approval verified. F6-00 bundle evidence is partial; shell migration remains gated. The owner's approved Products disclosure / shared Free-Pro-Studio UI requirement is staged as F6-02B and UI-PLATFORM-01, not a paid feature. Preserve the five Free tools and scope; no new PR until a coherent eligible integration batch. Domain, finance and monetization remain deferred.

### Owner-approved Products disclosure and shared UI (F6-02B / UI-PLATFORM-01)

Use existing Nuxt/Vue/TypeScript/native CSS. Introduce a typed product/navigation configuration only where needed, with Free active and Pro/Studio clearly marked Planned, non-links until real approved destinations exist. Reuse semantic tokens, shell/header/navbar/footer, editor primitives, buttons/forms and status components; keep feature logic, entitlements, processing, release artifacts and product privacy boundaries separate. No fake routes, subscriptions, new server, C/Rust/Wasm, external font or new dependency. Do not introduce a Nuxt Layer or package until a second actual consumer justifies extraction. Preserve native Tools disclosure, five tool routes, nine-route static allowlist unless separately approved, no-upload, CSP and existing server-backed consumers. Verify keyboard Enter/Space/Tab/Escape and focus restoration, touch, zoom/reflow, accessible labels/current product, no dead links or extra network requests, existing four browser profiles and static artifacts. Shared paths retain dependency-aware broader CI; only exact eligible Free paths use the isolated lane. Owner approved frontend roadmap including later optional local features; new tool routes require separate version scope and acceptance, not additions to Free v1.0.0. No deployment/spend approval.


**Owner directive — 27 November, Free frontend only / serial integration:** `go ahead` is the only continuation shortcut; next.md remains the live board. Resolve/verify the one active PR and obtain required owner merge before advancing; maximum five opened attempts per stable feature, same-PR fixes consume no new slot. #128 merged 4d25bf5; #129 merged 74b4eed (12/12 CI run 45971678620); #130 is the sole active F6 integration, reconciled with repaired main. Do not modify/test unrelated Pro, Studio, C17, ABI, Rust, FFI, database or infra during Free-only work. Candidate selector restricts Free-only submode to three existing Free presentation paths plus known docs; shared/unknown/security/config/dependency changes retain broader gates. Preserve Free static build, full browser matrix, privacy/CSP/404, security/license, relevant units and shared TS compile checks. Main/merge queue/full release verification and owner approvals unchanged. See [Free scope policy](IMGENGINE_FREE_FRONTEND_TEST_SCOPE.md) and [five-step policy](IMGENGINE_FIVE_STEP_CONTINUATION_POLICY.md). Candidate NOT RUN; no deployment. Domain, finance and monetization deferred.

**F6-00 — CI evidence wiring candidate (27 November):** Add measurement fixture execution to the existing Nuxt verification job and retain a detached JSON asset inventory from the already-built, audited Free static distribution in the existing browser job. No new build, dependency, browser matrix or job; no timing or measured bundle-size claim yet. PR #128 exact head 95b85f0 remains untouched during its [integration run](https://github.com/Rofikali/imgengine/actions/runs/45969914525). New dependent branch changes are NOT RUN, NOT MERGED. See [baseline and measurement procedure](IMGENGINE_FRONTEND_F6_BASELINE_AND_TOKENS.md). F5 release reconciliation, existing gates and owner approvals remain binding.

**F6-00 measurement preparation — 27 November:** PR #127 merged as cfb7886; PR #128 head 95b85f0 is under integration CI ([run 45969914525](https://github.com/Rofikali/imgengine/actions/runs/45969914525)). Prepare a dependent, non-PR development branch with read-only compiled asset sizing and fixtures; do not disturb active CI. No dependencies or workflow changes. Tests and actual artifact measurements NOT RUN. See [baseline and tokens](IMGENGINE_FRONTEND_F6_BASELINE_AND_TOKENS.md). F5 live host retrieval returned DisabledError; release/hosting verification and owner approvals remain open. No further shell/layout migration until F5 disposition and required baseline.

**F6-00 / F6-01A — 27 November, development candidate:** PR #127 head 9937aee passed all 12 jobs ([run 45967764812](https://github.com/Rofikali/imgengine/actions/runs/45967764812)); owner merge pending. Source-only baseline and first seven shared palette/font tokens prepared on separate batched development branch; static CSS value round-trip checked, browser/build tests NOT RUN for this candidate. See [baseline and tokens](IMGENGINE_FRONTEND_F6_BASELINE_AND_TOKENS.md). F5 live reconciliation remains open (live URL retrieval unavailable); do not deploy or claim release. Preserve all routes, HTML, privacy, CSP, runtime and processing behavior. Full candidate CI and baseline runtime metrics outstanding; no new dependencies or spending.

**Owner priority override — 27 November:** Execute original phases 1 → 2 → 3 → 5 → 8 first (live safety reconciliation, shared frontend, website/editor UX, hostname-independent performance/SEO/accessibility, and reusable Free/Pro/Studio UI foundation). Move original phases 4 → 6 → 7 to the bottom (custom domain, finance/marketing, monetization). Domain ownership is not confirmed; use the existing hostname for approved development/verification. Do not select DOM, commercial FIN/MKT or MON work on ordinary `go ahead` (sole manual continuation keyword) until the owner reopens it. Hostname-dependent canonical/sitemap/redirect/Search Console work waits for the permanent hostname. Existing F5 security, billing safety, approvals and cost controls still apply; no paid product implementation or speculative package extraction is implied by shared UI work.

**27 November extension:** [Shared UI/domain/monetization roadmap](IMGENGINE_F6_SHARED_UI_DOMAIN_MONETIZATION_ROADMAP.md) supplies additional work-package exit evidence: shared-shell regression, native disclosure accessibility, explicit static route additions, compiled-output/CSP/no-upload checks, baseline-relative compressed CSS/JS, hostname/TLS/redirect/rollback, and isolated monetization review. No new test pass claimed. Existing F5/F6 gates remain mandatory.

**Status:** PLANNED TEST CONTRACT / NO F6 CODE OR TEST RUN CLAIMED (2026-11-19). Governing strategy: [Frontend Excellence Program](IMGENGINE_FRONTEND_EXCELLENCE_PROGRAM_F6.md). Binding instructions: [root AGENTS](../AGENTS.md), [frontend AGENTS](../imgengine-saas/frontend/AGENTS.md), [live next.md](../next.md). Existing [F2c 12-category requirements](FRONTEND_F2C_CI_QUALITY_GATES.md) and [Free v1 F5 release checklist](MVP_RELEASE_CHECKLIST.md) are independent; this matrix **does not postpone, replace or weaken either**.

## 1. Evidence record (one row per feature/PR)

Use this compact format; no invented green checkmarks.

| Required field | Record |
| --- | --- |
| F6 ID and exact scope | F6-XX, customer job, path(s), before/after behavior |
| Evidence | PR URL, base SHA, exact head SHA, CI workflow/run URL and timestamp |
| Environment | Browser/version, OS, device class, CPU/memory when meaningful; Node/pnpm/toolchain from lockfile |
| Fixtures | Synthetic filenames/description, dimensions, codec, relevant privacy/EXIF/alpha/bomb/corruption cases |
| Focused checks | Unit, Nuxt typecheck/build, E2E browsers, accessibility, privacy, applicable security |
| Performance | Baseline/candidate SHAs; cold/warm; p50/p95/p99 where significant; transfer, memory and output parity |
| Reporting states | PASS / FAIL / NOT_RUN / N/A + reason for each applicable gate |
| Product/business | Activation/saved time/cost impact or UNKNOWN; data retention/consent review |
| Owner decision | Reviewers, risks, rollback, next change, release decision independent from PR merge |

For documentation-only PRs, link consistency, scope and status truthfulness are in scope. Do **not** run or claim C/Rust sanitizers as a docs-only test. Required GitHub CI still applies to the PR. Shared native/FFI changes require their own ABI/sanitizer/fuzz matrix; API/server changes require Rust/host evidence.

## 2. Milestone acceptance matrix

| Milestone | Mandatory tangible output | Minimum acceptance/evidence | Blocking failure |
| --- | --- | --- | --- |
| **F6-00 Baseline** | Route/component/dependency inventory, source-backed risk register and baseline report | Exact SHA and supported-device/browser matrix, observed tool flow, Lighthouse/lab conditions vs real field data, tests present/missing, privacy/security status, prioritization | Invented bundle/CWV or claiming present tests cover missing E2E |
| **F6-01 Design system** | Token spec and reusable components using existing stack first | Contrast, visible focus, zoom/reflow, reduced motion, component-state tests, documentation, reviewed screenshots and rollback | Inaccessible buttons/dialogs or global regressions |
| **F6-02 Navbar/layout** | Responsive accessible route discovery, footer, mobile menu | Keyboard open/escape/focus return, touch, route navigation, active state, no broken URLs, CLS checks | Navigation inaccessible or dead links disguised as paid products |
| **F6-03 Tool UX** | Uniform file choose/drag-drop, preview, errors, reset/export/cancel | All five tools retain output correctness, limits, object URL/Worker cleanup, mobile/keyboard tests, observed download success and no-upload network capture | Uploaded image bytes, stale result after cancel, incorrect export |
| **F6-04 SEO** | Crawlable five real pages, unique truthful titles, canonical, sitemap/robots and links | Inspect built/rendered HTML, status codes/canonical, structured-data validity where used, content reviewed and tool accessible | Thin or misleading pages, canonical/index mismatch, dead routes |
| **F6-05 Speed/memory** | Reproducible browser process and transfer benchmark | Device/network/fixture definitions; warm and cold; p50/p95/p99 when sample size supports; peak memory where measurable; output/fidelity parity, error and cancel paths | Faster but lower-fidelity or memory/privacy regression |
| **F6-06 Worker/Wasm ADR** | A/B/C (optional D) prototype evidence + adopt/reject decision | Compare native browser, Worker, targeted Rust/Wasm and optional C→Wasm, cold/warm total latency, copies, bundle, memory, mobile, security, parity, ongoing cost | Unmeasured Wasm commitment or silent server fallback |
| **F6-07 Dev tooling** | Reviewed CI/additive test workflow and stable fixtures | Existing seven jobs preserved; Playwright cross-browser, privacy/negative and axe; visual baseline reviewed; flake response and test runtime recorded | Bypassed required jobs, false PASS or unbounded flaky checks |
| **F6-08 Metrics** | Privacy/consent ADR, event dictionary, retention plan and minimal implementation proposal | No image bytes/metadata/filename/customer IDs in events; consent/legal checks where needed, no third-party leakage, opt-out; aggregation accuracy | Unconsented sensitive telemetry or unapproved provider |
| **F6-09 i18n/SEO growth** | Demand-supported locale/content experiment | Native reviewer/translations, locale redirects/canonical/hreflang when applicable, useful content, no mass doorway pages | Inaccurate regulatory photo claims or copied/keyword spam |
| **F6-10 Free v1.x release** | Specific release candidate and owner go/no-go | All selected mandatory F6 child gates and core Free privacy/security checks pass at exact SHA; documented rollback/live verification; no known production-blocking exception | Treating merged PR, local browser or docs as proof of public release |

**Note:** F6-07 is an extension, not a reason to delay minimum F5 browser/privacy/accessibility tests. F6-06 is **conditional**: an evidence-backed decision to remain on browser APIs is a legitimate PASS for the ADR, not a missing feature.

## 3. Page and navigation contract

Target information architecture for planning (confirm actual existing routes before change): \`/\`, \`/resize-image\`, \`/crop-image\`, \`/compress-image\`, \`/rotate-image\`, \`/convert-image\`. Each must have a functional tool or accurately labeled future state, a single useful H1, unique metadata, meaningful instructions, supported formats and limitations, linkable help and a simple privacy statement. No forced account for Free. No indexable fabricated Pro/API/Studio functionality.

Navbar and dropdown must preserve keyboard focus, Escape behavior, meaningful labels, actual internal links, screen-reader reading order, sufficient contrast and responsive reflow. Hero visuals must not displace core tool interaction or create excessive layout shifts. Footer needs real contact/privacy/terms/support information where applicable, not invented business details.

## 4. Latency and memory measurements

**Published UX target candidates** (industry guidance, not measured IMGENGINE): LCP ≤2.5 s, INP ≤200 ms, CLS ≤0.1 at field p75 for sufficiently represented sessions. Explicitly label lab vs field, sample size and representativeness. Avoid setting mandatory source-agnostic byte or millisecond numbers before a baseline.

| Measure | Start → stop | Include in report |
| --- | --- | --- |
| Route usability | Navigation → interactive upload controls | Cold/warm cache, JS/CSS transfer, network/device |
| Decode | User selects a fixture → validated decoded pixels | Format, image dimensions, peak allocation, invalid path |
| Preview | Decode complete → visible updated preview | UI blocking/long tasks, memory |
| Export E2E | File selection → verified downloadable result | Decode/process/encode/preview/export, p50/p95/p99 |
| Worker | Worker create → ready; message send → result | Startup, serialization/transfer, abort/restart cleanup |
| Wasm | Module download → compiled/initialized; warm processing | Bundle + compile cost, runtime, boundary copies, memory |
| Repeated runs | N selected/cancelled/replaced fixtures | Object URLs, Workers, peak memory trend, leaks/OOM |

Use synthetic input under/at/over limits and representative quality/crop/format cases. Detect impossible memory measurement rather than calling unavailable browser heap telemetry zero. Verify actual output bytes, dimensions and color/alpha/EXIF behavior; no unsafe performance speed shortcuts.

## 5. Security/privacy and browser matrix

- **File controls:** byte/pixel/axis/output ceilings, extension ≠ trusted content, source validation and clear rejection, decompression-bomb and corrupted-source negative tests.
- **Privacy controls:** capture fetch/XHR/beacon/forms and potential third-party calls using synthetic canaries; ensure **no photo bytes, filenames or EXIF** travel to application API, analytics, logs, storage, caches or network on success/failure/cancellation.
- **Lifecycle controls:** ImageBitmap/Worker/object URL revocation, stale-result suppression, abort/route-change/replace/rapid-click races, memory cleanup and explicit unsupported-browser behavior.
- **Supply chain:** pinned dependency manifests, production audit, license/provenance, CSP and trusted third-party script review; the time-limited picomatch exception is **non-production only** and needs fresh status review at launch.
- **Accessibility/browser controls:** Chromium, Firefox, WebKit where supported by tested pipeline, representative low-end Android/mobile viewport, keyboard-only with focus/error announcements, at least manual assistive-technology review, reduced motion and high zoom.
- **Server boundary:** Nuxt/Rust proxy for separately approved server-backed product features is **not** a Free local processing fallback. Public Rust/C17 demands C-A0/P14 and relevant real-host security/network tests.

Every test gate is scoped: pure CSS change requires focused UI/browser/a11y checks plus mandatory CI, not automatic full native fuzz locally. Shared C/Rust/FFI changes require independent native ABI safety evidence.

## 6. Proposed F6 engineering PR template

~~~markdown
## F6-XX — customer outcome
Current next.md state; exact base/head SHA; affected routes/components/contracts.

### Evidence and baseline
Expected outcome; before/after UX; synthetic fixtures and browser/OS/device.

### Verification
- Unit: PASS/FAIL/NOT_RUN
- Typecheck/build: PASS/FAIL/NOT_RUN
- Browser E2E and privacy: PASS/FAIL/NOT_RUN
- Accessibility/manual keyboard: PASS/FAIL/NOT_RUN
- Security/dependency: PASS/FAIL/NOT_RUN
- SEO/performance (if relevant): PASS/FAIL/NOT_RUN
- Required GitHub CI seven jobs: PASS/FAIL/NOT_RUN
- Native/Rust checks when shared contracts changed: PASS/FAIL/NOT_RUN/N/A + why

### Economics, risk, rollback
User task success, engineering/CDN/support cost if measured; data-handling risk;
known defects, rollback trigger and steps.

### State / human decision
Feature PR proposed/merged? Product still NOT RELEASED unless separately signed off.
Update next.md and affected canonical docs; next READY task must be rechecked.
~~~

## 7. Recommended independent F6 discovery order

After F5 actual release, **F6-00** audit first. Then pick the highest measured customer pain: typically F6-01/F6-02/F6-03 for interaction, F6-04 for discoverability, F6-05 for measurable latency, and F6-07 for durable tests. Evaluate F6-06 **only after a measured processing bottleneck**. Analytics/i18n follow privacy/legal/demand review. Preserve distinct release and commercial approval for Pro/Studio/API/SDK/Desktop; do not assume a prettier Free UI implies entitlement/payment readiness.
