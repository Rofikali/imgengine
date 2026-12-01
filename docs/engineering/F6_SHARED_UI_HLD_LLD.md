# F6 shared UI HLD/LLD — incremental Free-first boundary

**1 December 2026 — #144 merged / F6-03A acceptance follow-up:** #144 merged at `f669f50fc208f843231de3365f83bc271784ef72`; [exact-head full CI](https://github.com/Rofikali/imgengine/actions/runs/46562621812) passed all 12 jobs, and browser logs confirm desktop/mobile Chromium, Firefox and WebKit static matrices passed. The owner-approved completion-based delivery policy and schema-v2 ledger without a PR limit are on main. [Post-merge CI](https://github.com/Rofikali/imgengine/actions/runs/46564580266) is still in progress at inspection; do not equate PR success with main success. Reconcile F6-03A PARTIAL: shared picker integrated across five editors, acceptance follow-up extends existing Resize lifetime case with empty/text-only drops preserving exact source/result URLs and resource counts, malformed single-file drop rejected by existing decoder guard, cleanup and valid-drop recovery. No change to picker production code, runner, count, test timeouts, security policy, dependencies, new paths or native/API code. This exercises the shared picker via its existing Resize consumer; it does not claim new per-tool malformed-drop evidence. Existing other-editor lifecycle checks remain. Candidate runtime NOT RUN; manual OS file drop, assistive technology and F5 release evidence remain separate. No deployment or spend.

Boundary evidence: picker admits one File but does not trust its MIME label; existing decoder owns validity checks. Empty and non-file transfers are ignored, invalid admitted file replaces/reset old state by existing contract, valid recovery does not reload. Test-only changes in existing lifecycle spec; rollback by reverting that test delta.

**1 December 2026 — binding owner amendment:** [Completion-based delivery](../IMGENGINE_FIVE_STEP_CONTINUATION_POLICY.md) replaces the former numerical PR ceiling and mandatory five-step procedure. Continue the same stable feature until acceptance evidence is complete; fix the active PR first, retain one active integration PR, actual PR history, scoped tests, review and post-merge evidence. No quota, exhaustion rule, forced feature switch or artificial PR splitting. All dated cap-based instructions below are historical and non-operative. Finite resource, test, cost, privacy and security limits and separate release approvals remain binding. PR #144 remains the active shared file-picker integration; its policy job failed on whitespace, not the 131 policy fixtures. New head CI pending. No deployment or paid product work.

**1 December 2026 — current PR #144 integration:** [PR #144](https://github.com/Rofikali/imgengine/pull/144) opened as the third F6-03A attempt (3/5). #143 main CI passed. Owner go-ahead accepted the disclosed one-time full postmerge CI for the new component and test-helper paths; no selector/ruleset change. Shared local picker covers all five editors; preflight preserved the locked 61-case matrix by adding lifecycle assertions rather than five standalone tests. Exact-head normal/static frontend CI pending; do not merge unless eligible. F5 and manual visual/AT evidence remain open; no production deploy, paid product or spend.

**1 December 2026 — shared picker integration preflight:** #143 [post-merge CI](https://github.com/Rofikali/imgengine/actions/runs/46556974904) passed. Owner `go ahead` accepted the previously disclosed one-time full postmerge verification for new component paths. Actual trusted runner `run-free-static-browser-matrix.mjs` locks 61 tests per Firefox/WebKit profile; do not increase test count without reviewing shard policy. Replace the five proposed standalone cases with equivalent drop assertions inside existing lifecycle tests: resize retains its merged coverage; crop/compress/rotate/convert reuse a small dedicated browser helper after native selection/removal (hydrated input), verifying empty-state rejection, one-file admission, multi-file rejection preserving URL, cleanup/focus/no HTTP mutation. Each asserts zero retained URLs after removal. No runner/config/timeout/security assertion changes. The new component and test-helper paths mean one-time full main CI under trusted policy; PR selects both frontend modes, seven unrelated jobs expected skipped. F6-03A remains 2/5 until an actual PR opens. Candidate runtime NOT RUN. No deployment or spending; F5/manual visual/AT remain open.

