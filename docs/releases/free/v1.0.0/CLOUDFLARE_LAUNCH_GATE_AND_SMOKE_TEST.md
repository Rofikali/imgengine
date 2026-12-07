# IMGENGINE Free v1.0.0 — Cloudflare launch gate and live smoke record

**Current decision: NO-GO / NOT DEPLOYED.** The owner selected a dedicated Workers Static Assets Worker `imgengine`, with only `https://imgengine.alirofikr.workers.dev` exposed for production and version previews off. Keep `white-tooth-f003` unchanged. This host choice does not authorize deployment. This current worksheet supersedes older Pages project/Direct Upload assumptions below; use the [Workers plan](WORKERS_STATIC_PUBLICATION_PLAN.md) and [A-to-Z procedure](HOST_ON_CLOUDFLARE_A_TO_Z.md).

Current main: `262ff02d5faad2f1b5ad48304776206279d50b86`; all 12 post-merge checks passed in [47806385094](https://github.com/Rofikali/imgengine/actions/runs/47806385094). Exact-main read-only preflight [47811318315](https://github.com/Rofikali/imgengine/actions/runs/47811318315) succeeded and produced candidate `16057387692`. Its local independent artifact verification is blocked because Docker Desktop's Linux engine is unavailable. Candidate is not independently verified or approved; this is not a freeze or release approval. Product remains nine browser-local tools and NOT RELEASED.

## Owner supplied account observations

On 6 December the owner reported Workers Free active, no payment method/invoices shown, Free entitlements, one Super Administrator with user MFA, no Pages project, and an existing separate `white-tooth-f003` Worker. Current-month Billable Usage showed “No data”; billing API returned 403. This is not a numeric zero bill. Account-wide MFA enforcement, recovery, token/OAuth inventory, some Cloudflare products and retention remain unavailable or unconfirmed. Observability returned no recent activity, which does not establish zero provider metadata processing. Retention was unavailable/not shown. Keep underlying screenshots and identifiers private.

| Account gate | Evidence required before GO | Current state |
|---|---|---|
| Free plan / accrued charges / billing access | Dated owner review of actual plan, subscriptions, invoices and usage; explain inaccessible 403 scope | PARTIAL; zero charges not established |
| Account MFA / recovery / memberships | Owner verifies account-wide enforcement, recovery readiness and least privilege | PARTIAL; individual MFA reported on |
| Existing services and logs | Inspect any unreadable resource/token inventories; document logging/analytics, retention and metadata disclosures | PARTIAL; no enabling changes |
| Target collision | Full account Worker list must show `imgengine` absent; fail closed if inventory cannot be read completely | Workflow check implemented; not executed |
| Production host | `imgengine.alirofikr.workers.dev` only; preview URLs disabled; no custom domain | Owner decision recorded; configuration candidate |

## Exact source and release approval

Record every value from the final candidate; do not infer it from this PR or older runs.

| Item | Current value/state |
|---|---|
| Product scope | IMGENGINE Free v1.0.0, nine browser-local tools |
| Canonical tag | `free-v1.0.0`; NOT CREATED; separate tag authorization required |
| Frozen exact source SHA | Not frozen. Candidate source: `262ff02d5faad2f1b5ad48304776206279d50b86` |
| Candidate run | Successful preflight [47811318315](https://github.com/Rofikali/imgengine/actions/runs/47811318315); artifact ID `16057387692`, 7-day retention; local independent verification BLOCKED (Docker unavailable). |
| Static archive SHA-256 / tree SHA-256 | Not independently verified; record only after Ubuntu Docker verification. |
| `wrangler.free-static.json` SHA-256 | Current candidate digest awaits local Docker verification; previous verified config SHA-256: `3e54209b93eaa487f54b74e1d1b7e86e891722866b41813d2aef70b22f1f05b7` |
| SBOM / third-party license evidence | Preflight generated CycloneDX and bundled third-party license evidence; local artifact verification is blocked and independent review remains pending |
| Seven detached review files and Ed25519 signature | PENDING: provenance, SBOM, licenses, legal/privacy, security, acceptance, hosting/billing/rollback |
| Trusted public key / environment protection / API token | Owner-managed configuration pending; none created here |
| Separate exact-artifact deployment approval | PENDING; required before dispatch |
| Cloudflare live deployment and smoke | NOT RUN / NOT AUTHORIZED |

The approval must bind source, archive, static tree, Wrangler config, exact account ID, Worker `imgengine`, production URL, action, expiry and digests for all seven evidence files. The manual deployment workflow must use the verified archive without rebuilding; it must stop for a mismatched artifact, invalid signature, incomplete inventory, existing target or missing environment gate. No ad hoc flags or bypasses.

## Required pre-publication gates

- [ ] All exact-head required CI, CI verification gate, production audit, browser/static matrix and manual preflight pass; post-merge main checks verified.
- [ ] Candidate static output and every file checksum independently reviewed; nine tools, notices, root `_headers`, true 404; no server, Worker code, binding, API/upload path or secret.
- [ ] Final privacy, terms and support content, operator contact/effective date and retention disclosures approved; no unsupported legal or residency claim.
- [ ] Production dependency and license/SBOM inventory independently reviewed; PDF library/font obligations resolved.
- [ ] Product acceptance and resource limits reviewed. Record actual physical printing, real-device and assistive-technology checks; any unperformed item remains NOT RUN.
- [ ] Cloudflare Free/account evidence limitations and no-charge path reviewed; no paid feature or add-on enabled.
- [ ] Exact artifact signed approval, protected environment, operator identity and deployment/withdrawal authority documented.

Any UNKNOWN, FAIL or missing evidence means NO-GO.

## Live smoke after separate approval only

Host: `https://imgengine.alirofikr.workers.dev`. Use redacted logs and no customer files.

| Check | Expected | Result |
|---|---|---|
| HTTPS/TLS and redirects | Valid and secure; no unexpected redirect/host | NOT RUN |
| Routes | `/`, `/resize-image`, `/crop-image`, `/compress-image`, `/rotate-image`, `/convert-image`, `/photo-sheet`, `/signature-maker`, `/application-photo`, `/image-to-pdf`, `/privacy`, `/terms`, `/support` all return expected static documents | NOT RUN |
| Unknown and `/api/*` paths | Genuine 404; no SPA/server fallback | NOT RUN |
| Headers | Expected CSP, nosniff, frame denial and referrer policy on every route | NOT RUN |
| Content/traffic | No injected analytics, image upload, filename/EXIF/image-data egress or server API | NOT RUN |
| Hosting config | Only production workers.dev host; previews off; no script/bindings/paid add-ons | NOT RUN |
| Recovery | Initial exposure can be withdrawn; later release can return to verified known-good version | NOT RUN |

## Finance and operation

Cloudflare currently documents static asset request delivery as free/unlimited and provides Workers Free asset/size limits; terms and limits can change. This does not certify account accrued charges. Recheck current terms and actual account before GO. Do not add a custom domain, paid plan, database, storage, analytics, ad network or server workload. [Workers Static Assets](https://developers.cloudflare.com/workers/static-assets/), [billing/limits](https://developers.cloudflare.com/workers/static-assets/billing-and-limitations/), [headers](https://developers.cloudflare.com/workers/static-assets/headers/), [rollback](https://developers.cloudflare.com/workers/versions-and-deployments/rollbacks/).

**Final decision field:** NO-GO until the accountable owner records the exact source and artifact, detached approvals, actual account/billing disposition, deployment authority, smoke owner and recovery procedure. The release tag must identify the approved source and may never be silently retargeted.
