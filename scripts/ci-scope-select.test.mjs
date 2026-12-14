import { test } from 'node:test'
import { readFileSync } from 'node:fs'
import assert from 'node:assert/strict'
import { JOBS, classifyDiff, encodeOutputs, full, selectFromEvent } from './ci-scope-select.mjs'

const record = (path, status = 'M') => `${status}\0${path}\0`
const names = decision => JOBS.filter(id => decision.jobs[id])
const frontend = ['frontend-verification', 'frontend-browser-quality']
const rustJobs = ['rust-api-container']
const all = [...JOBS]
const cJobs = ['native-build-test', 'native-sanitizers', 'native-fuzz', 'docker-linux-verification']
const nativeJobs = ['native-build-test', 'native-sanitizers', 'native-fuzz', 'rust-api-container', 'docker-linux-verification']
for (const [path, expected] of [
  ['README.md', []], ['next.md', []], ['docs/README.md', []],
  ['docs/FRONTEND_F4_CONVERT_CONTRACT.md', []],
  ['imgengine-saas/frontend/pages/convert-image.vue', frontend],
  ['imgengine-saas/frontend/tests/browser/local-convert.spec.ts', frontend],
  ['imgengine-saas/frontend/assets/main.css', frontend],
  ['imgengine-saas/frontend/types/api.ts', [...frontend, 'rust-api-container']],
  ['imgengine-saas/frontend/server/api/sheet-render.post.ts', [...frontend, 'rust-api-container']],
  ['backend/imgengine-api/src/lib.rs', rustJobs],
  ['backend/imgengine-supervisor/src/lib.rs', rustJobs],
  ['imgengine/include/imgengine/api/v2/sheet.h', nativeJobs],
  ['backend/imgengine/src/sys.rs', rustJobs],
  ...['imgengine/src/a.c',
    '.github/workflows/ci.yml', 'scripts/ci-scope-select.mjs', 'infra/docker-compose.production.yml',
    'imgengine-saas/frontend/pnpm-lock.yaml', 'imgengine-saas/frontend/package.json',
    'docs/api-policy.md', 'docs/IMGENGINE_DOCKER_ONLY_DEVELOPMENT_POLICY.md',
    'Cargo.lock', 'Makefile', 'future-wasm/src/lib.rs', 'imgengine-saas/backend/app.py'].map(path => [path, all]),
]) test(`impact: ${path}`, () => assert.deepEqual(names(classifyDiff(record(path))), expected))
for (const [label, raw] of [
  ['empty', ''], ['truncated', 'M\0x'], ['delete', record('next.md', 'D')],
  ['rename', 'R100\0old\0new\0'], ['conflict', record('next.md', 'U')],
  ['traversal', record('../README.md')], ['control', record('README\n.md')],
  ['backslash', record('docs\\README.md')], ['oversized', record('next.md').repeat(10001)],
]) test(`fail closed: ${label}`, () => assert.deepEqual(names(classifyDiff(raw)), all))