**1 December 2026 — #143 merged / F6-03A shared picker candidate:** #143 merged at `87c5291b4303fc85e73a0403f66c34a862e37175`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46555224780) passed five required jobs and skipped seven unrelated. #142 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46553603439) passed. #143 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46556974904) remains in progress at inspection. Reconcile F6-03A PARTIAL 2/5, F6-02B PARTIAL 3/5. Five actual consumers justify extraction of `components/free/FreeLocalFilePicker.vue`: native labelled chooser/drop, common one-file admission, disabled/readiness guard, emit select/reject and exposed focus; each editor owns its processing/errors/reset/worker/URLs, no new file reads, network, dependencies or route. Preserve Convert hydration guard and Crop drag cleanup. Existing resize lifetime assertions retained; existing tool-navigation spec adds five parameterized selection/rejection/remove/focus/no-POST tests. Candidate runtime NOT RUN. PR selector selects normal and static frontend modes; new component path triggers full postmerge main CI under trusted policy (`main-path-not-reviewed`). Do not weaken policy, disguise files or open integration until current main CI passes and owner explicitly accepts one-time full postmerge verification or approves separate governance review. No deployment, spending, native/API or paid product changes.

LLD: shared component owns admission and native input focus only; `inputId` establishes accessible label/help binding, `disabled` preserves readiness, typed `select` and `reject` events deliver File or bounded error text, no parser or resource ownership. Parent clears picker error on admitted selection/remove and retains own processing composable. Empty/text drops ignored, multiple files rejected before decode, existing source retained. Roll back component and five adapters/spec together. New path justified by five real consumers, not speculative package.

**1 December 2026 — #142 merged / F6-03A file-picker pilot candidate:** #142 merged at `e85803a99ce226d3b25e199e55ecf0686452c508`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46479898119) passed five required jobs, seven unrelated skipped. #141 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46478628936) passed. #142 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46553603439) selected Free-only; policy/frontend passed, browser/gate pending at inspection. Reconcile F6-02B PARTIAL 3/5, F6-02D PARTIAL 3/5, F6-01A exhausted 5/5. Existing F6-03A (1/5 opened) candidate implements resize-only native file chooser plus local drag/drop region, one-file admission, accessible instructions and multi-file rejection preserving current source/output. Native input remains visible and keyboard accessible; existing select/reset/resource/validation/Worker paths unchanged; picker-local rejection does not read files or reset processing. Existing resize browser lifetime test adds simulated multi-file and single-file drops, checks retained output, URL/Worker cleanup and source dimensions. Candidate runtime NOT RUN. Shared resize route also serves normal frontend, so expect both frontend verification modes (`free_only=false`), seven unrelated jobs skipped; no CI scope change, new path, dependency, native/API, paid product, deployment or spending. F5/manual visual/AT gates remain open.

Picker pilot LLD: native labelled file input is the primary accessible control; optional drop region passes exactly one File into existing select, no direct file reads, URL ownership or network code in the UI. Multi-file drops set a local alert and preserve the current job/result; empty/text drops do nothing. The existing composable remains owner of decode validation, cancellation, object URLs, Workers and generation tokens. Avoid shared extraction until second consumer requirements and CI impact are reviewed; rollback resize page/spec together.

**30 November 2026 — #141 merged / F6-02B responsive header candidate:** #141 merged at `22fb67586a20a446edf18e9c625cb5d40845085d`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46475994311) passed five jobs, seven unrelated skipped. The earlier WebKit full-load timeout did not recur; underlying cause remains unproven. [Main CI](https://github.com/Rofikali/imgengine/actions/runs/46478628936) selected Free-only, policy/frontend passed, browser/gate pending at inspection. Free-only business/PDF strategy is on main, no new product tools or monetization activated. Reconcile F6-02D PARTIAL 3/5; manual visual/AT and F5 disposition remain open. F6-01A exhausted 5/5. Existing F6-02B (2/5 opened) header candidate uses compact Tools navigation below 64rem and five desktop links at/above 64rem; preserves native details, keyboard/active-link behavior, routes, product availability and all existing assertions. Existing browser journey adds 800/1023/1024px navigation visibility and no horizontal overflow checks. No route, editor, shared stylesheet, dependency, native/API, policy, ruleset, deploy or spending changes. Candidate runtime NOT RUN.

Header layout: mobile-first visibility rules, compact native disclosure below 64rem, complete desktop links at and above 64rem, existing narrow wrap at 28rem. No new state, JS breakpoint listener, dependency or duplicated tool catalog. Roll back header/spec together.

