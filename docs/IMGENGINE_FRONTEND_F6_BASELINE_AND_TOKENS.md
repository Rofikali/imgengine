# F6-00 / F6-01A — source baseline and first design tokens

**F6-01A continuation candidate:** Extract five existing homepage color values into semantic tokens, preserving resolved values and all five tools. No dependency, markup, runtime, privacy, route or release change. Source substitution checked; Nuxt build/typecheck/browser/visual checks NOT RUN at preparation. F5 live/provenance/legal/account disposition and baseline acceptance remain open; draft integration only until those prerequisites are resolved. No new feature identifier or extra attempt budget.

Five added roles preserve original values exactly: `#122139`, `#354d6e`, `#182c48`, `#c0cfe2`, `#102038`. Historical measurements below remain historical. No new runtime or asset-size measurement claimed; compare cold/warm controlled samples, screenshot/reflow and fixed compressed asset inventory before claiming improvement.

## Consolidated local F6 run, 30 November

The corrected artifact `fc28e011…` produced 44 distinct route/profile records. Each cell gives DOMContentLoaded in milliseconds followed by encoded CSS and JS body bytes. The earlier CI table provides historical context for nine routes under different runner conditions. About and Contact have their first local observations here.

| Route | Desktop Chromium | Mobile Chromium | Firefox | WebKit |
| --- | ---: | ---: | ---: | ---: |
| `/` | 172.0 / 1431 / 198836 | 100.9 / 1431 / 198836 | 244.0 / 1431 / 198836 | 251.0 / 1443 / 198862 |
| `/resize-image` | 83.8 / 353 / 212018 | 91.4 / 353 / 212018 | 199.0 / 353 / 212018 | 189.0 / 375 / 212081 |
| `/crop-image` | 70.2 / 837 / 214300 | 72.3 / 837 / 214300 | 201.0 / 837 / 214300 | 171.0 / 860 / 214364 |
| `/compress-image` | 71.1 / 355 / 208711 | 104.9 / 355 / 208711 | 220.0 / 355 / 208711 | 143.0 / 377 / 208762 |
| `/rotate-image` | 74.7 / 564 / 211739 | 88.5 / 564 / 211739 | 258.0 / 564 / 211739 | 164.0 / 587 / 211802 |
| `/convert-image` | 71.4 / 354 / 207399 | 74.5 / 354 / 207399 | 325.0 / 354 / 207399 | 166.0 / 376 / 207438 |
| `/about` | 107.6 / 0 / 198490 | 70.7 / 0 / 198490 | 221.0 / 0 / 198490 | 158.0 / 0 / 198516 |
| `/contact` | 93.8 / 0 / 199012 | 70.7 / 0 / 199012 | 313.0 / 0 / 199012 | 151.0 / 0 / 199050 |
| `/privacy` | 105.5 / 0 / 200317 | 97.3 / 0 / 200317 | 233.0 / 0 / 200317 | 146.0 / 0 / 200355 |
| `/terms` | 104.1 / 0 / 199730 | 67.0 / 0 / 199730 | 214.0 / 0 / 199730 | 159.0 / 0 / 199768 |
| `/support` | 113.8 / 0 / 199426 | 68.0 / 0 / 199426 | 248.0 / 0 / 199426 | 159.0 / 0 / 199464 |

F6-05 adds `encodedBytes.css` and `encodedBytes.js` to each synthetic route/profile record. The harness sums Resource Timing `encodedBodySize` for same-origin CSS and JavaScript requests observed at sampling time. The sum retains the existing `assetEncodedBodyBytes` field. Compare only runs with matching server encoding. The detached asset inventory owns gzip and Brotli sizing under fixed settings. First per-kind measurements are pending.

## Measured static routes on merged main