test('frontend+status docs does not pull native', () => assert.deepEqual(names(classifyDiff(record('next.md') + record('imgengine-saas/frontend/pages/convert-image.vue'))), frontend))
test('mixed frontend and native requires all', () => assert.deepEqual(names(classifyDiff(record('imgengine/src/x.c') + record('imgengine-saas/frontend/pages/convert-image.vue'))), all))
test('frontend contract is documentation', () => assert.deepEqual(names(classifyDiff(record('README.md') + record('docs/FRONTEND_F4_CONVERT_CONTRACT.md'))), []))
test('outputs carry exact nine boolean jobs', () => {
  const s = encodeOutputs(classifyDiff(record('next.md')))
  assert.match(s, /version=ci-scope-02-v1/)
  assert.match(s, /frontend_browser_quality=false/)
  assert.equal(s.trim().split('\n').length, JOBS.length + 4)
})
const a = 'a'.repeat(40), b = 'b'.repeat(40), event = { pull_request: { number: 76, base: { sha: a }, head: { sha: b } } }
test('PR diff uses trusted SHA and read-only numeric PR ref', () => {
  const calls = []
  const out = selectFromEvent('pull_request', event, args => {
    calls.push(args)
    if (args[0] === 'rev-parse') return `${b}\n`
    if (args[0] === 'merge-base') return `${a}\n`
    if (args[0] === 'diff') return record('README.md')
    return ''
  })
  assert.deepEqual(names(out), [])
  assert.deepEqual(calls[0], ['fetch', '--no-tags', 'origin', '+refs/pull/76/head:refs/remotes/origin/ci-scope-pr-head'])
  assert.deepEqual(calls.at(-1), ['diff', '--name-status', '-z', '--find-renames', a, b, '--'])
})
test('changed or untrusted ref, invalid SHA, Git error are full', () => {
  const shas = selectFromEvent('pull_request', event, args => args[0] === 'rev-parse' ? a : '')
  assert.equal(shas.full, true)
  assert.equal(selectFromEvent('pull_request', { pull_request: { number: 76, base: { sha: '--oops' }, head: { sha: b } } }, () => assert.fail()).full, true)
  assert.equal(selectFromEvent('pull_request', event, () => { throw Error('network') }).full, true)
})
test('push, merge queue, unknown event always full', () => {
  for (const eventName of ['push', 'merge_group', 'workflow_dispatch', 'pull_request_target']) assert.deepEqual(names(selectFromEvent(eventName, {}, () => assert.fail())), all)
})
test('full policy has no missing job', () => assert.deepEqual(names(full()), all))

// Mandatory doc-sync must not turn an otherwise isolated frontend PR into full CI.
const planningDocs = ["AGENTS.md","skills.md","docs/engineering/live-status.md","imgengine-saas/frontend/AGENTS.md","docs/IMGENGINE_F6_SHARED_UI_DOMAIN_MONETIZATION_ROADMAP.md","docs/IMGENGINE_FRONTEND_EXCELLENCE_PROGRAM_F6.md","docs/IMGENGINE_FRONTEND_EXCELLENCE_F6_ACCEPTANCE_MATRIX.md","docs/IMGENGINE_COMMERCIAL_READINESS_AND_UNIT_ECONOMICS.md","docs/engineering/F6_SHARED_UI_HLD_LLD.md","docs/engineering/feature-budget.json"]
const shellPaths = ["imgengine-saas/frontend/app.vue","imgengine-saas/frontend/free-static/site/FreeSiteHeader.vue","imgengine-saas/frontend/free-static/pages/landing.vue","imgengine-saas/frontend/free-static/config/tools.ts"]
for (const path of planningDocs) test('planning only: ' + path, () => assert.deepEqual(names(classifyDiff(record(path))), []))
for (const path of shellPaths) test('shell + mandatory docs: ' + path, () => assert.deepEqual(names(classifyDiff(planningDocs.map(p => record(p)).join('') + record(path))), frontend))
test('PR 127 planning-only path set selects no runtime jobs', () => assert.deepEqual(names(classifyDiff([...planningDocs, 'README.md', 'next.md'].map(p => record(p)).join(''))), []))
for (const path of ['docs/releases/free/v1.0.0/release-manifest.json','docs/engineering/DOCUMENTATION_SYNC_CONTRACT.md','imgengine-saas/frontend/free-static/empty-server/unknown.ts','imgengine-saas/frontend/nuxt.config.ts','scripts/ci-scope-select.mjs','imgengine/src/a.c']) test('planning plus high-risk stays full: ' + path, () => assert.deepEqual(names(classifyDiff(record('AGENTS.md') + record(path))), all))
test('planning deletion still fails closed', () => assert.deepEqual(names(classifyDiff(record('AGENTS.md', 'D'))), all))