**30 November 2026 — current owner direction / PR #141:** Owner approved documenting a Free-only business strategy with future browser-local PDF and printing utilities; defer Pro, Studio, SDK/Desktop and Developer API commercialization and implementation. No paid plan, ads, analytics, domain purchase, dependency, new route, production deployment or spending approved. Existing F5 safety/release and F6 quality gates remain. #140 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46471940920) passed. F6-02D third attempt #141 opened; [run 46472838136](https://github.com/Rofikali/imgengine/actions/runs/46472838136) passed scope, policy and frontend; seven unrelated jobs skipped. Browser matrix failed in existing desktop-WebKit /rotate-image CSP shard 34/61: full-load navigation exceeded 30s after HTTP 200, not the new homepage layout assertion. Cause unproven; remaining cases not credited. Keep full-load/CSP/privacy assertions and timeout unchanged; new head CI will reverify. If repeated, diagnose isolated WebKit/server lifecycle with evidence; no blanket retries, test omission, ruleset changes or false PASS. F6-02D 3/5; same PR only. F6-01A exhausted 5/5.

Future PDF tools require separate feature boundaries and bounded parser/writer/render contracts, not a new backend or speculative package. No unreviewed dependency, external fetch or file retention. See [Free-only commercial strategy](../IMGENGINE_COMMERCIAL_READINESS_AND_UNIT_ECONOMICS.md).

**30 November 2026 — #140 merged / F6-02D responsive homepage candidate:** #140 merged at `ba7c3fe4f9b75d8af9c9a2b282007e25c2078452`; [PR CI](https://github.com/Rofikali/imgengine/actions/runs/46469855057) passed five required jobs and skipped seven unrelated. #139 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46468843101) likewise passed. #140 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46471940920) selected Free-only, policy and frontend passed, browser/gate in progress at inspection. Reconcile actual F6-02D attempt #140 (2/5); F6-01A remains PARTIAL and exhausted at 5/5. Next candidate on existing Free landing/spec adds a product kicker, semantic tools heading, explicit responsive one/two/three-column grid at 40rem and 64rem, and aligned trust panel. Preserves existing five links, icons, palette, focus, privacy and no-upload contract; no new routes, libraries, folders, shared stylesheet, API, native code, CI policy, deploy or spend. Browser journey adds computed grid count and no-horizontal-overflow checks at 320/640/1024 CSS px, restores profile viewport before existing focus/palette/navigation assertions. Candidate runtime NOT RUN; no screenshot, speed or release claim.

LLD: layout belongs to the sole landing-page consumer; local scoped CSS controls one/two/three columns with minmax(0, 1fr) and viewport media queries, semantic headings remain native. No CSS framework or unnecessary abstraction. The existing tool catalog retains routes/icons and editor logic remains untouched. Revert landing/spec together for rollback.

**30 November 2026 — #139 merged / F6-02D next development candidate:** #139 merged at `5b3829613b9fe054dd78f8113db44e6a823dae8a`; [exact-head CI](https://github.com/Rofikali/imgengine/actions/runs/46466651548) passed five required jobs, seven unrelated skipped. [Post-merge CI](https://github.com/Rofikali/imgengine/actions/runs/46468843101) selected Free-only, frontend passed, browser/gate pending at inspection. F6-01A remains PARTIAL at exhausted 5/5 (local palette roles verified; broader theme/manual visual/AT and F5 disposition outstanding). No sixth attempt. GOV-FREE-SCOPE-01 4/5; actual selective PR proof passed. Independent existing F6-02D milestone (1/5 opened) adds five local decorative SVG tool icons through existing typed catalog and landing markup; preserves routes, text, link names, keyboard order, colors and image processing. Existing browser journey asserts visible decorative SVGs, path data and unchanged navigation/palette. Source review only; candidate runtime tests NOT RUN. No new assets, dependencies, directories, native/API code, upload, release, deployment or spending.

LLD: catalog owns static icon path strings; landing renders native inline SVG marked aria-hidden and focusable=false. No icon package, dynamic HTML, external asset, component abstraction or runtime fetch. Keep link text authoritative; preserve existing per-tool workflow ownership. Roll back by reverting catalog/landing/spec together.

**30 November 2026 — current integration checkpoint (supersedes earlier staged/pending notes):** #138 [post-merge CI](https://github.com/Rofikali/imgengine/actions/runs/46433551592) passed all 12 jobs on attempt 2. [Draft PR #139](https://github.com/Rofikali/imgengine/pull/139) opened for F6-01A, fifth/final recorded attempt (5/5); GOV-FREE-SCOPE-01 remains 4/5. Five local homepage palette roles and static computed-style checks are staged for review. Exact-head candidate CI pending; verify actual five selected jobs and seven skipped. No sixth attempt, deployment or release. F5 disposition, manual visual/AT evidence and broader theme acceptance remain open.

