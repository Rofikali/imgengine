import { test } from 'node:test'
import assert from 'node:assert/strict'
import { JOBS, NATIVE_PHASE_JOBS, OUTPUT_KEYS } from './ci-scope-select.mjs'
import { verifyNeeds } from './ci-scope-gate.mjs'
const fixture = (selected = JOBS, mode = 'full') => {
  const needs = {
    'ci-scope': { result: 'success', outputs: { version: 'ci-scope-02-v1', mode } },
    'ci-policy': { result: 'success', outputs: {} },
  }
  for (const job of JOBS) {
    const enabled = selected.includes(job)
    needs['ci-scope'].outputs[OUTPUT_KEYS[job]] = String(enabled)
    needs[job] = { result: enabled ? 'success' : 'skipped', outputs: {} }
  }
  return needs
}
test('all jobs actual PASS meets full policy', () => assert.equal(verifyNeeds(fixture()).selected, JOBS.length))
test('docs-only selected jobs none, all explicitly skipped', () => assert.equal(verifyNeeds(fixture([], 'selective')).skipped, JOBS.length))
test('frontend-only must pass both Nuxt checks', () => assert.equal(verifyNeeds(fixture(['frontend-verification', 'frontend-browser-quality'], 'selective')).selected, 2))
for (const bad of ['failure', 'cancelled', 'skipped']) test(`selected native job ${bad} blocks`, () => {
  const needs = fixture(); needs['native-build-test'].result = bad
  assert.throws(() => verifyNeeds(needs))
})
test('an accidentally skipped required browser blocks', () => {
  const n = fixture(['frontend-verification', 'frontend-browser-quality'], 'selective')
  n['frontend-browser-quality'].result = 'skipped'
  assert.throws(() => verifyNeeds(n))
})
test('unexpected execution and missing jobs fail closed', () => {
  const n = fixture([], 'selective'); n['native-fuzz'].result = 'success'
  assert.throws(() => verifyNeeds(n))
  const missing = fixture(); delete missing['native-build-test']
  assert.throws(() => verifyNeeds(missing))
})
test('selector/policy failure, unknown schema and missing output fail', () => {
  const n = fixture(); n['ci-scope'].result = 'failure'
  assert.throws(() => verifyNeeds(n))
  const p = fixture(); p['ci-policy'].result = 'skipped'
  assert.throws(() => verifyNeeds(p))
  const v = fixture(); v['ci-scope'].outputs.version = 'tampered'
  assert.throws(() => verifyNeeds(v))
  const m = fixture(); delete m['ci-scope'].outputs.native_build_test
  assert.throws(() => verifyNeeds(m))
})
test('bootstrap fallback requires full nine-job execution', () => {
  const n = fixture(); n['ci-scope'].outputs.version = 'bootstrap-full-v1'
  assert.equal(verifyNeeds(n).selected, JOBS.length)
  n['ci-scope'].outputs.native_build_test = 'false'
  assert.throws(() => verifyNeeds(n))
})
test('full mode cannot omit jobs', () => {
  const n = fixture([], 'full')
  assert.throws(() => verifyNeeds(n))
})

test('Free-only scope requires exactly both successful frontend jobs', () => {
  const n = fixture(['frontend-verification', 'frontend-browser-quality'], 'selective')
  n['ci-scope'].outputs.free_only = 'true'
  assert.equal(verifyNeeds(n).selected, 2)
  n['frontend-browser-quality'].result = 'skipped'
  assert.throws(() => verifyNeeds(n))
})
test('Free-only flag fails closed for incompatible or invalid scope', () => {
  for (const n of [fixture(), fixture([], 'selective'), fixture(['frontend-verification', 'rust-api-container'], 'selective')]) {
    n['ci-scope'].outputs.free_only = 'true'
    assert.throws(() => verifyNeeds(n), /Free-only mode/)
  }
  const n = fixture()
  n['ci-scope'].outputs.free_only = 'unexpected'
  assert.throws(() => verifyNeeds(n), /invalid Free-only flag/)
})

for (const [phase, jobs] of Object.entries(NATIVE_PHASE_JOBS)) {
  test(phase + ' requires a matching successful Docker phase and matrix', () => {
    const n = fixture(jobs, 'selective')
    const outputs = n['ci-scope'].outputs
    outputs.reason = phase
    const docker = n[phase === 'rust-only' ? 'rust-api-container' : 'docker-linux-verification']
    assert.throws(() => verifyNeeds(n), /native phase/)
    docker.outputs.native_phase = 'unexpected'
    assert.throws(() => verifyNeeds(n))
    docker.outputs.native_phase = phase
    assert.equal(verifyNeeds(n).selected, jobs.length)
    delete outputs.reason
    assert.throws(() => verifyNeeds(n))
    outputs.reason = phase
    delete docker.outputs.native_phase
    delete outputs.reason
    assert.throws(() => verifyNeeds(n))
    docker.outputs.native_phase = phase
    outputs.reason = phase
    outputs[OUTPUT_KEYS[jobs[0]]] = 'false'
    n[jobs[0]].result = 'skipped'
    assert.throws(() => verifyNeeds(n))
  })
}

test('a partial native matrix cannot lose both selection and completion evidence', () => {
  const n = fixture(['native-build-test', 'docker-linux-verification'], 'selective')
  assert.throws(() => verifyNeeds(n), /native phase/)
})

test('Rust consumer evidence cannot come from a skipped Docker job', () => {
  const n = fixture(['rust-api-container'], 'selective')
  n['ci-scope'].outputs.reason = 'rust-only'
  n['docker-linux-verification'].outputs.native_phase = 'rust-only'
  assert.throws(() => verifyNeeds(n))
})