test('only existing Free presentation paths plus planning docs opt in', () => {
  for (const path of ['site/FreeSiteHeader.vue', 'site/FreeSiteFooter.vue', 'pages/landing.vue', 'config/tools.ts', 'config/products.ts']) {
    const d = classifyDiff(record('AGENTS.md') + record('imgengine-saas/frontend/free-static/' + path))
    assert.equal(d.freeOnly, true)
    assert.deepEqual(names(d), frontend)
    assert.match(encodeOutputs(d), /free_only=true/)
  }
})
test('mixed, added, unknown, config, native and full scope never opt in', () => {
  const freePath = 'imgengine-saas/frontend/free-static/pages/landing.vue'
  for (const path of ['imgengine-saas/frontend/app.vue', 'imgengine-saas/frontend/assets/css/tokens.css', 'imgengine-saas/frontend/pages/resize-image.vue', 'imgengine-saas/frontend/free-static/unknown.vue', 'imgengine-saas/frontend/nuxt.config.ts', 'imgengine/src/a.c', '.github/workflows/ci.yml']) {
    assert.equal(classifyDiff(record(freePath) + record(path)).freeOnly, false)
  }
  assert.equal(classifyDiff(record(freePath, 'A')).freeOnly, false)
  assert.equal(classifyDiff(record(freePath, 'D')).freeOnly, false)
  assert.equal(classifyDiff(record('README.md')).freeOnly, false)
  assert.equal(full().freeOnly, false)
})
test('Free-only workflow keeps static gates and normal mode fails safe', () => {
  const workflow = readFileSync(new URL('../.github/workflows/ci.yml', import.meta.url), 'utf8')
  for (const step of ['Run frontend unit tests', 'Build production Nuxt application', 'Generate Nuxt production output', 'Run local tool browser quality matrix']) {
    assert.ok(workflow.includes("      - name: " + step + "\n        if: ${{ needs.ci-scope.outputs.free_only != 'true' }}"))
  }
  for (const step of ['Generate static Free-only distribution (Docker Ubuntu 24.04)', 'Reject forbidden runtime, secrets, API and missing static routes', 'Record audited Free CSS and JavaScript size inventory', 'Run full local-tool and static-boundary browser matrix']) {
    assert.ok(workflow.includes('      - name: ' + step + '\n        working-directory:'))
  }
  assert.ok(workflow.includes("if: ${{ needs.ci-scope.outputs.free_only == 'true' }}"))
})

// Owner-approved ordinary protected-main frontend selection. Shared local tools
// retain both frontend suites; the isolated static spec may use static-only mode.
const push = { ref: 'refs/heads/main', before: a, after: b, created: false, deleted: false, forced: false }
const pushGit = raw => args => {
  if (args[0] === 'rev-parse') return args[1] === 'HEAD' || args[1] === b + '^' ? a : b
  if (args[0] === 'merge-base' && args[1] === '--is-ancestor') return ''
  if (args[0] === 'diff') return raw
  throw Error('unexpected git command')
}
test('main push selects only verified isolated or shared frontend boundaries', () => {
  const isolated = selectFromEvent('push', push, pushGit(record('imgengine-saas/frontend/free-static/site/FreeSiteHeader.vue') + record('AGENTS.md')))
  assert.deepEqual(names(isolated), frontend); assert.equal(isolated.freeOnly, true)
  const local = selectFromEvent('push', push, pushGit(record('imgengine-saas/frontend/pages/resize-image.vue')))
  assert.deepEqual(names(local), frontend); assert.equal(local.freeOnly, false)
  assert.deepEqual(names(selectFromEvent('push', push, pushGit(record('README.md')))), [])
})
test('main push fails closed for mixed, deleted, policy and unknown native roots', () => {
  for (const raw of [record('imgengine/src/a.c'), record('scripts/ci-scope-select.mjs'), record('.github/workflows/ci.yml'), record('imgengine-saas/frontend/free-static/config/tools.ts','D'), record('imgengine-saas/frontend/free-static/config/tools.ts') + record('backend/imgengine-api/src/lib.rs')]) {
    assert.equal(selectFromEvent('push', push, pushGit(raw)).full, true)
  }
})
test('main push requires previous checkout, validated ancestry and unforced event', () => {
  for (const event of [{...push, forced:true}, {...push, created:true}, {...push, ref:'refs/heads/other'}, {...push,before:'0'.repeat(40)}, {...push,after:'--help'}]) assert.equal(selectFromEvent('push',event,()=>assert.fail()).full,true)
  assert.equal(selectFromEvent('push',push,args=>args[0]==='rev-parse'?b:assert.fail()).full,true)
  assert.equal(selectFromEvent('push',push,args=>{if(args[0]==='merge-base')throw Error('not ancestor');return pushGit(record('README.md'))(args)}).full,true)
})
test('static-specific spec selects isolated lane; normal-mode local spec does not', () => {
  assert.equal(classifyDiff(record('imgengine-saas/frontend/tests/browser/free-static.spec.ts')).freeOnly,true)
  assert.equal(classifyDiff(record('imgengine-saas/frontend/tests/browser/local-resize.spec.ts')).freeOnly,false)
})