**30 November 2026 — F6-01A final-attempt development candidate (4/5 opened):** #138 merged at `0615b90668b2c33b4d6c989013cc1f20b9860008`; [exact-head full CI](https://github.com/Rofikali/imgengine/actions/runs/46426415745) attempt 2 passed all 12 jobs; #137 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46425616838) succeeded. #138 [main CI](https://github.com/Rofikali/imgengine/actions/runs/46433551592) in progress at inspection. GOV-FREE-SCOPE-01 ledger 4/5, F6-01A 4/5 until next PR actually opened. Candidate restores the five homepage palette roles as scoped `--free-home-*` variables in existing `free-static/pages/landing.vue`; values, markup, route and behavior preserved. Shared tokens.css and app.vue deliberately unchanged because shared consumers require broader frontend verification. Source round-trip verified; static browser spec adds computed description/focus/background/border/restoration assertions. Candidate build/browser/CI NOT RUN. No new route, dependency, folder move, API, upload, native code, deploy or cost. F5 live provenance/account/legal/owner gates remain open.

LLD: `landing.vue` owns its five Free-specific color roles on `.home`; descendants consume the custom properties. The existing seven global tokens remain the source for truly shared palette/font roles. No new global stylesheet or feature directory is needed. This is a reversible local design contract, not a completed theme system.

**30 November 2026 — #137 merged / GOV-FREE-SCOPE-01 development candidate:** PR #137 merged at `6ffe0347d7223a2f42db7a56dc1c470813d4c4f5`; [exact head CI](https://github.com/Rofikali/imgengine/actions/runs/46423558425) five succeeded, seven unrelated jobs skipped. Main run [46425616838](https://github.com/Rofikali/imgengine/actions/runs/46425616838) still running at inspection; seven unrelated jobs skipped. Palette baseline only; deferred token code remains in history. Reconcile #136 and #137 ledger; F6-01A 4/5, GOV-FREE-SCOPE-01 3/5 until a PR is actually opened. This branch candidate updates exact reviewed existing Free shell/config/landing paths and non-executable metadata paths, with selector fixtures. No product code moves, new dependencies, workflows, gate changes, deployment or cost. Candidate Node tests and CI NOT RUN. Do not open policy PR until owner explicitly accepts one-time full trusted-base verification; ordinary Free work remains static-only.

## Proposed professional folder layout (incremental, not a migration)

```text
imgengine-saas/frontend/
  app.vue                       # existing shared composition root
  pages/                        # thin Nuxt route adapters (retain paths)
  free-static/
    config/                     # typed navigation and product availability
    site/                       # header, footer, notice contact
    pages/                      # landing and information views
    empty-server/               # existing static build isolation; never runtime code
    features/                   # proposed only after approved extraction
      photo-sheet/              # future separate scope: geometry, editor, render
  components/free/              # compatible editor presentation only
  assets/css/                   # shared semantic design tokens
  composables/                  # existing operation lifecycle controllers
  utils/                        # pure geometry, validation and image processing
  workers/                      # bounded local execution
  server/api/                   # existing server-backed routes, excluded from Free
  tests/browser/                # existing browser fixtures and privacy gates
  scripts/                      # artifact preparation, validation and test runners
infra/                          # existing separate Free Docker and integrated services
docs/engineering/              # HLD/LLD, activity, feature-attempt ledger
```

Keep Nuxt route discovery, component auto-imports, explicit imports, eleven static routes, true 404, CSP, no-upload and current processing behavior. Proposed feature folders are not created until they have a real consumer and stable ownership. Do not migrate shared local processing into Free-only merely to avoid tests. Avoid barrel exports across product boundaries, circular imports, speculative layers or a parallel frontend workspace. Folder moves, additions, deletions, configuration and runtime boundary changes require separately reviewed impact and applicable tests; unknown paths remain fail closed. One product feature at a time. Review DRY/KISS/YAGNI/SOLID, ownership, HLD/LLD, security, browser performance and business cost. Rollback by reverting a bounded extraction. The current policy candidate only reconciles existing paths; the future Photo Sheet Maker remains planned.

