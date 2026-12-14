# P7.4-C2 Allocator, Slab, and Queue Ownership Stress Gate

## CORE-01 TurboJPEG workspace

The [bulk decoder](../imgengine/src/io/decoder/decoder_entry.c) reads a TurboJPEG header before dimension validation and before dispatching CMYK and YCCK inputs to stb. On the direct path, TurboJPEG writes RGB to an existing slab. The [default encoder](../imgengine/src/io/encoder/encoder_entry.c) uses quality 85, 4:4:4, fast DCT and a preallocated destination. Each caches a handle per calling thread. Cached allocations survive a request. The decoder key releases at thread exit. The encoder also has an explicit thread release function.

The [isolated workspace probe](NATIVE_BENCHMARKING.md#turbojpeg-workspace-probe) measures requested heap bytes inside the Ubuntu static codec. It excludes the input, RGB slab, preallocated JPEG, allocator metadata and any Rust copy. Each peak includes the live handle. The production ledger still excludes these codec allocations. Adding fixture peaks to it would double count retained bytes across stages and assume unverified bounds.

On 14 December 2026, encoder and decoder initialization held 3,759 and 3,951 bytes respectively on this build. The table shows synthetic 2048 × 2048 results. The progressive encoder generates test inputs. Production default encoding uses the first row. Grayscale decodes to three-channel RGB.

| Sampling and scan | Encode peak | Encoder held | Header peak | Decode peak | Decoder held |
| --- | ---: | ---: | ---: | ---: | ---: |
| 4:4:4 baseline | 94,252 | 4,788 | 20,637 | 87,673 | 4,294 |
| 4:4:4 progressive | 25,265,424 | 5,227 | 20,294 | 25,252,327 | 4,294 |
| 4:2:0 baseline | 100,396 | 4,788 | 20,637 | 93,872 | 4,294 |
| 4:2:0 progressive | 12,682,577 | 5,227 | 20,294 | 12,680,829 | 4,294 |
| Grayscale baseline | 57,168 | 4,788 | 20,102 | 54,260 | 3,951 |
| Grayscale progressive | 8,444,935 | 5,227 | 20,102 | 8,441,588 | 3,951 |

Orientation also matters. At the same pixel count, baseline 4:4:4 decoding peaked at 75,385 bytes for 2048 × 512 and 50,809 bytes for 512 × 2048. The respective progressive peaks were 6,365,671 and 6,341,095 bytes.

**Admission implications.** Track outstanding engine storage, per-thread caches and per-job transient workspace separately. Account for headers even on rejection. At each stage include already-live buffers once and preserve [JPEG handoff](#core-01-public-jpeg-ownership) through release. A caller-owned output can outlive an engine. The sample grid cannot set a safe hard ceiling for other scan layouts, subsampling, codec builds or concurrency. Before enforcing budgets, verify the active shared-library path and bound or isolate its unobservable allocations. Keep requested bytes, allocator capacity and resident memory distinct.

## CORE-01 ordinary JPEG destinations

The [registered JPEG encoder](../imgengine/src/io/encoder/encoder_entry.c) uses one destination allocator for ordinary, quality-selectable and bounded requests. It checks RGB geometry, stride, quality and subsampling. Zero stride means packed rows. A nonzero stride must cover the RGB row. The caller still owns the input and must provide sufficient readable storage.

Reserve the full TurboJPEG bound before allocation and retain it through compression with `TJFLAG_NOREALLOC`. Before shrinking, reserve the encoded length as well because realloc can move the data. Success replaces the original charge with the smaller one. If either the additional reservation or realloc fails, keep the original valid JPEG and its full charge. With both output arguments present, encoding errors leave a null pointer and zero length.

Ordinary callers retain their 0 or -1 convention and have no caller-specified ceiling. Only the bounded entry point enforces the existing positive budget up to `INT_MAX`. Raw callers receive an uncharged allocation and free it as before. Public paths retain the charge across the private handoff. The encoder reservation excludes codec-internal scratch and allocator overhead. A full destination can now fail to allocate under address-space pressure even if a growing destination would have fit.

### Ordinary encoder checks on 13 December 2026

The new `bounded_encoder` overflow case failed on `a45aafa0f75740c46d713a0964cd2fa9d35c13f8`. It leaves one byte too little counter space without making a large allocation. The test injects allocation failure, checks recovery and compares odd-width padded RGB output against direct TurboJPEG for 4:4:4, 4:2:2, 4:2:0 and grayscale. It also checks short and zero strides. A separate ASan/UBSan probe compared 5,880 images with direct TurboJPEG using 14 widths and heights from 1 through 201, five quality values, all six available sampling modes and packed or padded rows. Every byte matched. The focused executable passed 100 optimized runs and 20 ASan/UBSan runs with leak detection.

A temporary four-thread probe wrapped `tjCompress2` and `realloc`. Each round forced compression failure, zero length, excess length and failure to shrink a valid result. The counter held four full bounds at the compression barrier and returned to zero after each round. All 50 rounds passed separately under ASan/UBSan and ThreadSanitizer.

### Ordinary encoder capacity measurement

Use the [camera benchmark build](#reproduce-the-retained-capacity-measurement) below with the current benchmark source. Substitute only the previous encoder at the revision above for the baseline. Run `/work/bench --ordinary` in 30 pairs of fresh Ubuntu 24.04 Docker processes, alternating which binary runs first. Each process checks four timed outputs against the independent growing-buffer TurboJPEG result. All 240 timed JPEGs matched. The table gives medians per four live outputs.

| Implementation | JPEG bytes | Usable bytes held | Wall ms | CPU ms |
| --- | ---: | ---: | ---: | ---: |
| Growing destination | 2,266,124 | 4,194,336 | 74.542 | 74.529 |
| Reserved and compacted | 2,266,124 | 2,277,312 | 74.767 | 74.756 |

Allocator capacity retained by the four outputs fell 45.7%. A separate seven-pair probe sampled `/proc/self/status` inside a link wrapper after the fourth timed compression and again after handoff. The new in-flight reservation was 16,812,032 bytes per encode. Median process virtual size at the first sample rose from 18,400 to 32,392 KiB. At handoff it fell from 18,400 to 16,528 KiB. Median RSS at handoff rose from 14,656 to 15,040 KiB. These measurements show no reduction in RSS or elapsed time. The extra transient address space matters when sizing parallel workers.

## CORE-01 layout job storage

The [private renderer](../imgengine/src/pipeline/layout_render_private.c) checks counts, canvas bounds, crop mode and size arithmetic before reserving one allocation for the task state and its copied rectangles. It validates rectangle geometry and overlap on that owned snapshot before decoding or submitting work. The submitter owns the allocation while the worker borrows it. Roll back the reservation on allocation failure. On all later paths, including geometry rejection, failed decode, submission and execution, release the charge after freeing the state. The private result records two independent measurements for a completed job.

| Field | Interpretation |
| --- | --- |
| `state_bytes` | Requested size of the allocated state and copied placements. Zero if allocation failed. This charge ends before the renderer returns. |
| `peak_slab_bytes` | Greatest simultaneous capacity borrowed from slabs for the decoded source, canvas and any one resize buffer. Count the owning pool's block size for each. Crops refer to source pixels. Sequential resizes reuse capacity. Arena storage contributes no additional slab block. |

Only the state allocation adds a new backing reservation here. Adding the slab measurement again to the global count would count the same memory twice. These fields stay private. They exclude codec scratch, encoded payload, caller input and other jobs. They do not establish a total job limit or physical memory usage.

When both fitted dimensions match the source or validated crop, copy the RGB rows directly into the canvas using the original stride. The row copier prefetches only when another row remains. Otherwise retain bilinear sampling. With 32 MiB blocks, a successful render using only exact-size copies borrows 64 MiB at peak. A worker using a slab-backed resize borrows 96 MiB at peak.

### Public placement storage

Layout v2 and sheet v1/v2 already accept the same rectangle type. The private type aliases it directly, without pointer casts or a second object representation. Both wrappers borrow the caller's array across the synchronous operation. They acquire the existing engine lock before the renderer takes its single snapshot. A waiting caller needs no temporary heap array. The installed declarations, output ownership and maximum of 64 placements are unchanged. A malformed rectangle may now require the bounded state allocation before geometry rejection. If that allocation fails, the operation reports out of memory. Count and canvas limits still reject before reading rectangles.

On Ubuntu 24.04.5 x86-64 a GCC `-O2` probe wrapped `calloc` in the two public wrapper translation units. A replacement private render function compared pointer identity, read every rectangle and returned a format error. Across counts 1–64 in both layout calls and both sheet calls, `3da56e8` requested 256 temporary arrays totaling 133,120 bytes. The candidate passed the original pointer in all 256 calls with no wrapper allocations. The largest eliminated array was 1,024 bytes. The separate owned state still required 1,192 bytes at 64 placements.

Ten alternating pairs timed 10,000 repetitions of the 256 calls per build using `CLOCK_THREAD_CPUTIME_ID`. Median wrapper CPU time per batch was 353.71 ms before and 188.32 ms after. This includes validation in the wrappers, an uncontended lock, the test double and error handling. It excludes the actual private renderer, queue, codecs and output transfer. No end-to-end speedup is established.

The installed-interface test `abi_borrowed_input_ownership` places 64 read-only rectangles just before an inaccessible page. Check four successful entry points, count 65 rejection and output release. A separate TSan run with four callers sharing one single-worker engine passed 160 full requests and 40 over-limit rejections. An ASan/UBSan allocation probe forced state allocation failure and retried each count, then cleared the input rectangles and validated the independent snapshot. All 64 pairs restored the counter to zero.

### Layout memory checks on 13 December 2026

Run `layout_render_private`. The scalar canvas comparison covers letterboxing, exact-size copies, mixed sizes and a two-row crop with a larger source stride. The memory test forces a reservation failure one byte below the required size. Holding 15 of 16 engine blocks leaves room for a canvas only. Two exact-size placements succeed. A real resize after the first placement fails with no output, then succeeds after one more block is returned.

The layout test passed five ThreadSanitizer runs. A separate ThreadSanitizer probe synchronized four caller threads over 20 rounds with one worker. All 80 renders returned the expected counts and peak slab capacities. One through four placements used 184, 200, 216 and 232 state bytes on this build. Caller teardown restored the engine baseline and shutdown returned the counter to zero. This exercise does not cover multiple workers. CORE-02 still needs to resolve [peer reads](../imgengine/src/runtime/scheduler.c) of single-consumer queues.

### Four-placement measurement

Compare `709b96308532d557b210a3eccdf91716eff5ef26` and the revised renderer in cached x86-64 Ubuntu 24.04 Docker. Build the portable Release internal library without LTO and link a GCC `-O2` probe wrapping `calloc` and `img_slab_alloc`. Use one worker. Fill a 512 by 384 RGB buffer with byte `i` equal to `(i / 191 + i % 37) % 256` using integer division. Compress with TurboJPEG at quality 90 and 4:4:4. Place four copies in a two-by-two grid on a 1024 by 768 canvas with a 16,000,000-byte output ceiling.

After warm-up, an injected first allocation failure returned out of memory and preserved the baseline in each build. With 15 engine blocks held, the previous renderer completed zero placements and returned out of memory. The revised renderer completed four. Return all held blocks before timing. Measure five batches of eight renders per build with `CLOCK_MONOTONIC`, releasing the last JPEG outside the timed region.

| Per eight renders | Baseline | Revised |
| --- | ---: | ---: |
| Wrapped calloc calls | 16 | 8 |
| Slab allocation calls | 48 | 16 |
| Median elapsed milliseconds | 478.740 | 239.355 |

Both final JPEGs contained 487,943 bytes with SHA-256 `ff0ba99e675197bd5f75a4d6e5cbd5b9abacbe145d42b62b26063fa03d3cbf9c`. Timings are local observations for these identical-size placements. They do not predict performance when scaling is necessary.

## CORE-01 engine and thread records

The [private allocation helpers](../imgengine/src/memory/slab_lifecycle.c) reject zero dimensions and multiplication overflow before reserving the checked product. A failed `calloc` reverses that reservation. Owners retain the original element count and release the product after freeing storage. No separate ledger node is allocated. Do not use these helpers for over-aligned storage or resizable arrays.

| Allocation | Charge on the Ubuntu x86-64 build | Release boundary |
| --- | ---: | --- |
| Opaque v1 handle | 48 bytes | Failed mutex or native startup, or destruction after shutdown |
| Template registry | 292 bytes | Failed boot or global teardown |
| Caller record | 16 bytes | Failed setup, successful key clear or thread-exit destructor |
| Scheduler worker array | 216 bytes per worker | After joined workers, queued tasks, caches and queue storage are resolved |

Use the actual type sizes in code. The static engine and worker context arrays have no heap charge. A worker already contains its render-cache descriptor. Its cached canvas and scaled image borrow existing slab blocks. A separate layout arena owns a distinct reservation through discard. The [scheduler](../imgengine/src/runtime/scheduler_init.c) accepts the engine's 1–64 worker range before allocating. Worker count remains zero until array allocation succeeds. Normal destruction also unwinds a partially initialized array with no started threads.

### Record verification on 14 December 2026

Against `306b7f9`, two workers previously reported only 33,152 queue bytes. The corrected total is 33,584. The caller pool and scratch arena with their record now total 135,266,444 bytes. The registry previously reported zero. A one-worker engine in the local Docker run held 545,305,436 bytes including the configured pthread stack and guard. This last figure depends on thread defaults. No process RSS, job limit or throughput claim follows.

- Run `allocator_queue_ownership`. Check all 64 worker counts with one byte missing at the last queue, exact fit, repeated destruction and a balanced total. Inject failed caller and worker records, bitmap failure and partial queue setup. Cache teardown must return two distinct borrowed blocks and release its layout arena.
- The [Linux verifier](../imgengine/scripts/verify_linux.sh) links [the engine test](../imgengine/src/tests/test_engine_reservations.c) with the real v1 implementation and sanitized internal archive. Link wrappers fail handle allocation, mutex initialization, key binding and key clearing on the calling thread only. Check error mapping, second-engine refusal, retry after failed clear, exact live storage and zero after destruction. These wrappers are absent from the public library.
- A separate four-thread run completed 1,000 scheduler and registry lifetimes per caller, alternating 1–8 worker slots. Each caller reused its own pool. Two callers explicitly released twice and two relied on thread exit. Both Clang TSan and GCC ASan/UBSan with leak detection finished with zero outstanding bytes.

### Scheduler setup cost

Use the [same driver](../imgengine/tests/benchmark/scheduler_setup_bench.c) on parent and candidate. From each native tree inside Ubuntu Docker, compile the driver from the candidate mounted at `/src/imgengine`. Use distinct output names for the two builds.

```bash
gcc -O2 -ffunction-sections -std=c17 -Iinclude -I. \
  /src/imgengine/tests/benchmark/scheduler_setup_bench.c \
  src/memory/{slab_lifecycle,slab_create,slab_destroy,slab_hot,numa,arena_create,arena_destroy,arena_reset}.c \
  src/runtime/{template_registry,scheduler_init,scheduler_destroy,worker_control,queue_create,queue_destroy,queue_pop,queue_mpmc_init,queue_mpmc_destroy,queue_mpmc_pop}.c \
  src/core/context.c src/api/api_process_common.c -Wl,--gc-sections -pthread -lnuma -o /work/setup
/work/setup
```

Thirteen paired runs alternated order. Each process warmed up once per size. Median thread CPU nanoseconds per scheduler initialization, live-count check, destruction and zero-count check were as follows.

| Worker slots | Cycles per run | Parent ns | With records ns | Live bytes with records |
| ---: | ---: | ---: | ---: | ---: |
| 1 | 100,000 | 1,089.07 | 1,146.70 | 24,984 |
| 8 | 50,000 | 1,960.58 | 1,942.41 | 85,184 |
| 64 | 2,000 | 96,518.05 | 98,761.70 | 566,784 |

All timing ranges overlapped on the shared Docker host. An earlier short run showed substantial variance at one worker. The driver does not start worker threads or execute image jobs.

## CORE-01 worker stacks

The [worker start routine](../imgengine/src/runtime/worker_init.c) takes a prepared, exclusively owned worker slot. On glibc it reads a snapshot of the process defaults, including custom stack and guard sizes. Other libc builds use initialized pthread attributes. Workers must be joinable for scheduler teardown. The routine checks the stack and guard sum for overflow and reserves the requested bytes before passing the same attributes to `pthread_create`.

A failed attribute lookup or reservation starts no thread. A failed create releases the reservation. A started worker keeps its charge through exit until the owner [joins it](../imgengine/src/runtime/worker_control.c). Repeated joins through the helper leave the count unchanged. Closing the scheduler prevents new submissions and lets workers finish accepted tasks. During failed [API startup](../imgengine/src/api/api_init_workers.c), normal scheduler teardown joins the started workers and frees their queues. The API then releases the external queue and resets the engine, including its template registry and shared pool. Earlier caller-owned reservations survive.

Count the configured stack plus guard once per started worker. The stack charge excludes page rounding, thread-local storage, cached mappings after join and non-worker threads. The worker descriptor array is charged separately. It cannot predict resident pages. Teardown requires a single external owner that can join each worker. An unexpected pthread join error leaves the charge in place. The existing void teardown API cannot report or recover from a broken ownership contract.

### Worker checks on 13 December 2026

Run `allocator_queue_ownership` and `scheduler_shutdown` together. Exercise a second start on a live slot, a second worker one byte short, exact fit on retry, double join, scheduler teardown, queued task drain and failed engine boot with only enough space for the 512 MiB slab, its metadata and the template registry. The synthetic counter filler makes no corresponding allocation. Both tests passed three repetitions under ThreadSanitizer.

For a separate x86-64 Ubuntu Docker probe, build the portable Release internal library. Set the test process pthread defaults to a 4 MiB stack and 8 KiB guard. Wrap `pthread_create` and `pthread_join` at link time and inject `EAGAIN` at each of three worker positions. Count successful starts and joins, inspect the pool and registry after failure, then retry without injection. Query the live workers with `pthread_getattr_np`.

At `8facdfb4c22ab8fa7dd7e45c0c08a53e89ac20d9` each failed startup retained a 536,870,912-byte slab and the registry until the next initialization. The revised path retained zero tracked bytes and cleared both pointers after each failure. Started and joined counts matched at 0, 1 and 2. A successful retry started and joined three workers. Their observed attributes matched the defaults. Tracked bytes immediately before the three creation calls were 541,131,328, 545,333,824 and 549,536,320. The previous count stayed at 536,928,832 throughout. Both versions returned to zero after successful shutdown.

A separate temporary attribute probe injected default lookup failure, stack query failure, zero stack, guard query failure and guard overflow. It then supplied detached defaults and checked that a joinable worker started and released its charge. All 25 rounds passed separately with ASan/UBSan and ThreadSanitizer.

## CORE-01 queue storage

The [SPSC queue](../imgengine/src/runtime/queue_create.c) requires 64-byte alignment for its head and tail. The header and pointer slots share one aligned allocation. The first slot starts on its own cache line. Check the shift, multiplication, header size and rounding before reserving the padded byte count. Push writes a slot before publishing the tail. Pop reads a slot only after observing publication. Unused slots need no zero fill. The existing ring still leaves one slot empty.

The [MPMC initializer](../imgengine/src/runtime/queue_mpmc_init.c) charges the cell array rounded up to 64 bytes after capacity rounding. Its caller supplies the descriptor. Both queue types reserve before allocation, roll back on failure and release the recorded bytes after freeing storage. Push and pop never change the count. Stop producers and consumers and resolve queued pointers before destruction. The queue owns its storage. Payload ownership still follows the task lifecycle.

A nonzero request rounds up to a power of two with a minimum of two cells. For one cell the sequence published by a producer (`pos + 1`) equals the free sequence for its next turn (`pos + capacity`). A reproducer on the parent accepted two pushes into one cell without a pop. The C17 regression now requires two cells, rejection of a third push, FIFO reuse after one pop and zero charge after teardown. Both one and two cells round to 64 bytes on the tested build. The scheduler and API still request 1,024 cells. Counter wrap and broader synchronization remain CORE-02 work.

With 8-byte pointers and 16-byte cells, one worker ring costs 8,384 bytes at power 10. Each 1,024-cell MPMC array costs 16,384 bytes. The API engine has one shared and one scheduler array, so its queue storage totals `32,768 + 8,384 * workers` bytes. A scheduler with no attached queue owns only one MPMC array. The ledger separately counts the worker array and started stacks. Queue insertion transfers a reference without charging the payload again.

### Queue checks on 13 December 2026

On x86-64 Ubuntu 24.04 Docker at `1a443633ac6fa5d17ca208dec5fdb5e2ba245e17`, a GCC probe kept 64 power-10 queues live. In the uninstrumented run, 32 addresses failed the 64-byte alignment check. Standalone UBSan stopped at the first misaligned member access in `queue_create.c`. Both updated runs found zero misaligned addresses, 536,576 bytes charged and zero after teardown.

The `allocator_queue_ownership` test checks header and slot alignment, rounded bytes, exact fit, overflow, concurrent queue and arena lifetimes and repeated scheduler setup. Inject failures at the worker array, global cell array and each of two worker queues. After every failed setup the prior reservations must be intact. The allocator and shutdown tests passed three times each under ThreadSanitizer. A separate two-thread probe pushed 100,000 distinct pointers at each power from 1 through 10. It verified FIFO order, values and zero residual charge under both ASan/UBSan and ThreadSanitizer.

### Queue allocation measurement

Compare the same baseline with only its header allocation changed to `aligned_alloc(64, sizeof(img_queue_t))` so the reference honors the type alignment. Use GCC `-std=c17 -O2` and link wrappers to count calls to `aligned_alloc` and `calloc`. Per process run 8,192 batches of 16 power-10 queues. For each queue, create it and push one pointer. Then pop and verify the pointer and destroy each queue. Time the loop with `CLOCK_PROCESS_CPUTIME_ID`.

Across nine paired processes with the C verifier running concurrently, allocation calls per 131,072 lifetimes fell from 262,144 to 131,072. Median CPU time per lifetime went from 390.10 ns to 140.11 ns. This measures sparse queue construction and teardown only. It gives no estimate of sustained scheduler throughput or latency under load.

## CORE-01 temporary RGB ownership

The [stb bridge](../imgengine/src/io/decoder/stb_bridge.c) validates PNG framing, dimensions, input limits, checked RGB size and block capacity before borrowing a destination. A busy pool returns `IMG_ERR_NOMEM` before pixel expansion. This also takes precedence over a corrupt compressed stream that passes header validation. Early borrowing holds the block for the duration of the decode.

The slab already accounts for the destination. Reserve an additional `width * height * 3` bytes for the temporary RGB result before calling stb. Return the block on reservation overflow. Copy only after checking both returned dimensions. Free the temporary result and drop its charge on both success and failure. A failed decode or dimension mismatch returns the block and reports `IMG_ERR_FORMAT`. Only success transfers a block to the caller. PNG also reserves the workspace below. The JPEG fallback also accounts for live decoder and conversion allocations as described below. Per-job attribution and a total memory limit remain open.

### JPEG fallback workspace

[JPEG dispatch](../imgengine/src/io/decoder/decoder_entry.c) sends CMYK and YCCK to the bundled stb reader. The existing RGB reservation missed the decoder state, sample planes, progressive coefficients, conversion rows and final padding byte. The [bridge](../imgengine/src/io/decoder/stb_bridge.c) now separates two synchronous operations on the same thread.

1. Start a workspace with no prepaid bytes. Charge each header allocation and release all scratch before validating dimensions and borrowing a destination. For a PNG with validated signature and chunks, call the bundled PNG information parser directly so a speculative JPEG probe cannot consume the PNG budget. Recheck this private entry point when refreshing stb.
2. Reserve the existing RGB plan, plus PNG preflight where applicable. During the full load, increase the reservation only when live allocation demand exceeds the amount already held. Keep it through the final copy and free. A four-component progressive JPEG can hold one decoder, four sample planes, four coefficient planes, four conversion rows and one RGB result. The thread-local table has fourteen fixed slots. PNG keeps its four-slot limit. Reject nesting, excess slots and failed reservations. Return `IMG_ERR_NOMEM` after cleanup on allocation failure. No codec pointer leaves this scope.

The slab already pays for the destination. These measurements exclude allocator overhead, the fixed per-thread table, opaque TurboJPEG handle storage and internal allocations in the ordinary TurboJPEG decoder. They do not set an admission limit or measure RSS.

#### JPEG and PNG verification on 14 December 2026

The `safety_boundaries` test first generates a 32×32 progressive JPEG from four-channel input and decodes through the normal JPEG entry. On `48e35d3` the 3,169-byte slab charge plus 3,072 RGB bytes yielded a peak of 6,241 and failed the lower bound. The updated test measures the successful peak in a fresh process, leaves one byte too little, checks rejection and retries at exact fit on the same block. It compares all RGB bytes and verifies rejection with no room for a header. The artificial filler drives the process peak to `SIZE_MAX`.

The [diagnostic](../imgengine/tests/benchmark/png_workspace_bench.c) directly exercises stb. With an 80×80 red-blue gradient, header scratch was 18,568 bytes and RGB was 19,200 bytes. The table gives the largest simultaneous charge above the slab, including RGB. The header probe was already released.

| JPEG source | Sequential bytes | Progressive bytes | Fault and recovery pairs |
| --- | ---: | ---: | ---: |
| CMYK | 63,761 | 115,021 | 12 + 16 |
| sRGB | 57,263 | 95,708 | 10 + 13 |
| Gray | 44,267 | 57,082 | 6 + 7 |

Use the build command under [Reproduce the allocation check](#reproduce-the-allocation-check), then run in the cached Ubuntu C container.

```bash
set -euo pipefail
for mode in none Plane; do
  for color in CMYK sRGB Gray; do
    convert -size 80x80 gradient:red-blue -colorspace "$color" -strip -interlace "$mode" JPEG:/work/sample
    /work/check /work/sample --faults
  done
done
```

ASan/UBSan and leak checks passed 64 JPEG and 94 PNG allocation failure and retry pairs. The eight PNG inputs used PNG8, PNG24, PNG32 and PNG48, each with and without Adam7. Neither stream echoed the input marker. A separate Clang TSan probe ran four callers for 250 iterations each after warm-up on each of progressive CMYK and PNG32. RGB matched the single-thread reference and the ledger returned to zero.

For parity, the same temporary GCC C17 `-O2` driver compared every RGB byte with `48e35d3` for all fourteen variants at 1×1, 31×17, 80×80, 121×79 and 320×240. All 70 matched. For timing, use one 1 MiB slab and one warm-up per process, then time 600 direct stb decodes with RGB comparison and block return using `CLOCK_THREAD_CPUTIME_ID`. Alternate parent and current order for eleven pairs on 80×80 inputs.

| Median CPU µs per decode | Parent | With workspace tracking |
| --- | ---: | ---: |
| CMYK sequential | 108.21 | 110.57 |
| CMYK progressive | 227.58 | 235.47 |
| PNG24 plain | 56.27 | 56.61 |
| PNG24 Adam7 | 123.13 | 127.08 |

The verifier shared the Docker host. All four timing ranges overlapped. These results characterize the tested small inputs and include comparison overhead.

### CORE-01 PNG workspace

Use one checked reservation for the temporary RGB result and two requests made by the bundled PNG reader. During the existing bounds check, track the compressed IDAT capacity. Start at the larger of 4096 and the first nonempty payload and double until the cumulative bytes fit. The initial filtered buffer needs `height * (ceil(width * depth / 8) * encoded_components + 1)` bytes. A palette stores one index per pixel. The filter byte belongs to each row. Reject a filtered size above the codec's signed length range. Neither the source nor the destination slab gets a second charge.

UBSan caught a null destination in a zero-length copy when an empty IDAT preceded the first nonempty one. The local [stb_image 2.30 guard](../imgengine/src/third_party/stb/stb_image.h) skips just that read, keeping chunk and CRC traversal intact. Retain the valid red-pixel regression when refreshing stb. This change triggered full CI in #194. See [current stb selection rules](CI_SCOPE_02_SELECTION_GATE.md#native-verification-by-language). No upstream code was imported.

This sum is the preflight reservation. Buffers have different lifetimes. The allocation hooks below cover subsequent demand during a full PNG load.

#### PNG growth and simultaneous allocations

After preflight the bridge opens a synchronous thread-local scope through `stbi_image_free`. The [reader hooks](../imgengine/src/third_party/stb/stb_image_impl.c) check addition and reserve only the excess of live bytes plus the new request over the amount already held. A replacement may coexist with its predecessor until `realloc` succeeds. A failed replacement leaves the old allocation owned. Retain the largest charge until cleanup, free any remaining allocation (including the input of a failed 16-to-8 conversion), and release the excess before the bridge releases its plan. An allocation failure returns `IMG_ERR_NOMEM` and the destination block is reusable.

The bundled PNG reader has at most four simultaneous owned buffers. Adam7 can retain the expanded stream, final canvas, current pass and filter scratch at once. IDAT is already freed at this stage. Replacements reuse a slot. Additional slots are refused. Recheck the bound and allocation order on reader updates. No heap metadata is required by the hooks. The PNG probe uses the bundled PNG header parser directly after chunk validation, avoiding an unrelated JPEG allocation. Thread-local metadata and allocator internals remain outside this count. This does not establish a job limit, total engine cap or peak RSS.

The safety suite rejects a one-byte shortfall and accepts exact capacity for a red 2×2 interlaced PNG (4,096 + 14 + 28 bytes) and an 80×80 indexed PNG (6,480 filtered + 6,400 indices + 19,200 RGB). The original decoder failed the interlaced rejection check. Split IDAT now requires 4,096 + 8,192 bytes during growth before it can reject the malformed stream. The existing 4,104-byte simple case remains unchanged.

On Ubuntu 24.04.5, ten 127×89 camera fixtures (PNG8/24/32/48/64 with and without interlacing) matched a separate malloc/realloc/free trace. For interlaced PNG64 the entry estimate was 255,494 bytes, live requests reached 318,186 bytes, and the new reservation reached 402,611 bytes including possible replacement overlap. The non-interlaced PNG64 charge stayed at 255,494. With ASan/UBSan and leak detection the diagnostic below passed 126 allocation failure and recovery pairs across the ten inputs. A separate four-thread probe injected each of 22 failures five times per thread for interlaced PNG64. Both ASan/UBSan with leaks and separate TSan runs passed 440 pairs with identical recovered RGB and zero final charge.

An alternating GCC `-O2` comparison against `77516c7` used the same interlaced PNG64, one 64 KiB slab, five warmups and 100 decodes per batch. Across 11 pairs, median thread CPU time per batch was 139.83 ms before (127.90–147.80) and 135.47 ms after (130.74–200.06). Final RGB bytes matched in each pair. Overlapping ranges on this developer host do not establish a speedup.

#### Reproduce the allocation check

After building the diagnostic below, pass `--faults` after the PNG or JPEG path to fail each observed allocation once. Each retry must return the original RGB bytes and leave only the slab reservation. To reproduce the ten inputs, run the format loop with `-interlace None` and then `-interlace PNG`. For sanitizer checks use Clang with `-O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all` and `ASAN_OPTIONS=detect_leaks=1`.

From `imgengine/` in the native C container, use the [single-thread diagnostic](../imgengine/tests/benchmark/png_workspace_bench.c) with a local PNG or JPEG that fits its 32 MiB slab. It exercises stb directly, including for JPEGs normally routed to TurboJPEG. For PNG it observes the last IDAT reallocation before the first filtered allocation and checks the reservation at full decode entry. Recheck that order when updating the codec.

```bash
cc -std=c17 -O2 -Iinclude -I. tests/benchmark/png_workspace_bench.c src/io/decoder/stb_bridge.c src/security/input_validator.c src/memory/{slab_create,slab_hot,slab_destroy,slab_lifecycle,slab_block_size,numa}.c src/third_party/stb/stb_image_impl.c -Wl,--wrap=malloc -Wl,--wrap=realloc -Wl,--wrap=stbi_load_from_memory -lturbojpeg -lnuma -lm -pthread -o /work/check
convert tests/fixtures/cc0_camera_landscape.jpg -strip -depth 8 PNG24:/work/camera.png
sha256sum /work/camera.png
/work/check /work/camera.png
for fmt in PNG8 PNG24 PNG32 PNG48 PNG64; do
 convert tests/fixtures/cc0_camera_landscape.jpg -resize 127x89! -strip "$fmt:/work/$fmt.png"
 /work/check "/work/$fmt.png"
done
convert -size 13x7 pattern:checkerboard -depth 1 -type bilevel /work/mono.png
convert tests/fixtures/cc0_camera_landscape.jpg -resize 127x89! -strip -interlace PNG PNG32:/work/interlaced.png
/work/check /work/mono.png
/work/check /work/interlaced.png
```

On 14 December 2026 all eight comparisons matched. For the 2048 by 1365 camera PNG below, the bridge at `ef8248bc1ccf06b58c11e6d3615da5917c42527f` counted only 8,386,560 RGB bytes. The new charge includes the 4,194,304-byte IDAT capacity after eight requests and 8,387,925 filtered bytes, for 20,968,789 bytes in total.

A separate GCC `-O2` probe linked each bridge against the same corrected reader. Reserve `SIZE_MAX - 33554432 - 20968789 + 1` after creating the slab. Time four calls with `CLOCK_MONOTONIC`, returning each successful block immediately. Release the synthetic charge, decode and hash the RGB output. Across five paired runs with the verifier active, the old bridge entered full decode 20 times (median 399.745 ms per four calls). The new bridge returned `IMG_ERR_NOMEM` before all 20 full decodes (median 0.0529 ms). All ten recovery hashes matched `2c5c692f7edd5dc2ca972ebca58ab65d250c40ca8dc59638343de4b56ea20aee`. This measures synthetic counter exhaustion only. Ordinary decode speed was not measured.

The safety test checks 4103 versus 4104 available bytes and a split stream crossing 4096 bytes by one. The fuzz harness replays successful PNGs at zero headroom. A local four-thread probe wrapped the actual reader, malloc and realloc. Each round covered success, a failed filtered allocation, failed IDAT allocation and a returned width mismatch. With four separate 64-byte pools, the counter reached 16,672 at the entry barrier, 256 after each round and zero after teardown. All 50 rounds passed separately with ASan/UBSan and TSan.

### Decode checks on 13 December 2026

The `safety_boundaries` regression failed on `8cdc807f90351bf48f0a78a23943d02a31343d9f` at the exhausted-pool check. The original test used a one-pixel PNG with a damaged compressed stream, restored the stream, left two then three bytes of counter headroom and checked exact RGB values and block reuse. The decoder fuzz target checks charge balance, success versus pointer state and single-block reuse after every dispatch.

A local stub for the pixel decoder synchronized four callers with separate one-block pools. It injected a null result, wrong width, wrong height and a successful result in every round. All 50 rounds passed separately with ASan/UBSan and ThreadSanitizer. Tracked bytes were 268 during decode, 256 after each round and zero after destruction.

### Reproduce the exhausted-pool measurement

On x86-64 Ubuntu 24.04 Docker with two CPUs and 4 GiB, run `convert tests/fixtures/cc0_camera_landscape.jpg -strip -depth 8 /work/camera.png` from the C source directory. The 2048 by 1365 PNG had SHA-256 `68dd6eaef7125e1879b9ece367993849cf962e5c01ffda35d80b68b34bb970e4`. Compile with GCC `-O2`, changing only the bridge from the baseline above. Wrap `stbi_load_from_memory` at link time to count calls. Hold the sole 8,386,560-byte block and time four consecutive `img_decode_stb` failures using `CLOCK_MONOTONIC`. Release the block, decode once and hash the RGB bytes outside the timed region.

Across five paired processes, median time per four rejections went from 435.0703 ms to 0.0925 ms. Full decode calls across the 20 rejections fell from 20 to zero. A verifier ran concurrently, so timings are illustrative and apply only to exhausted pools. All ten recovery outputs had SHA-256 `2c5c692f7edd5dc2ca972ebca58ab65d250c40ca8dc59638343de4b56ea20aee`. At full decoder entry the new count was 16,773,120 bytes, returning to 8,386,560 after the call.

## CORE-01 public JPEG ownership

For the built-in encoder, the [private output records](../imgengine/src/api/api_encoded.c) own the outstanding allocation capacity plus `sizeof(img_output_record_t)`. V1 JPEG, V2 layout and sheet results retain the reservation continuously from encoding through release. A private layout result carries the capacity until registration or private disposal. The public length describes readable bytes only.

The producer validates the JPEG and result metadata before publication. Registration checks capacity against length and addition against `SIZE_MAX`. It reserves only the [record](../imgengine/include/api/output_internal.h) when the producer already holds capacity. An unbounded custom encoder can return a plain allocation with zero reserved capacity. In that case registration reserves the reported payload and record together. Any additional custom storage remains unmeasured.

Failed insertion returns only the extra reservation. The producer still owns the unpublished allocation and frees it with its original charge. Registration failure leaves an empty public output and returns `IMGENGINE_STATUS_OUT_OF_MEMORY`.

A mutex protects a table of 257 pointer buckets. Each bucket is a linked list, so collisions and large outstanding sets increase lookup cost. The bucket count does not limit the number of outputs. Allocation and freeing happen outside the lock. Records belong to the loaded library instance and survive engine shutdown. The release function removes the matching record before freeing its JPEG and the record, then subtracts the saved charge, independent of the mutable public size. A zeroed output has nothing to release.

Callers must preserve the returned pointer, release the result exactly once through the matching API in the same library and synchronize any handoff between threads. A copied stale pointer cannot be distinguished from a new result at the same address. A forgotten release retains both the JPEG and the record. Tests check outstanding bytes explicitly because reachable records can keep allocations visible to the leak detector as live objects.

### JPEG handoff cost

On 14 December 2026 the Ubuntu 24.04.5 C service used GCC 13.3.0 on x86-64. The [handoff benchmark](../imgengine/tests/benchmark/jpeg_handoff_bench.c) warms one synthetic 32 × 32 frame, then measures thread CPU over 10,000 encode, register and release cycles. Each JPEG was 2,034 bytes. Eleven process pairs alternated order during local verification.

| Revision | Peak requested bytes | Median ns/cycle | Range ns/cycle | Outstanding |
| --- | ---: | ---: | ---: | ---: |
| #203 | 8,192 | 25,531.8 | 23,600.3–31,200.8 | 0 |
| Retained handoff | 10,226 | 26,010.2 | 24,501.0–27,216.2 | 0 |

The 1.9% median increase falls inside overlapping ranges. The peak includes the possible second allocation even when realloc can shrink in place. Neither figure establishes a throughput or RSS bound. The [camera check](#reproduce-the-retained-capacity-measurement) matched direct TurboJPEG on both revisions in ordinary and bounded modes. Each set of four results held 2,266,124 encoded bytes and 2,277,312 usable allocator bytes.

From the C source directory of each revision, point `BENCH` at the candidate benchmark source. Set `BASELINE=-DBENCH_BEFORE_HANDOFF` only for #203 (`a67807b`). Use separate processes for the library-lifetime peak.

```sh
gcc -std=c17 -O2 -Wall -Wextra -Werror -ffunction-sections -Iinclude -I. \
  ${BASELINE:-} "$BENCH" src/api/api_encoded.c src/io/encoder/encoder_entry.c \
  src/memory/slab_lifecycle.c -Wl,--gc-sections -lturbojpeg -pthread -o /work/handoff
/work/handoff
```

The [sanitized verifier probe](../imgengine/src/tests/test_engine_reservations.c) checks the charge inside realloc, refuses compaction, fails record allocation, retries and releases compact and full outputs after engine destruction with altered descriptor lengths. A temporary four-thread probe alternated bounded and ordinary encodes, refused half the shrink requests and checked the exact total before releasing each result on a neighboring thread. Clang TSan and GCC ASan/UBSan with leak detection each passed 4,000 transfers with zero outstanding after each group.

### Record accounting on 14 December 2026

The C17 test rejects a synthetic `SIZE_MAX` payload before addition, rejects one byte short of the combined reservation and accepts an exact fit. It also checks injected allocation failure and duplicate registration. A separate Clang TSan run repeated the four-thread release of 512 outputs 100 times, with zero outstanding bytes after every batch. The [isolated C23 test](M0_C17_PORTABILITY_AND_WASM_ADR.md#output-and-queue-checks-14-december-2026) holds both a queue and a registered output.

On Ubuntu 24.04 x86-64 with GCC 13.3 and `-O2`, a temporary benchmark alternated the order of ten paired runs against `26eecea`. Each run timed 1,000 batches of 512 allocations, registrations and FIFO releases with `CLOCK_THREAD_CPUTIME_ID`. For zero-based index i the payload was `1 + i / 4 + i % 4` bytes. Each batch had to return to zero.

| Revision | Bytes counted with 512 outputs | Median ns per output | Range in ns |
| --- | ---: | ---: | ---: |
| #199 | 33,792 | 104.5 | 94.43–111.27 |
| With records | 46,080 | 105.6 | 98.16–136.72 |

The 12,288 extra bytes represent 512 existing records of 24 bytes on this build. The code uses the actual type size. The timings overlap and exclude encoding and contention. That earlier counter excluded the fixed bucket table, allocator overhead and unused payload capacity. These measurements do not establish an RSS limit.

### Output lifetime checks on 13 December 2026

The `allocator_queue_ownership` CTest covers failed record allocation, overflow, duplicate registration and 512 outputs released by four threads. The public consumer holds JPEG and layout outputs across engine destruction, reads them on another thread and checks that repeated release of reset descriptors is harmless. Partial thread startup joins every successful caller before engine destruction.

A separate probe linked the ABI implementations to the internal library. The camera JPEG, 128 × 128 bounded layout and 128 × 128 centered sheet returned 566,531, 6,729 and 7,560 bytes respectively. After shutdown the parent revision reported zero while these outputs remained live. The new total was 580,820 bytes, then zero after out-of-order release on a second thread. The probe changed descriptor lengths before release. With ASan/UBSan and leak detection, forced registration failure for JPEG, ordinary layout, bounded layout and bounded sheet left all earlier charges intact.

A temporary single-threaded Ubuntu x86-64 microbenchmark used GCC with `-O2`, three repetitions of 262,144 operations and a monotonic clock. Each operation allocated 256 bytes, wrote the first byte and released the allocation in FIFO order. The tracked case also registered each output and used its paired release. Median elapsed nanoseconds per operation were as follows.

| Simultaneous buffers | Plain allocation and release | With tracking |
| ---: | ---: | ---: |
| 1 | 20.7 | 58.8 |
| 4 | 19.7 | 59.4 |
| 512 | 42.7 | 103.2 |

This measures bookkeeping on one thread. It excludes encoding and contention. That earlier payload-only count excluded allocator slack, the tracking records themselves, codec scratch, thread stacks and any Rust copy. It cannot establish a process budget.

## CORE-01 bounded JPEG destination capacity

The [bounded encoder](../imgengine/src/io/encoder/encoder_entry.c) still applies the [P9.3 preflight](P9_3_BOUNDED_OUTPUT_API_DESIGN.md) before allocation. The full TurboJPEG destination bound must fit the caller's budget. It is also charged to the shared backing counter before malloc. Counter overflow returns `IMG_ERR_NOMEM` without changing the existing total. The codec must use the supplied buffer with `TJFLAG_NOREALLOC`.

After validating the nonzero encoded length, use the same [overlap and shrink rules](#core-01-ordinary-jpeg-destinations) as the ordinary encoder. Errors before transfer free any destination and leave the output empty. The existing caller limit bounds an individual destination. It does not cover allocator overlap or the ownership record.

[Public registration](#core-01-public-jpeg-ownership) adopts the outstanding destination reservation. Allocator overhead, opaque codec internals and any Rust copy remain outside this charge. Per-job attribution and an aggregate admission limit remain open.

### Reproduce the retained capacity measurement

From the C source root in the Ubuntu C service, verify the CC0 camera JPEG SHA-256 is `95b1d6cdc0421f8582e0761f5509fa0f81aaf44b4905e87b651ea2dc6d574d5e`. Compile the [Linux benchmark](../imgengine/tests/benchmark/jpeg_destination_bench.c) with the allocator and encoder.

```sh
cc -std=c17 -O2 -Wall -Wextra -Werror -Iinclude \
  tests/benchmark/jpeg_destination_bench.c src/io/encoder/encoder_entry.c \
  src/memory/slab_lifecycle.c -lturbojpeg -pthread -o /work/bench
/work/bench
```

For the baseline, substitute only the encoder source from `af63e661d99c99b82be9dd5c99111e17e2153cfa`. The original benchmark at PR #187 used the ordinary path as its reference. The current version uses a direct TurboJPEG reference. Each fresh process decodes the 2048 × 1365 image and warms the encoder with the ordinary JPEG path. The timed region covers four sequential bounded encodes with a 16,812,032-byte limit each. All four results stay live for comparison against the reference. The program checks every byte and sums `malloc_usable_size` on those four buffers outside the timed region. No reference buffer contributes to the sum.

On 13 December 2026 the comparison used the Ubuntu 24.04.5 C service on x86-64 with GCC 13.3.0, glibc 2.39, two CPUs and a 4 GiB container limit. A five-pair pilot gave median wall times of 72.785 ms before and 75.731 ms after. To check the variation, a separate run used 30 pairs of fresh processes, alternating which binary ran first.

| Encoder | JPEG bytes | Usable bytes held | Median wall ms | Median CPU ms | Encodes/s at median wall time |
| --- | ---: | ---: | ---: | ---: | ---: |
| Parent | 2,266,124 | 67,256,256 | 74.584 | 74.568 | 53.63 |
| With shrink | 2,266,124 | 2,277,312 | 73.504 | 73.488 | 54.42 |

All 240 outputs in the 30 pairs matched their ordinary-path references byte for byte. Usable storage fell by 64,978,944 bytes (96.6%) for four retained results on this fixture. Allocator capacity differs from resident memory and peak usage. Timing varied between trials, so these results support a capacity reduction only.

The `bounded_encoder` CTest checks counter overflow, the full reservation at malloc, rollback, recovery and byte equivalence. Additional temporary linker probes forced initialization, compression and shrink failures and held four encoders at the compression boundary. The concurrency probe passed 20 rounds each with ASan/UBSan and ThreadSanitizer.

## CORE-01 thread-key ownership

The [caller context](../imgengine/src/api/api_process_common.c) uses a process-wide pthread key to hold a different pool and arena for each calling thread. Only access that key after both the once operation and key creation succeed. If creation fails, the once callback remains complete. Later calls continue using the existing engine pool fallback without a private scratch arena. No failed key can be queried during teardown.

If registration of a new context fails, destroy its pool and arena immediately. If clearing a previously registered context fails, the key still owns that context. Keep it intact for a later release or the thread-exit destructor. The [JPEG encoder](../imgengine/src/io/encoder/encoder_entry.c) follows the same rule when clearing a cached handle.

The Linux `safety_boundaries` CTest runs its key exhaustion case last in its own process. It acquires available keys until `EAGAIN`, checks the test engine pool with 256 backing bytes and its metadata remains the only backing charge, deletes its keys and checks fallback a second time. The failed initialization stays local to that test process. The separate `allocator_queue_ownership` test exercises successful binding and thread exit. The `bounded_encoder` test releases the cache twice.

On 13 December the exhaustion case failed before the fix. A temporary linker probe observed one key lookup during cleanup after injected creation failure, then zero after the fix. A separate ASan/UBSan probe injected a failed clear into both caches. It checked reuse, successful retry and thread exit, with zero remaining backing charges and one encoder destruction per handle. No ABI or public status change.

## CORE-01 combined backing reservations

The [internal counter](../imgengine/include/memory/reservation_internal.h) tracks slab, arena, queue backing, worker stack and guard, private layout state, temporary stb RGB, PNG workspace including growth, in-flight JPEG, published payload and ownership record reservations in one linked library instance. A caller thread can keep its pool alive across engine shutdown. Resetting the count on engine creation or destruction would lose those charges.

- Charge a slab for the rounded block size times the complete block count, plus `sizeof(img_slab_pool_t)` and one ownership byte per complete block. Charge an arena for the requested size rounded up to 64 bytes plus `sizeof(img_arena_t)`. Keep usable capacity separate.
- Check the addition and bitmap product before reserving the sum. Reserve once before allocating the descriptor. Keep the charge during construction, including bitmap and mutex setup. Release the same amount after freeing the final descriptor on failure or destruction.
- Slab borrowing, recycling, arena allocation and reset leave the backing count unchanged. The counter adds no operations to those paths.
- Relaxed atomic compare-and-exchange protects this single number. Each retry checks for overflow or underflow against the updated value. A rejected update preserves the prior count. Callers must still synchronize ownership and destruction independently.

The counter includes reservations in progress and [engine and thread records](#core-01-engine-and-thread-records). It excludes allocator overhead, remaining codec scratch, storage beyond custom encoder lengths, static and thread-local storage and non-worker thread stacks. A cached canvas borrowed from an existing slab is already covered by that slab. The global count alone cannot establish RSS or per-job usage. The layout measurements above track individual jobs separately. No new product limit or public symbol is introduced.

### Allocator observations on 14 December 2026

On Ubuntu x86-64 a slab requested as 257 bytes with 65-byte blocks has two complete 128-byte blocks. The 96-byte descriptor and two ownership bytes bring its charge to 354. A 65-byte arena charges 128 plus 24 bytes. The combined counter previously read 384 instead of 506. The test computes expectations from types and checks that borrowing and reset leave the total unchanged.

`allocator_queue_ownership` runs four writers before its synthetic boundary tests. Each retains 1,000 one-byte reservations and attempts 1,000 additions of `SIZE_MAX`. After joining, require 4,000 current bytes, 4,000 peak bytes and 4,000 overflows. Release all bytes and check that only current changes. Later synthetic reservations intentionally drive peak to `SIZE_MAX`. Use a fresh process for meaningful workload peaks. The [ledger design](lld.md#native-reservation-observations) describes why active reads cannot be treated as one snapshot.

Check descriptor charges at injected malloc failure, bitmap rollback, one byte short, exact fit, caller exit and partial engine startup. Use the live slab baseline in PNG diagnostics. The eight 80×80 gradient fixtures (PNG8, PNG24, PNG32 and PNG48 with and without interlace) passed 94 injected failure and byte-identical recovery pairs under ASan/UBSan and leak detection. Neither output stream contained the synthetic filename. See [measurement procedure](NATIVE_BENCHMARKING.md#reservation-counter-cost).

### Reservation checks on 13 December 2026

Run the `allocator_queue_ownership` CTest. Its synthetic near-`SIZE_MAX` charge checks exact fit, overflow rejection and underflow without requesting an enormous buffer. A 257-byte pool with 65-byte blocks and a 65-byte arena charge 256 + 128 bytes. The test checks borrowing, reset, separate destruction, allocator failure and a failed caller slab bitmap allocation. Four threads also create and destroy 1,000 arenas and 1,000 worker queues each. A separate thread binds the same caller context twice. Its 129 MiB charge disappears at thread exit while the test engine pool stays alive.

Before public payload tracking, a temporary portable Release probe linked the v1 implementation with the internal library. An injected `pthread_setspecific` failure rolled the caller charge back to zero. Retrying added 129 MiB and explicit cleanup removed it. Two one-worker runs with the camera JPEG each gave the following values.

| Stage | Combined slab and arena bytes |
| --- | ---: |
| Engine ready | 536,870,912 |
| 566,531-byte JPEG held | 672,137,216 |
| JPEG released | 672,137,216 |
| Engine destroyed on the calling thread | 0 |

The output allocation has separate ownership. The stable count across output release is expected. The separate key creation regression is described above.

## CORE-01 stress test startup and rollback

Both test groups need all four workers before the workload can begin. The slab group runs four allocators. The MPMC group runs two producers and two consumers. The test simulates a thread creation error at each of the four positions per group. A real failure before the scheduled position fails the test after cleanup.

The launcher publishes either cancellation or permission to start through an atomic flag. Each cancelled thread returns its own worker record so the launcher can check that it left the wait loop without entering the workload. The launcher joins every thread it started before reusing the gate or releasing shared resources. The final attempt starts the complete group and checks the ordinary ownership and exactly-once transfer invariants. A failed slab ownership check skips writes to the disputed block.

## CORE-01 whole-block slab reservations

Round the requested pool size and block size up to 64 bytes after checking for overflow. Divide the rounded capacity by the rounded block size to count complete blocks. Reject a count of zero. Multiplying this count by the rounded block size is bounded by the rounded capacity. Use that product for backing allocation, rollback, destruction and the address range accepted by the existing release check.

For a request of 257 bytes and a block size of 65, rounding yields 320 and 128 bytes. Both implementations lend two blocks. The revised allocator requests 256 bytes of backing storage, saving 64 requested bytes in this case. This measures the allocation request only. The engine's 512 MiB pool is already divisible by its block size.

The ownership test checks exhaustion, a one-past-end return, an interior return, duplicate recycling and subsequent reuse. The bitmap detects returns of blocks that are already free. Once an address has been borrowed again, callers must discard the prior reference because the pointer carries no generation number.

## CORE-01 arena and resource accounting

A successful aligned allocation returns an address divisible by the requested power of two. Padding depends on the address of the next free byte. Both padding and payload must fit the remaining capacity. A failed allocation leaves the offset unchanged. Default allocations promise 16-byte alignment and reserve payload space rounded up to 64 bytes. A zero-byte request may consume alignment padding and yields no writable bytes. Reset and destruction retain their existing lifetime rules.

Current resource ownership by path:

| Owner and lifetime | What to count |
| --- | --- |
| Engine | The API engine reserves one 512 MiB slab of sixteen 32 MiB blocks plus bookkeeping. Worker contexts and cached canvases borrow blocks from that same pool. Count its reservation once and track outstanding blocks separately. See [engine setup](../imgengine/src/api/api_init_engine.c) and [worker binding](../imgengine/src/api/api_init_workers.c). |
| API caller thread | On first use, the API context may reserve a 128 MiB slab and 1 MiB arena per calling thread. These can outlive one request. Track initialized TLS contexts separately from engine worker count. See [thread context creation and cleanup](../imgengine/src/api/api_process_common.c). |
| Render job and cache | On a cache miss, the render path can create a 1 MiB layout arena. Populating the final cache may also allocate a retained 1 MiB arena and another global slab block for the canvas. See [render preparation](../imgengine/src/runtime/job_prepare_render_stage.c). |
| Codec and output | During stb decode the temporary RGB buffer and its destination slab block coexist. The JPEG path allocates the TurboJPEG bound and checks the request ceiling on bounded calls. Account for encoder state and the lifetime of returned output through caller release. See [decode copy](../imgengine/src/io/decoder/stb_bridge.c) and [bounded encode](../imgengine/src/io/encoder/encoder_entry.c). |
| Thread stacks and runtime overhead | Record configured stack and guard reservations per worker through join. Measure actual mappings, private codec scratch and process/cgroup peaks under the same workload before setting an aggregate limit. |

This inventory describes reservations and ownership. Enforced per-job and engine budgets still require path-specific concurrency measurements, a limit decision and release of charges on failure, reset and teardown.

### Direct C ABI memory measurement on 12 December 2026

At `7d742d81300d08fcfbf987225fab32193478b088`, the portable Release `scheduler_c_baseline_bench` ran in the native C Compose service against the 690,175-byte repository camera JPEG (SHA-256 `95b1d6cdc0421f8582e0761f5509fa0f81aaf44b4905e87b651ea2dc6d574d5e`). Each process created one engine with one worker, ran two sequential warm-ups, then processed twelve requests at the indicated caller concurrency. Three fresh processes ran for each setting.

In the C-only service, configure a portable Release build with `IMGENGINE_BENCH=ON`, `IMGENGINE_LTO=OFF` and `IMGENGINE_ENABLE_DSL_CODEGEN=OFF`. Build the `scheduler_c_baseline_bench` target. Repeat this invocation for each caller count with `build` set to the configured build directory and `callers` set to 1, 2 or 4.

```sh
"$build/scheduler_c_baseline_bench" \
  --input /src/imgengine/tests/fixtures/cc0_camera_landscape.jpg --fixture camera \
  --iterations 12 --warmup 2 --concurrency "$callers"
```

| Callers | Peak process RSS in KiB by run | Measured completions |
| ---: | --- | ---: |
| 1 | 65,132 / 65,116 / 65,228 | 36/36 |
| 2 | 120,144 / 120,120 / 122,256 | 36/36 |
| 4 | 120,132 / 120,224 / 120,092 | 36/36 |

The public JPEG operation serializes processing on the engine lock. The benchmark uses the main thread for a single caller and spawns fresh caller threads per batch at higher concurrency. Linux process high-water RSS includes the warm-ups. The v1 API permits one active engine per process.

A second set of nine fresh containers ran the same workload and binary with a 4 GiB memory limit. Compilation occurred in a separate container. Read `/sys/fs/cgroup/memory/memory.max_usage_in_bytes` after each benchmark exited and divide by 1,024 for KiB. Each row represents three containers with one benchmark process per container.

| Callers | Process peak RSS in KiB by run | Cgroup peak charge in KiB by run | Measured completions |
| ---: | --- | --- | ---: |
| 1 | 65,072 / 65,200 / 65,076 | 63,832 / 63,812 / 63,604 | 36/36 |
| 2 | 120,100 / 120,212 / 120,088 | 118,788 / 118,560 / 118,900 | 36/36 |
| 4 | 120,092 / 120,116 / 120,096 | 121,024 / 118,800 / 118,572 | 36/36 |

Process RSS counts resident mappings. The cgroup high-water counter measures memory charged to this container and can account for shared pages differently. Both include warm-up activity. This first measurement used short-lived caller batches.

### Persistent C callers and decoder lifetime on 13 December 2026

The JPEG decoder caches one TurboJPEG handle per calling thread. A pthread key destructor releases it on thread exit. If key setup fails, decoding returns `IMG_ERR_NOMEM`. If registration fails, the decoder destroys the new handle immediately. The cache belongs to the caller thread and can outlive an engine.

The `safety_boundaries` regression rejects an invalid header twice on a short-lived thread and joins it before LeakSanitizer runs. With the previous decoder, this leaked 3,951 bytes in three allocations. Two real JPEG caller threads in the timing benchmark leaked 8,588 bytes in eight allocations. Both reproductions passed after the change with ASan, UBSan and leak detection enabled.

Use the portable Release build described above in the native C service. From the C source directory, run the following three times.

```sh
set -e
input=tests/fixtures/cc0_camera_landscape.jpg
convert "$input" -strip -depth 8 /work/camera.png
for file in "$input" /work/camera.png; do
    for callers in 1 2 4; do
        "$build/scheduler_c_baseline_bench" --memory-profile \
          --input "$file" --warmup 0 --iterations 8 --concurrency "$callers"
    done
done
```

Each process creates one engine with one worker. The engine serializes calls. Each caller thread handles an equal share of the requests and releases intermediate results. The coordinator measures the process before starting callers, while each holds its final JPEG, after releasing those outputs with callers still alive, and after joining all callers. Only use complete four-record JSONL sequences from successful processes. The timing mode is unchanged.

The table shows medians of three fresh processes per row. The four stage columns report RSS in KiB. VmSize and RSS are snapshots from `/proc/self/status`. The last column sums the actual lengths of retained JPEGs, which can be smaller than their allocated capacities.

| Input | Callers | Ready | Held | Released | Joined | Held VmSize (KiB) | JPEG bytes held |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| JPEG | 1 | 33628 | 50040 | 50040 | 35956 | 743628 | 566531 |
| JPEG | 2 | 33632 | 86312 | 86312 | 35996 | 948436 | 1133062 |
| JPEG | 4 | 33628 | 158852 | 158852 | 36008 | 1358052 | 2266124 |
| PNG | 1 | 36428 | 52828 | 52828 | 38840 | 746352 | 562637 |
| PNG | 2 | 36412 | 68740 | 68740 | 40512 | 951160 | 1125274 |
| PNG | 4 | 36252 | 100400 | 100400 | 43944 | 1360776 | 2250548 |

All 144 Release requests and a separate 48-request sanitizer run succeeded. Output release alone did not reduce sampled RSS in these Release runs. The drop after joining includes caller contexts and runtime effects. These measurements cannot isolate individual codec allocations, establish a peak, or set a safe concurrency limit. Aggregate accounting must include live caller contexts, stack reservations and outstanding outputs.

## Status

**CLOSED — VERIFIED.** Focused, subsystem, sanitizer, and authoritative Ubuntu
24.04 evidence passed. This document records source contracts and executed
evidence only. It does not establish product resource limits or production
readiness.

## Source-backed ownership model

| Boundary | Contract | Synchronization / owner | Teardown rule |
| --- | --- | --- | --- |
| Slab pool | `img_slab_alloc()` transfers one fixed block to the caller; `img_slab_free()` / `img_slab_recycle()` returns that exact block to the same pool. Invalid, interior, and duplicate frees are ignored. | Pool mutex serializes allocation/free and the allocation bitmap. | Pool destroy is externally synchronized: no borrower or allocator may remain. |
| Arena | `img_arena_alloc*()` returns a borrow into one arena; individual release is unsupported. `reset()` invalidates all earlier allocations and rewinds the offset. | Thread-confined / externally synchronized; source has no lock or atomic field. | Destroy invalidates all arena allocations; callers must not retain them. |
| SPSC queue | Push transfers a task pointer to exactly one consumer; pop transfers it to the consumer. | One producer and one consumer only. Scheduler admission locking serializes producers before a selected worker queue. | Destroy occurs after scheduler close/drain or residual rejection. |
| MPMC queue | Push transfers a pointer; successful pop transfers it to the popper. | Bounded Vyukov queue with atomic sequence/head/tail. | Destroy is externally synchronized after all producers/consumers stop and residual task pointers are resolved. |
| Scheduler task | `READY -> QUEUED -> RUNNING -> DONE`, or teardown `REJECTED`. | Scheduler admission lock plus C11 task-state acquire/release. | P7.4-C closes admission, drains workers, and rejects residual accepted tasks before queue release. |

`img_slab_create()` rolls back allocation bitmap, NUMA memory, and pool storage
on partial initialization failure. `img_scheduler_init()` rolls back worker
queues, MPMC queue, worker storage, and its mutex on later-stage failure.
The C2 test uses linker wrapping in its own test binary to exercise the
meaningful allocator failure points in slab, arena, SPSC, and MPMC setup;
production allocator behavior is unchanged.

## Findings

### C-003 — High: MPMC capacity rounding could not reject an unrepresentable size

Before remediation, `img_mpmc_init(SIZE_MAX)` called unchecked
next-power-of-two growth in `core/align.h`. The capacity counter wrapped to
zero and the loop did not terminate. The bounded pre-fix Docker probe timed
out after three seconds with exit 124.

The narrow fix validates representable power-of-two capacity and aligned cell
storage before allocation. The regression confirms prompt rejection. It does
not alter queue topology, ABI v1, or normal capacity semantics.

### C-004 - Moderate: SPSC construction did not reject a failed backing allocation

Before remediation, `img_queue_create()` returned a queue object even if its
`calloc` backing storage failed; later push/pop could dereference null storage.
The original fix rejected invalid shift widths and freed the wrapper on failure.
The current aligned allocation combines wrapper and slots. The C2 test injects
failure at this single allocation and verifies complete reservation rollback.

## Evidence table

| ID | Invariant | Source path | Test or experiment | Expected | Actual | Sanitizer | Status |
| --- | --- | --- | --- | --- | --- | --- | --- |
| C2-01 | slab allocation/release reuses the same block | `slab_hot.c` | focused ownership test | LIFO released block reused | PASS | focused ASAN/UBSAN/leak + full Ubuntu PASS | PASS |
| C2-02 | permitted slab concurrent alloc/free has no duplicate live block | `slab_hot.c`, `slab_internal.h` | four threads x 2,000 deterministic operations | no duplicate ownership or allocation loss | PASS | focused ASAN/UBSAN/leak + full Ubuntu PASS | PASS |
| C2-03 | arena reset reuses its base and invalidates prior borrows by contract | `arena_alloc*.c`, `arena_reset.c` | focused reset/reuse test | first aligned allocation repeats after reset | PASS | focused ASAN/UBSAN/leak + full Ubuntu PASS | PASS |
| C2-04 | arena allocation is not treated as thread-safe | `arena.h`, `arena_*.c` | source trace | explicitly thread-confined/external synchronization | no concurrent test claimed | N/A | PASS (contract) |
| C2-05 | SPSC pointer ownership and wraparound are preserved | `queue_{create,push,pop}.c` | deterministic fill/pop/wraparound test | FIFO transfer, full/empty behavior | PASS | focused ASAN/UBSAN/leak + full Ubuntu PASS | PASS |
| C2-06 | MPMC supports permitted multi-producer/multi-consumer transfer | `queue_mpmc_{init,push,pop}.c` | 2 producers + 2 consumers, 2,000 unique deterministic entries | each entry observed exactly once | PASS | focused ASAN/UBSAN/leak + full Ubuntu PASS | PASS |
| C2-07 | unrepresentable MPMC capacity returns rather than loops | `queue_mpmc_init.c`, `core/align.h` | pre-fix three-second timeout, post-fix regression | prompt rejection | pre-fix exit 124; post-fix PASS | focused ASAN/UBSAN/leak + full Ubuntu PASS | PASS |
| C2-08 | partial allocator initialization rolls back safely | slab/arena/SPSC/MPMC creation sources | test-binary failure injection for malloc/calloc/aligned allocation | clean null failure without exposed partial object | PASS | focused ASAN/UBSAN/leak + full Ubuntu PASS | PASS |
| C2-09 | accepted tasks are resolved across drain/shutdown | scheduler sources | preserved `test_scheduler_shutdown` | completed or terminally rejected before release | PASS | focused ASAN/UBSAN/leak + full Ubuntu PASS | PASS |
| C2-10 | decode/render/encode failure cleanup | API/runtime stage sources | native, API, and real-image suites | no leaked owned resources | PASS | ASAN/UBSAN/leak + full Ubuntu PASS | PASS |
| C2-11 | create/destroy lifecycle repetition | allocator/scheduler lifecycle sources | existing plus C2 focused tests | no leak or stale pointer finding | PASS | focused ASAN/UBSAN/leak + full Ubuntu PASS | PASS |
| C2-12 | worker teardown does not release caller-owned task input | worker loop and scheduler teardown sources | direct worker task using a caller-owned slab block; shutdown/drain then caller write/free | task reaches terminal state; caller block remains valid and releasable by its owner | PASS | focused ASAN/UBSAN/leak + full Ubuntu PASS | PASS |

## Executed verification

- Focused normal: Ubuntu 24.04 Docker build of
  `test_allocator_queue_ownership` with deterministic allocator failure
  injection: PASS.
- Focused sanitizer: Ubuntu 24.04 Docker build with ASAN, UBSAN, and leak
  detection of `test_allocator_queue_ownership`, `test_scheduler_shutdown`,
  and `test_safety_boundaries`: PASS.
- Subsystem evidence: the native CTest/regression and sanitizer suites, plus
  affected FFI, supervisor, and API tests: PASS.
- Authoritative evidence: the unchanged
  `IMGENGINE_VERIFY_JOBS=2 IMGENGINE_FUZZ_RUNS=5000 bash scripts/verify_linux.sh`
  Ubuntu 24.04 gate: PASS, including both 5,000-run fuzz gates, real-image,
  sandbox, native sanitizer, Rust/FFI, supervisor, and API checks.

## Explicit non-claims and gaps

- No product-level memory, queue, image, or concurrency limit is inferred from
  allocator implementation capacity.
- Arena concurrent allocation, reset, or destroy is not supported and is not
  tested as such.
- Slab/queue destruction while borrowers or producers remain is not supported;
  teardown must be externally synchronized.
- Failure injection covers allocation calls reached by the C2 test binary. It
  does not claim exhaustive injection of every process-wide allocator call or
  NUMA-runtime-specific failure mode.