test('multi-commit main push cannot narrow verification', () => {
  assert.equal(selectFromEvent('push', push, args => args[0] === 'rev-parse' && args[1] === b + '^' ? 'c'.repeat(40) : pushGit(record('README.md'))(args)).full, true)
})

// GOV-FREE-SCOPE-01: actual post-#136 path inventory, no prefix exemption.
test('relocated Free shell paths plus synchronized metadata select static only', () => {
  const paths = ["imgengine-saas/frontend/free-static/site/FreeSiteHeader.vue","imgengine-saas/frontend/free-static/site/FreeSiteFooter.vue","imgengine-saas/frontend/free-static/pages/landing.vue","imgengine-saas/frontend/free-static/config/tools.ts","imgengine-saas/frontend/free-static/config/products.ts"]
  for (const path of paths) {
    const raw = record(path) + record('docs/engineering/feature-budget.json') + record('docs/engineering/F6_SHARED_UI_HLD_LLD.md') + record('AGENTS.md')
    const d = classifyDiff(raw)
    assert.equal(d.freeOnly, true)
    assert.deepEqual(names(d), frontend)
    assert.equal(selectFromEvent('push', push, pushGit(raw)).freeOnly, true)
    assert.equal(classifyDiff(record(path, 'A')).freeOnly, false)
    assert.equal(classifyDiff(record(path, 'D')).full, true)
  }
})
test('obsolete, unknown, legal, config and security paths remain fail closed', () => {
  for (const path of ["imgengine-saas/frontend/free-static/FreeSiteHeader.vue","imgengine-saas/frontend/free-static/landing.vue","imgengine-saas/frontend/free-static/tools.ts","imgengine-saas/frontend/free-static/site/new.vue","imgengine-saas/frontend/free-static/pages/privacy.vue","imgengine-saas/frontend/free-static/pages/terms.vue","imgengine-saas/frontend/free-static/site/FreeNoticeContact.vue","imgengine-saas/frontend/free-static/empty-server/new.ts","imgengine-saas/frontend/nuxt.config.ts","docs/security.md","docs/releases/free/v1.0.0/release-manifest.json"]) {
    assert.equal(classifyDiff(record(path)).full, true, path)
  }
})
test('shared stylesheet and Free editor presentation retain normal frontend mode', () => {
  for (const path of ['imgengine-saas/frontend/assets/css/tokens.css','imgengine-saas/frontend/app.vue','imgengine-saas/frontend/components/free/FreeEditorFeedback.vue']) {
    const d = classifyDiff(record('imgengine-saas/frontend/free-static/pages/landing.vue') + record(path))
    assert.deepEqual(names(d), frontend)
    assert.equal(d.freeOnly, false)
  }
})

const cGeometryTests = ['test_layout_properties', 'test_layout_crop_geometry', 'test_resize_kernel_equivalence']
  .map(name => 'imgengine/src/tests/' + name + '.c')