The shell keys FreeSiteHeader by route path. When the page changes, Vue mounts a header with fresh native disclosure state.

FreeToolLinks derives its current-path type from the tool catalog. CSS gap spaces adjacent links while their visible text supplies their accessible names.

The header owns narrow-width wrapping. Route-level browser checks measure reflow after the performance sample so historical viewport measurements remain comparable.

F6-05 measures route delivery in the browser test harness. One pass classifies same-origin asset requests and totals their encoded bytes by file type. The shell and editor components consume no measurement code.

`FreeEditorFeedback` renders the two strings supplied by each editor. The persistent status paragraph announces progress and the alert appears on error. Validation near individual inputs stays in the owning form.

Status: **F6-02C local implementation checkpoint, 29 November 2026.** This record governs incremental shared UI extraction. It does not create a package, Nuxt Layer, paid product, backend, route, entitlement or deployment.

## HLD

The Free static shell is composed from small presentation components and typed configuration:

```text
app.vue
 ├─ FreeSiteHeader ← tools.ts + products.ts
 ├─ NuxtPage      ← five independent browser-local workflows
 └─ FreeSiteFooter ← tools.ts + products.ts
```

`tools.ts` is the source of active five-tool paths. `products.ts` is the source of product availability: only Free is actionable; Pro and Studio are planned text. Tool processing, file lifecycle, validation, Worker execution, no-upload controls, notices and release artifacts remain owned by their existing modules.

The Free static implementation is physically organized by responsibility: `free-static/config/` owns immutable navigation data, `free-static/site/` owns shell presentation, and `free-static/pages/` owns route content. Imports are explicit at those boundaries; this avoids duplicate lists and framework-discovery coupling while keeping the structure small enough for a single Free application.

`components/free/FreeToolLinks.vue` is the first shared editor-adjacent component because it has five compatible consumers. It receives only the current route, derives alternatives from `config/tools.ts`, and owns no image state, file URL, Worker, validation, upload or download logic.

## LLD and design rules

- A shell component may render current navigation/configuration; it must not process an image, manage entitlement or fetch a remote product catalogue.
- Shared data is typed, immutable and dependency-free. This applies DRY to stable link/availability data without coupling distinct tool workflows.
- Use composition over inheritance: `app.vue` composes header, page and footer. Use semantic HTML, native `details` disclosures, `nav` labels and visible planned non-links.
- Keep single responsibility: header owns site/product discovery; footer owns supplementary links; tool pages own image-operation UX.
- Preserve open/closed behavior: no fake URLs, no external font/UI framework, no contact backend, no analytics request and no new static route.
- Extract a Nuxt Layer or internal package only after a second real consumer has compatible contracts, independent versioning/rollback needs and evidence that local components are insufficient.

## Proportional review ledger

| Lens | Applied control |
| --- | --- |
| L1–L3 | Semantic links/text, keyboard Escape/focus, typecheck, output and browser behavior |
| L4–L5 | Reuse typed tool/product configuration; preserve route/static/privacy contracts and four-browser checks |
| L6–L7 | Avoid premature platform packages; keep one brand with independently releasable future products |
| CISSP | Planned products have no actionable endpoint; no new trust boundary, external request, secret or customer-data flow |
| CCIE | Browser tests retain no-upload/network assertions; static links remain same-origin |
| Linux/SRE | Reproducible Ubuntu 24.04 Docker/Linux-volume verification; no service or deployment mutation |
| CA/MBA/management | No provider spend, billing, account or commercial claim; one bounded reversible component extraction with explicit rollback by reverting it |

## Acceptance and rollback

Every shell change requires static route/404/CSP verification, keyboard/mobile/reflow evidence, no-upload/privacy assertions and the applicable four-browser matrix. Roll back by reverting the bounded component/import/configuration commit; Free tools and independent routes remain intact.

## F6-02D landing-page boundary

The landing page remains the sole consumer of its privacy-orientation panel, so its semantic markup and native CSS stay co-located in `pages/landing.vue`. The panel makes only already-supported statements: browser-local processing, no account requirement and user-initiated download. L1-L3 review covers readable semantics and reflow; L4-L5 preserve five-card navigation and static/privacy contracts; L6-L7 reject a premature component abstraction. CISSP confirms no new data flow, CCIE confirms no new origin, Linux/SRE retains the reproducible browser runner, and CA/MBA/management confirms no commercial or provider commitment. Rollback is a one-file template/CSS revert.
