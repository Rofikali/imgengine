# FREE-APPLICATION-PHOTO-01 — Application Photo Assistant

Status: implemented candidate, runtime verification pending. No release authorization.

## Scope and user contract

Enter the receiving authority's actual pixel dimensions and maximum decimal KB. Default 200 × 300 pixels and 50 KB are examples, not official requirements. Input still JPEG/PNG, 4 MiB, 4 MP, 8192 source edge. Output JPEG 1–4096 edge, 4 MP, 1–4096 KB maximum. Position 0–100 each axis, zoom 100–400%. Aspect-cover crop without stretch, no face detection or background replacement, white behind transparency. Preserve stored-pixel orientation; inspect visual framing. No guarantee of identity, passport/exam compliance, minimum file size, physical print density, or acceptance. Named presets require separately verified dated authority sources, explicit eligibility and maintenance policy.

## Architecture and resource contracts

Reuse bounded preview owner and JPEG quality ladder. Dedicated module worker validates input size/header, strips EXIF for stored raster, validates decoded dimensions, allocates a bounded opaque canvas, draws adjustable crop while retaining bitmap until encoding, tries at most 12 descending qualities 95..40 with one encode in flight, checks JPEG header/dimensions and byte ceiling before posting. Parent validates result shape/quality/size/dimensions, owns one operation with 30-second provisional timeout, terminates worker on all outcomes, invalidates stale generations and revokes old output URLs. No main-thread fallback; unsupported browser fails closed. Header validation is not full JPEG integrity validation. Pixel and byte budgets are not measured process heap or real-time guarantees. No image upload, telemetry or persistence.

## Verification

Unit: parse exact decimal KB, crop aspect and travel, invalid inputs, cancel and reject over-target worker responses. Real browser: synthetic red/green/blue source, center and right crop pixels, exact 100×100 JPEG and <=20,000 bytes, download, settings invalidation, axe, local request privacy; mocked pending worker cancellation and URL cleanup. Normal/static builds, explicit route inventory, CSP, four browser profiles, locked expected 83 shards. NOT RUN locally in connector session; exact head and main required. Do not skip failures or loosen privacy controls.

Manual: representative mobile and desktop near-limit performance, touch/keyboard/AT, visual framing and receiving authority requirements. Record exact SHA/browser and actual measurements; use synthetic test data. CA/MBA: zero new direct dependencies or infrastructure; value hypothesis reduced repetitive crop/resize/compress steps, no revenue claim. CISSP: local-only and bounded input; CCIE: unchanged same-origin static assets; SRE: bounded worker lifetime, observable failure, rollback related changes together. F5 legal/hosting/owner/freeze and earlier physical print acceptance remain separate. No Pro/native/API changes, spend or deployment.
