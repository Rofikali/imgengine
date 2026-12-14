# ImgEngine Observability

## Native instrumentation audit, 14 December 2026

The [native roadmap](NATIVE_FIRST_ENGINEERING_ROADMAP.md) controls delivery. This audit covers the in-tree CMake sources at `1463a3a` and the CORE-01 changes below. Compiling an object into the internal archive does not establish that an ABI request reaches it. Keep [raw ABI diagnostics silent](P7_5_DIAGNOSTIC_OBSERVABILITY_POLICY.md). No exporter, listener, new thread, external storage or service is enabled here.

| Path | Evidence and risk | Decision and acceptance test |
| --- | --- | --- |
| [Reservation ledger](../imgengine/src/memory/slab_lifecycle.c) | Used by the allocator, queues, workers, layout and selected codec paths. CORE-01 adds peak bytes and rejected additions alongside the current count. | Keep in C. Test overflow without allocation, injected failure, concurrent updates, balanced teardown and [steady-state cost](NATIVE_BENCHMARKING.md#reservation-counter-cost). |
| [Per-core metrics](../imgengine/src/observability/metrics.c) | Increment and cycle totals use atomic builtins while extrema and exporter reads use ordinary accesses. Core IDs index a fixed 64-element array. No active in-tree request call found. | CORE-02 must validate indices and provide race-free, bounded snapshots with explicit consistency and saturation rules. Exercise simultaneous writers and readers under TSan. Retain the private text formatter pending consumer review. Rust owns future Prometheus exposure. |
| [Text ring](../imgengine/src/observability/logger_write.c) | 1,024 slots with 256-byte messages. The writer ignores enqueue failure. The loop spins with a volatile run flag and writes stdout. Initialization, shutdown and quiescence are separate. No active request initialization found. | Keep off the request path. Before reuse, count drops, guard pre-init and post-stop calls, test wrap and full queues, bound formatting and make shutdown safe with active producers. Measure idle CPU, stalled sink and drain deadlines. |
| [Binary ring](../imgengine/src/observability/binlog_write.c) | Worker setup selects a thread-local slot. Plain head and tail require a synchronization design before concurrent consumption. Full entries drop silently. [Construction](../imgengine/src/observability/binlog_lifecycle.c) needs checked shift, aligned capacity, total byte budget and rollback on partial allocation. No active engine initialization found. | Do not enable by default. Evaluate one bounded numeric event path after proving producer ownership and accounting for storage. Test invalid capacity, partial startup, reuse and exact delivered plus dropped totals. |
| [Batch tracing](../imgengine/include/pipeline/trace.h) and [spans](../imgengine/src/observability/tracing.c) | Without `IMGENGINE_TRACE` the batch hooks are inert. When defined, batch execution sends latency and trace events for the same operation. Trace emission discards the name and uses a batch event. Span end records time locally. | CORE-04–07 should use a fixed stage dictionary, monotonic units, sampling budget and a single counted completion per stage. Check disabled cost, duplicate events, percentiles, throughput and peak RSS on the same fixture set. |
| [Cold errors](../imgengine/src/cold/error.c) and local probes | The unused error helper accepts arbitrary text. The PNG probe used to echo a path and the scheduler probe interpolated a caller label. | Use status categories. The changed C probes emit numeric fields or fixed labels. Test hostile labels and paths in both streams. Do not route free-form strings through either ring. |

### Ownership and migration gates

1. Keep the C hot path independent of network, filesystem, user identifiers and rendering of telemetry. The ledger has two extra static atomic counters and no per-event allocation. It observes **requested reservations**. Preflight failures, allocator failures, counter overflows, queue drops and user-visible errors are different events. Never infer one count from another.
2. During CORE-02/03 compare the text and binary paths using the same producer count, event rate and blocked-consumer tests. Inventory builds, call sites, offline readers and compatibility commitments before deleting either. Prefer a single bounded numeric path if it covers all demonstrated uses. Require a rollback plan. No retirement or new sink is approved by this audit.
3. ABI/CLI/SDK work must specify version, struct size, units, consistency, valid fields and truncation before export. Check old installed-header consumers and release ownership. After C-EXIT, use the [C/Rust signal matrix](NATIVE_RUST_CONTRACT_EVIDENCE_MATRIX.md#native-c-vs-rust-observability-contract-proposal) for structured events, generated correlation IDs, trace propagation and bounded Prometheus labels. Keep correlation IDs out of metric labels. Optional OpenTelemetry or Grafana needs a separate retention, access, network and cost review. No additional paid services.

## Historical FastAPI and Celery implementation

> **Legacy-only applicability (2026-11-14):** This document records the *retained legacy FastAPI/Celery* implementation, not the current synchronous Rust/Axum observability contract. See [frontend/legacy backend audit](FRONTEND_LEGACY_BACKEND_AUDIT_2026-11-14.md), [native/Rust telemetry matrix](NATIVE_RUST_CONTRACT_EVIDENCE_MATRIX.md), and [Rust request lifecycle](RUST_REQUEST_LIFECYCLE.md). The Rust/C/Nuxt target is defined in [migration.md](migration.md); its target signal model is summarized there and in [architecture.md](architecture.md). This filename intentionally remains uppercase for cross-platform compatibility; do not add a second `observability.md` that differs only by case.

The current Rust/C signal ownership and release-evidence questions are tracked in the [native contract-to-evidence matrix](NATIVE_RUST_CONTRACT_EVIDENCE_MATRIX.md) and [frontend/legacy backend audit](FRONTEND_LEGACY_BACKEND_AUDIT_2026-11-14.md). Retain the job IDs, database events and worker metrics below only for the old deployment generation.

## Objectives

Every production request and asynchronous image job must be diagnosable using a request ID, `trace_id`, and `job_id` without logging uploaded image content, API keys, storage credentials, or absolute artifact paths.

## Signals

| Signal | Owner | Purpose |
| --- | --- | --- |
| JSON service logs | API and worker | Operational debugging and incident investigation |
| Job audit timeline | PostgreSQL | Authorized job-specific support and traceability |
| Prometheus metrics | API and worker | Alerting, capacity, and reliability trends |
| OpenTelemetry spans | API and worker | Cross-service latency analysis when an exporter is configured |

## Structured Logs

The API writes `LOG_DIR/api.log`; the worker writes `LOG_DIR/worker.log`. Every line is JSON with these standard fields:

```json
{
  "timestamp": "2026-08-03T12:00:00+00:00",
  "level": "info",
  "service": "worker",
  "component": "worker",
  "event": "engine_execution_finished",
  "trace_id": "...",
  "job_id": "...",
  "duration_ms": 32.4
}
```

Files rotate at `LOG_FILE_MAX_BYTES` (default 20 MiB), retaining `LOG_FILE_BACKUP_COUNT` backups (default 5). Containers also emit these records to stdout for production collection by the platform log agent. Do not use Redis as a durable log store.

## Job Audit Timeline

`GET /api/jobs/{job_id}/logs` requires an API key and returns safe native diagnostics plus ordered job events. Standard events are:

- `job_queued`
- `engine_execution_started`
- `engine_execution_completed` or `engine_execution_failed`
- `worker_retry_scheduled`
- `queue_publication_failed`

The worker creates these events through the authenticated internal API, so the database is the audit source of truth. Cleanup deletes events, diagnostics, and artifacts when `JOB_RETENTION_HOURS` expires.

## Operations

Search by `trace_id` across API and worker logs first; use `job_id` to retrieve the authorized audit timeline. Alert on readiness failures, queue-publication failures, retry growth, engine failures, and anomalous engine durations. Ship JSON logs to Elasticsearch, Loki, CloudWatch, or an equivalent centralized platform before multi-node deployment; the local Logstash stack is development-only.

### Local Stack

The API/worker stack does not start observability services by default. Start the local stack only when needed:

```powershell
$env:API_KEYS='local-test-key'
$env:INTERNAL_API_TOKEN='local-internal-token'
$env:OTEL_EXPORTER_OTLP_TRACES_ENDPOINT='http://jaeger:4318/v1/traces'
docker compose -f imgengine-saas/infra/docker-compose.yml --profile observability up -d
```

Kibana is available at `http://localhost:5601`, Grafana at `http://localhost:3001`, Prometheus at `http://localhost:9090`, Jaeger at `http://localhost:16686`, and Elasticsearch at `http://localhost:9200`. Logstash tails only new JSON lines and persists read offsets, preventing duplicate ingestion after restarts.

## Security Boundaries

- Never add API keys, bearer tokens, cookies, image bytes, or storage credentials to log fields.
- Do not log user-supplied filenames or absolute storage paths.
- Keep native hot paths free of per-pixel logging; the worker emits lifecycle and duration telemetry around the CLI invocation.
- The worker passes `trace_id` to the CLI as `IMGENGINE_TRACE_ID`; the CLI emits only safe process-boundary events (`engine_started`, `engine_completed`, `engine_failed`, initialization/build failures) and never logs artifact paths through this channel.
- Job-log access is restricted to the hashed API-key owner of the job. Replace this identity with a tenant/user principal when full account authentication is introduced.
