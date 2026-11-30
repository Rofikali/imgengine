# F6 shared UI HLD/LLD — incremental Free-first boundary

**F6-01A continuation candidate:** Extract five existing homepage color values into semantic tokens, preserving resolved values and all five tools. No dependency, markup, runtime, privacy, route or release change. Source substitution checked; Nuxt build/typecheck/browser/visual checks NOT RUN at preparation. F5 live/provenance/legal/account disposition and baseline acceptance remain open; draft integration only until those prerequisites are resolved. No new feature identifier or extra attempt budget.

Extend existing token roles before introducing themes. Candidate homepage roles are tool-card surface, border, interactive surface, description and trust-panel surface. Future shared file picker emits selection only; per-tool workflow owns validation, decode, cancel, output and cleanup. Responsive workspace/preview primitives require compatible consumers and independent regression tests. Apply DRY, KISS, YAGNI, SOLID where beneficial, separation of concerns, composition, explicit resource ownership, secure-by-default fail-closed validation, accessibility and measured performance. Use risk-proportional HLD/LLD/ADR, DSA and source-backed patterns, not pattern quotas. Review L1 Junior through L7 Distinguished, CISSP, CCIE, Linux/SRE, CA/MBA and management. Synchronize four root documents plus relevant scoped records.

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