const rustGeometry = 'backend/imgengine-supervisor/src/geometry.rs'
const statusDocs = ['AGENTS.md', 'skills.md', 'next.md', 'README.md', 'docs/engineering/live-status.md'].map(p => record(p)).join('')
const allocatorDiff = [
  'imgengine/src/memory/arena_alloc.c', 'imgengine/src/memory/arena_alloc_aligned.c',
  'imgengine/include/memory/arena.h', 'imgengine/src/tests/test_allocator_queue_ownership.c',
  'imgengine/src/tests/test_safety_boundaries.c', 'docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md',
  'infra/NATIVE_PHASES.md',
]
for (const [label, paths, phase, jobs] of [
  ['PR #180 with all accompanying documents', allocatorDiff, 'c-only', cJobs],
  ['geometry', cGeometryTests, 'c-only', cJobs],
  ['C CLI', ['imgengine/src/cmd/imgengine/args_usage_options_runtime.c'], 'c-only', cJobs],
  ['Rust supervisor', [rustGeometry], 'rust-only', rustJobs],
  ['Rust FFI', ['backend/imgengine-ffi-smoke/src/main.rs'], 'rust-only', rustJobs],
  ['C ABI consumer', ['imgengine/tests/abi/test_real_image_consumer.c'], 'c-then-rust', nativeJobs],
  ['mixed native', [rustGeometry, ...allocatorDiff], 'c-then-rust', nativeJobs],
]) test(label + ' selects the same phase for PR and validated main push', () => {
  for (const order of [paths, [...paths].reverse()]) {
    const patch = order.map(path => record(path)).join('') + statusDocs
    const decision = classifyDiff(patch)
    assert.deepEqual(names(decision), jobs)
    assert.equal(decision.reason, phase)
    assert.equal(decision.freeOnly, false)
    assert.deepEqual(selectFromEvent('push', push, pushGit(patch)), decision)
  }
})

test('new source under a recognized native root selects its language', () => {
  assert.deepEqual(names(classifyDiff(record('imgengine/src/memory/fresh.c', 'A'))), cJobs)
  assert.deepEqual(names(classifyDiff(record('backend/imgengine/src/fresh.rs', 'A'))), rustJobs)
})

test('unrelated runtimes, unknown inputs and security-sensitive changes retain full coverage', () => {
  for (const other of ['imgengine-saas/frontend/pages/crop-image.vue', 'imgengine/src/third_party/codec.c',
    'imgengine/src/security/input_validator.c', 'imgengine/src/startup/engine_init_sandbox.c',
    'backend/imgengine-api/src/auth.rs', 'imgengine/CMakeLists.txt', 'backend/imgengine-api/Cargo.lock',
    'backend/imgengine-supervisor/Cargo.toml', 'backend/unknown/src/lib.rs', 'imgengine/src/unknown/new.c',
    'infra/scripts/check-rust-sdk.sh', 'docs/releases/README.md', '.github/workflows/ci.yml']) {
    for (const paths of [[cGeometryTests[0], other], [other, cGeometryTests[0]]]) {
      const patch = paths.map(path => record(path)).join('') + statusDocs
      assert.deepEqual(names(classifyDiff(patch)), all)
      assert.equal(selectFromEvent('push', push, pushGit(patch)).full, true)
    }
  }
  assert.deepEqual(names(classifyDiff(record(rustGeometry) + record('docs/api.md'))), rustJobs)
})

test('native isolation applies to steps inside jobs and retains the full verifier by default', () => {
  const workflow = readFileSync(new URL('../.github/workflows/ci.yml', import.meta.url), 'utf8')
  assert.ok(workflow.includes('reason: ${{ steps.select.outputs.reason }}'))
  for (const step of ['Set up Rust toolchain', 'Run Rust supervisor tests',
    'Build the repository verification image', 'Run native, Rust, sanitizer, sandbox, and fuzz gates inside Docker']) {
    assert.ok(workflow.includes('- name: ' + step + "\n        if: ${{ needs.ci-scope.outputs.reason != 'c-only' }}"), step)
  }
  for (const step of ['Build production Nuxt image', 'Start Nuxt server with private Rust API credentials',
    'Exercise browser-facing P12 Nuxt proxy without an API key']) {
    assert.ok(workflow.includes('- name: ' + step + "\n        if: ${{ needs.ci-scope.outputs.reason != 'c-then-rust' && needs.ci-scope.outputs.reason != 'rust-only' }}"), step)
  }
  const job = workflow.split('\n  docker-linux-verification:\n')[1].split('\n  ci-gate:\n')[0]
  assert.ok(job.includes("needs.ci-scope.outputs.reason == 'c-only' || needs.ci-scope.outputs.reason == 'c-then-rust'"))
  assert.ok(job.includes('PHASE: ${{ needs.ci-scope.outputs.reason }}'))
  assert.ok(job.includes('bash infra/scripts/check-native-handoff.sh "$PHASE"'))
  assert.match(job, /if \[\[ "\$PHASE" == c-only \]\]; then[\s\S]+verify_linux\.sh c-only[\s\S]+echo "completed=\$PHASE"/)
  assert.ok(job.includes('bash scripts/verify_linux.sh'))
  assert.ok(workflow.includes("Build production Rust API image\n        if: needs.ci-scope.outputs.reason != 'rust-only'"))
  assert.match(workflow, /bash infra\/scripts\/check-rust-sdk\.sh\s+echo "completed=rust-only"/)
})

