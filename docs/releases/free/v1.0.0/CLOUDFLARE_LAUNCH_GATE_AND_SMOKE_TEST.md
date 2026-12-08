# IMGENGINE Free v1.0.0 — Cloudflare launch gate and live smoke record

**Current decision: NO-GO / NOT DEPLOYED.** The owner selected a dedicated Workers Static Assets Worker `imgengine`, with only `https://imgengine.alirofikr.workers.dev` exposed for production and version previews off. Keep `white-tooth-f003` unchanged. This host choice does not authorize deployment. This current worksheet supersedes older Pages project/Direct Upload assumptions below; use the [Workers plan](WORKERS_STATIC_PUBLICATION_PLAN.md) and [A-to-Z procedure](HOST_ON_CLOUDFLARE_A_TO_Z.md).

Current main: `37161cdbf0c1fa85ad16ce9dda28b6965c4b2d9a`; its post-merge CI [47820357254](https://github.com/Rofikali/imgengine/actions/runs/47820357254) passed all 12 checks. PR #175 was documentation-only. The former candidate source `262ff02d5faad2f1b5ad48304776206279d50b86` and artifact `16057387692` are superseded and must not be used. Current local source `5d591217de74cdd608861311a88634a7deb99335` passed Docker typecheck, 173 unit tests, static build/verification/publication guard, zero-finding strict release audit, and all four browser profiles at 89/89 each. Its detached local archive has 80 files / 1,051,343 bytes; tree SHA-256 `9d11364eeea9f8ab370462bc9a511391482a4429207cf5727d3d1a9ac5c0995e` and tar SHA-256 `e0aaf07b3b98cf2fea047b9617476a45c53d7fa0a3fd0e3cecff1490cae9c76e`. Branch is unpushed; exact-head CI and preflight are NOT RUN. Product remains nine browser-local tools and NOT RELEASED.

**Candidate correction, 7 December:** the compiled privacy notice in that remote artifact named Pages, so artifact `16057387692` is superseded and must not be deployed. Local source `5d591217de74cdd608861311a88634a7deb99335` corrects the host to Workers Static Assets. Its local Docker build and verification passed, but it remains an unpushed review candidate without exact-head GitHub CI or a fresh preflight run. Current local hashes are recorded in the Workers plan and deployment runbook.

On 7 December, the local Ubuntu 24.04.5 Free frontend container (Node 24.22.3, pnpm 10.34.9) reran the compiled publication guard against the extracted candidate and printed the expected static-tree digest. The strict production dependency audit also passed with zero findings at critical, high, moderate or low. These checks validate artifact contents and dependency state; they do not resolve legal/license rights, certify Cloudflare billing, or approve publication.

## Owner supplied account observations

On 6 December the owner reported Workers Free active, no payment method/invoices shown, Free entitlements, one Super Administrator with user MFA, no Pages project, and an existing separate `white-tooth-f003` Worker. A later Cloudflare AI read-only report supplied by the owner says the account remains Free, there is one Worker, and `imgengine` plus `imgengine.alirofikr.workers.dev` are available. The report did not include an observation timestamp. It could not read billing. Earlier Billable Usage showed “No data” and the billing API returned 403; this is not a numeric zero bill. A fresh `white-tooth-f003` configuration/bindings baseline was requested and is not yet recorded. Account-wide MFA enforcement, recovery, token/OAuth inventory, some products and retention remain unavailable or unconfirmed. Keep underlying screenshots and identifiers private.

The owner reconfirmed on 7 December that IMGENGINE Free has no user charge and image processing stays in each user's browser. These are product requirements; Cloudflare delivery metadata remains a separate disclosed data path, and account billing evidence is still required to substantiate the zero-expenditure hosting decision.

Cloudflare's official [Workers Static Assets billing terms](https://developers.cloudflare.com/workers/static-assets/billing-and-limitations/) were rechecked on 8 December 2026 and state static asset requests are free and unlimited and asset storage has no additional cost. The [Workers Free limits](https://developers.cloudflare.com/workers/platform/limits/) currently allow 20,000 static asset files per Worker version and 25 MiB per file; this local candidate contains 80 files totaling 1,051,343 bytes and has no executable Worker script or bindings. That supports a zero-additional-hosting-charge design under the current published terms, subject to rechecking before approval. It does not establish the account's pre-existing balance or costs from other services.

| Account gate | Evidence required before GO | Current state |
|---|---|---|
| Static hosting charge / account billing scope | Confirm current static-asset terms and Free limits; disclose whether account-wide billing was readable | Static requests/storage currently documented free; candidate is in limits. Account-wide accrued/unrelated charges remain unknown because the supplied credential lacks billing access. |
| Account MFA / recovery / memberships | Owner verifies account-wide enforcement, recovery readiness and least privilege | PARTIAL; individual MFA reported on |
| Existing services and logs | Inspect any unreadable resource/token inventories; document logging/analytics, retention and metadata disclosures | PARTIAL; no enabling changes |
| Target collision | Full account Worker list must show `imgengine` absent; fail closed if inventory cannot be read completely | Cloudflare AI reports name/hostname available; deployment workflow still performs a fresh fail-closed check |
| Production host | `imgengine.alirofikr.workers.dev` only; preview URLs disabled; no custom domain | Owner decision and reported hostname availability recorded; config candidate |

## Exact source and release approval

Record every value from the final candidate; do not infer it from this PR or older runs.

| Item | Current value/state |
|---|---|
| Product scope | IMGENGINE Free v1.0.0, nine browser-local tools |
| Canonical tag | `free-v1.0.0`; NOT CREATED; separate tag authorization required |
| Frozen exact source SHA | Not frozen. Local review source `5d591217de74cdd608861311a88634a7deb99335`; fresh remote CI/preflight needed. |
| Candidate run | Not available for corrected source; do not reuse superseded run `47811318315` / artifact `16057387692`. |
| Static archive SHA-256 / tree SHA-256 | Local review tar `e0aaf07b3b98cf2fea047b9617476a45c53d7fa0a3fd0e3cecff1490cae9c76e` / tree `9d11364eeea9f8ab370462bc9a511391482a4429207cf5727d3d1a9ac5c0995e`. |
| `wrangler.free-static.json` SHA-256 | `3e54209b93eaa487f54b74e1d1b7e86e891722866b41813d2aef70b22f1f05b7` |
| SBOM / third-party license evidence | CycloneDX SBOM: 21 components; `_nuxt/third-party-licenses.txt` SHA-256 `c8ed09f2ed03d217b74e657a72b8867de6f7fa400bbc3674f6e3f25622db6c26`; independent approval pending |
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