The browser job at `69aad3afb53d427952c93d7dc2b65fa6f5a330d3` logged one navigation per route and profile. Times below are milliseconds from navigation start through the end of DOMContentLoaded on the CI static server, rounded to one decimal. All 36 documents fit the reported viewport width. These single observations support comparisons under the same test conditions. [Browser job 140515170351](https://github.com/Rofikali/imgengine/actions/runs/46001804676/job/140515170351)

| Route | Desktop Chromium | Mobile Chromium | Firefox | WebKit |
| --- | ---: | ---: | ---: | ---: |
| `/` | 68.8 | 67.8 | 142.0 | 99.0 |
| `/resize-image` | 64.3 | 65.9 | 145.0 | 93.0 |
| `/crop-image` | 65.6 | 66.1 | 155.0 | 97.0 |
| `/compress-image` | 56.6 | 61.5 | 175.0 | 103.0 |
| `/rotate-image` | 59.2 | 65.7 | 136.0 | 103.0 |
| `/convert-image` | 56.5 | 59.8 | 250.0 | 94.0 |
| `/privacy` | 56.3 | 65.9 | 168.0 | 107.0 |
| `/terms` | 54.2 | 59.9 | 226.0 | 103.0 |
| `/support` | 55.2 | 58.6 | 251.0 | 109.0 |

**Current checkpoint — 27 November 2026 (supersedes dated status below):** #130 merged as `92703496208572f1ff07ec1cedb065bcf9b5b8af`; exact PR head `a5908eca8a8d14806a8754791a3cd77ea42dfefa` passed 12/12 in [CI 45974115518](https://github.com/Rofikali/imgengine/actions/runs/45974115518). Head-to-merge comparison has no changed files; [main CI 45976692568](https://github.com/Rofikali/imgengine/actions/runs/45976692568) was still running at inspection. Isolated Free-only execution remains unproven by an eligible later PR. #128/#129 already merged; do not reopen them. F5 live retrieval failed again; no live TLS/headers, artifact provenance, account costs or release approval verified. F6-00 bundle evidence is partial; shell migration remains gated. The owner's approved Products disclosure / shared Free-Pro-Studio UI requirement is staged as F6-02B and UI-PLATFORM-01, not a paid feature. Preserve the five Free tools and scope; no new PR until a coherent eligible integration batch. Domain, finance and monetization remain deferred.

### F6-00 verified source-build evidence (partial)

PR #129 head `502cd4504104750c10b40bcd34745bf53460aaf3`, [browser job 140413431857](https://github.com/Rofikali/imgengine/actions/runs/45971678620/job/140413431857): 49 files, 378,266 raw bytes, static tree SHA-256 `ac6c368d7652f39f1f9c3ce0c0a1967c9a5034bec6793975f425a3a3f799c58d`; inventory artifact ID 15185118130 (ZIP 1,207 bytes, not transfer). Build log static client entry CSS 5.38 kB / 1.81 kB gzip; largest logged JS chunk CHhL_QWj.js 195.32 kB / 72.25 kB gzip (rounded Vite build output, not total route transfer, not current deployed bytes). Actual per-route network transfer, final inventory compressed breakdown, mobile memory, CWV, screenshots and accessibility baseline remain NOT RUN. Browser critical path ~611 s, normal matrix ~106 s, static matrix ~450 s (112 invocations); do not claim speedup. Next CI experiment after eligible integration: preserve full coverage and investigate isolated parallel execution with separate ports, output directories and logs; compare elapsed and runner minutes, fail on any selected failure. No workflow change in this checkpoint.


**Owner directive — 27 November, Free frontend only / serial integration:** `go ahead` is the only continuation shortcut; next.md remains the live board. Resolve/verify the one active PR and obtain required owner merge before advancing; maximum five opened attempts per stable feature, same-PR fixes consume no new slot. #128 merged 4d25bf5; #129 merged 74b4eed (12/12 CI run 45971678620); #130 is the sole active F6 integration, reconciled with repaired main. Do not modify/test unrelated Pro, Studio, C17, ABI, Rust, FFI, database or infra during Free-only work. Candidate selector restricts Free-only submode to three existing Free presentation paths plus known docs; shared/unknown/security/config/dependency changes retain broader gates. Preserve Free static build, full browser matrix, privacy/CSP/404, security/license, relevant units and shared TS compile checks. Main/merge queue/full release verification and owner approvals unchanged. See [Free scope policy](IMGENGINE_FREE_FRONTEND_TEST_SCOPE.md) and [five-step policy](IMGENGINE_FIVE_STEP_CONTINUATION_POLICY.md). Candidate NOT RUN; no deployment. Domain, finance and monetization deferred.

**27 November — resume-first correction, F6-00 / PR #129:** #128 exact head 95b85f0 passed 12/12 ([run 45969914525](https://github.com/Rofikali/imgengine/actions/runs/45969914525)); owner merge pending. #129 head 919fbef failed the measurement step ([job 140410107345](https://github.com/Rofikali/imgengine/actions/runs/45970668283/job/140410107345)): Git dubious ownership in Playwright container, then missing exact source SHA. Repair on existing #129 branch only: command-local trust for the exact GitHub checkout directory, separately check the obtained HEAD equals GITHUB_SHA before measuring. No wildcard/global trust or skipped tests. Candidate fix NOT RUN; CI must verify it. **Serial integration rule:** one active integration milestone/PR; resolve and verify its failures, then obtain required owner merge and reconcile dependent work before advancing. No new feature/branch/PR merely because CI is slow. Existing #130 is held until #128 and #129 are integrated; it must incorporate #129 repair and be retested. Five-PR ceiling is not a target; same-PR fixes consume no extra slot. Keep security and release gates; domain/commercial work deferred.

Verification: original Nuxt normal/static builds, first browser matrix and static/publication verifier passed in run 45970668283. Measurement failed; detached size artifact and final static browser matrix were skipped, aggregate failed. Re-run full selected CI on repaired head and require actual artifact and final browser results; no size values credited. Local runtime checks NOT RUN.

27 November 2026. F6-00 source inventory PARTIAL; F6-01A IMPLEMENTED development candidate, runtime verification NOT RUN. Base ab1112f0f1a014a3a93ebb8c2c614e70066d4114, includes unmerged CI-EFF-01 and roadmap. Main 1f57493bb0d0b6545bc03da12aed195bc5a87b1e. [PR #127](https://github.com/Rofikali/imgengine/pull/127) exact head 9937aeeeb80eec7f04e35a327f6800fd832f7108 [CI run 45967764812](https://github.com/Rofikali/imgengine/actions/runs/45967764812) passed all 12 jobs; this is evidence for that documentation PR only. PR #127 subsequently merged as cfb788635b8ff553794b90707c24d93946f93fdf; PR #128 is open at 95b85f0 and its CI remains in progress. No release/deploy authorization.

## Source baseline

| Component | Existing CSS characters | Candidate CSS characters | Substitutions |
| --- | ---: | ---: | ---: |
| app.vue | 4086 | 4249 | 12 |
| free-static/FreeSiteHeader.vue | 1253 | 1307 | 3 |
| free-static/landing.vue | 922 | 983 | 4 |

Only three inspected SFC style blocks, not entire frontend or compressed assets. New token sheet 350 characters. Nuxt 4.6.4 and Vue 3.5.44 direct production dependencies. Nine static routes including five tools, homepage and three notices. Global app CSS owns typography/form/notice/editor defaults, header scoped CSS owns navigation/mobile native disclosure, landing scoped CSS owns cards. Existing browser tests cover navigation, focus, no-upload, static routes, privacy notices and CSP. Actual compressed bundle, field/synthetic CWV, mobile peak memory, screen reader, visual regression and complete source inventory still NOT RUN. Do not infer faster runtime from token extraction.

## Candidate

Import one plain CSS token sheet from app.vue. Seven semantic custom properties for background, surface, text, muted text, accent, link/focus color and existing system fallback font stack. Replace exact literals only in the three SFC style blocks. No layout values, selectors, HTML, JS behavior, dependencies, routes, legal text, native/Rust code, server isolation or CSP changed. Intentionally leave distinct color values and additional token categories for later bounded work. No remote fonts or new requests. The original CSS style bodies are reconstructible byte-for-character from candidate values; static string round-trip verified for each block during preparation, not a browser equivalence test.

## Required verification before integration/release

Ubuntu 24.04 Docker only; locked install, pnpm test, typecheck, build, normal local-tool browser matrix, static build, verify:free-static, verify:free-publication-ready, full static browser matrix; compare computed token values, keyboard focus, desktop/mobile screenshots, and compressed CSS/JS baseline vs candidate. Full CI required because batch includes CI selector changes and new docs. Test commands NOT RUN for this candidate. Reconcile branch ancestry after #127 owner merge; do not skip tests or merge/deploy on ordinary go ahead. F5 owner-reported Workers URL could not be fetched by current browsing tool (DisabledError), so live HTTPS/CSP/provenance/billing remain unverified; no live changes. No F6 completion claim.

Cross-functional review: L1–L7 bounded reuse and separation of responsibilities; CISSP no new executable dependencies or trust boundary; CCIE no network change; Linux/SRE reproducible verification; CA/MBA/management no additional service or spending, no measured savings. Native/ABI, Rust, deployment and privacy contracts reviewed — no change. Domain, finance and monetization remain deferred.

## F6-00 compiled asset measurement candidate (27 November)

New dependency-free Node tool and fixture tests in frontend/scripts. Build in approved Ubuntu 24.04 Docker from the exact checked-out SHA, then run from frontend:

    node --test scripts/measure-free-static-assets.node-check.mjs
    pnpm run build:free-static
    node scripts/measure-free-static-assets.mjs .output/public "$(git rev-parse HEAD)"

Retain stdout as detached evidence outside public output. Audit static tree before/after measurement, record claimed source SHA (operator must independently verify build provenance), tree hash, Node/zlib/Brotli versions, file count, raw/gzip level 6/Brotli quality 5 totals and per-asset values. The totals cover the entire CSS/JS distribution, not initial-route transfer; compare matching environments and separately measure actual route requests/CWV. Missing assets, symlinks, invalid SHA and audit failures reject. Tests and measurements NOT RUN; no Docker available locally. Keep tool outside browser bundle and CI trigger unchanged. Reconcile branch after #128 owner merge; do not publish or bypass F5. L1–L7: explicit measurement contract; CISSP: existing static audit preserved; CCIE: estimated compression not network measurement; Linux/SRE: reproducible command; CA/MBA/management: no service cost or speedup claim. Native, ABI, Rust and release contracts unchanged.

## F6-00 CI integration preparation

The next candidate attaches the measurement fixture to existing frontend verification and runs measurement after existing static/publication checks, before the final static browser matrix. JSON stdout goes to RUNNER_TEMP, uploaded as imgengine-free-static-size-evidence for 14 days. No extra build or job. The source identifier is the actual checkout SHA (on PRs typically synthetic merge SHA, not PR head); the artifact is measurement evidence, not release provenance or approval. Positive audited fixture and forbidden-worker rejection added. All changes are NOT RUN until reviewed in Ubuntu CI; do not assert actual compression savings or performance. Existing matrix is 2 Chromium invocations plus 55 sequential isolated Firefox and 55 WebKit invocations (112 total); investigate actual per-shard durations and isolation history before proposing parallelism, do not reduce coverage or change shard count here. The current integration PR #128 remains untouched. Next: finish #128, reconcile this branch, open bounded integration PR, verify artifact and compare baseline. No production or billing change.