for (const [path, expected, status] of [
  ['imgengine-saas/frontend/pages/new.vue', frontend, 'A'],
  ['imgengine-saas/frontend/components/unknown.vue', frontend],
  ['docs/ASTRA_NATIVE_FIRST_HANDOFF.md', []],
  ['docs/NATIVE_FIRST_ENGINEERING_ROADMAP.md', []],
  ['docs/CI_SCOPE_02_SELECTION_GATE.md', []],
  ['scripts/ci-scope-gate.test.mjs', []],
  ['.github/workflows/native-coverage.yml', []],
  ['.github/workflows/native-coverage.yml', all, 'A'],
  ['infra/scripts/test-run-p8-vps-sim-parser.ps1', ['infra-p8-parser']],
  ['infra/scripts/run-p8-vps-sim.ps1', ['infra-p8-parser']],
  ['infra/docker-compose.native-c.yml', cJobs],
  ['infra/docker-compose.native-integration.yml', nativeJobs],
  ['infra/scripts/check-native-handoff.sh', nativeJobs],
  ['imgengine-saas/scripts/integration_smoke.sh', ['saas-integration']],
  ['imgengine-saas/scripts/frontend_proxy_smoke.sh', [...frontend, ...rustJobs]],
  ['imgengine/abi/exported_symbols.json', nativeJobs],
  ['backend/imgengine-api/src/auth.rs', all],
  ['scripts/ci-native-sdk.mjs', all],
]) test(`PR and validated push with mandatory docs: ${status || 'M'} ${path}`, () => {
  const patch = statusDocs + record(path, status)
  const pr = selectFromEvent('pull_request', event, args => {
    if (args[0] === 'rev-parse') return b
    if (args[0] === 'merge-base') return a
    if (args[0] === 'diff') return patch
    if (args[0] !== 'fetch') throw Error('unexpected command')
  })
  assert.deepEqual(names(pr), expected)
  assert.deepEqual(selectFromEvent('push', push, pushGit(patch)), pr)
})

const stb = 'imgengine/src/third_party/stb/stb_image.h'
test('PR #194 selects C on PR and main including its new benchmark and modified bundled reader', () => {
  const patch = statusDocs + record('docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md') +
    record('imgengine/include/memory/reservation_internal.h') +
    record('imgengine/src/io/decoder/stb_bridge.c') + record('imgengine/src/tests/test_safety_boundaries.c') +
    record(stb) + record('imgengine/tests/benchmark/png_workspace_bench.c', 'A') +
    record('imgengine/tests/fuzz/target_decoder.c')
  const decision = classifyDiff(patch)
  assert.deepEqual(names(decision), cJobs)
  assert.equal(decision.reason, 'c-only')
  assert.deepEqual(selectFromEvent('push', push, pushGit(patch)), decision)
  assert.deepEqual(names(classifyDiff(patch + record(rustGeometry))), nativeJobs)
})

test('only modifications to the two existing private stb files qualify', () => {
  for (const path of [stb, 'imgengine/src/third_party/stb/stb_image_impl.c']) {
    assert.deepEqual(names(classifyDiff(record(path))), cJobs)
    for (const status of ['A', 'D', 'R100', 'T'])
      assert.equal(classifyDiff(record(path, status)).full, true)
  }
  for (const path of [stb + '.bak', stb.replace('image', 'write'), 'imgengine/src/third_party/stb/other.c',
    'imgengine/src/security/input_validator.c', '.github/workflows/ci.yml', 'imgengine/CMakeLists.txt'])
    assert.equal(classifyDiff(record(stb) + record(path)).full, true)
})
