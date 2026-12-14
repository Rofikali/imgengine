import { pathToFileURL } from 'node:url'
import { JOBS, NATIVE_PHASE_JOBS, OUTPUT_KEYS } from './ci-scope-select.mjs'

export function verifyNeeds(needs) {
  if (!needs || typeof needs !== 'object' || Array.isArray(needs)) throw Error('invalid needs payload')
  const scope = needs['ci-scope']
  const policy = needs['ci-policy']
  if (scope?.result !== 'success' || policy?.result !== 'success') throw Error('scope or policy checker did not pass')
  const outputs = scope.outputs
  if (!outputs || !['ci-scope-02-v1', 'bootstrap-full-v1'].includes(outputs.version)) throw Error('unknown or missing classifier version')
  if (outputs.mode !== 'full' && outputs.mode !== 'selective') throw Error('unknown classification mode')
  if (outputs.version === 'bootstrap-full-v1' && outputs.mode !== 'full') throw Error('bootstrap must run full CI')
  let selected = 0
  for (const job of JOBS) {
    const selection = outputs[OUTPUT_KEYS[job]]
    const actual = needs[job]?.result
    if (selection !== 'true' && selection !== 'false') throw Error(`invalid classifier flag for ${job}`)
    if (outputs.version === 'bootstrap-full-v1' && selection !== 'true') throw Error('bootstrap omitted required test')
    if (!['success', 'failure', 'cancelled', 'skipped'].includes(actual)) throw Error(`missing or unknown job status: ${job}`)
    if (selection === 'true') {
      selected++
      if (actual !== 'success') throw Error(`required ${job} was ${actual}, not success`)
    } else if (actual !== 'skipped') {
      throw Error(`unselected ${job} ran unexpectedly (${actual})`)
    }
  }
  if (outputs.mode === 'full' && selected !== JOBS.length) throw Error('full mode omitted tests')
  if (outputs.mode === 'selective' && selected === JOBS.length) throw Error('selective mode selected all jobs')
  const dockerPhase = needs['docker-linux-verification'].outputs?.native_phase || ''
  const rustPhase = needs['rust-api-container'].outputs?.native_phase || ''
  if (rustPhase && (rustPhase !== 'rust-only' || dockerPhase)) throw Error('invalid Rust consumer evidence')
  if (dockerPhase === 'rust-only') throw Error('wrong Rust consumer job')
  const completedPhase = rustPhase || dockerPhase
  if (outputs.mode === 'selective' && outputs.docker_linux_verification === 'true' &&
      !Object.hasOwn(NATIVE_PHASE_JOBS, outputs.reason)) {
    throw Error('missing native phase for selective Docker verification')
  }
  for (const [phase, jobs] of Object.entries(NATIVE_PHASE_JOBS)) {
    const matches = selected === jobs.length && jobs.every(id => outputs[OUTPUT_KEYS[id]] === 'true')
    if (matches || outputs.reason === phase || completedPhase === phase) {
      if (!matches || outputs.reason !== phase || completedPhase !== phase) {
        throw Error('native phase selection and completed Docker step disagree')
      }
    }
  }
  if (completedPhase && !Object.hasOwn(NATIVE_PHASE_JOBS, completedPhase)) throw Error('unknown completed native phase')
  // Older trusted-base selectors do not emit this flag. Missing means normal mode.
  if (![undefined, '', 'false', 'true'].includes(outputs.free_only)) throw Error('invalid Free-only flag')
  if (outputs.free_only === 'true') {
    if (outputs.mode !== 'selective' || selected !== 2 ||
        outputs.frontend_verification !== 'true' || outputs.frontend_browser_quality !== 'true') {
      throw Error('Free-only mode requires exactly both frontend jobs')
    }
  }
  return { mode: outputs.mode, selected, skipped: JOBS.length - selected }
}

if (process.argv[1] && import.meta.url === pathToFileURL(process.argv[1]).href) {
  try {
    const result = verifyNeeds(JSON.parse(process.env.CI_NEEDS_JSON ?? ''))
    console.log(`CI-SCOPE-02 PASS: ${result.selected} selected jobs succeeded; ${result.skipped} correctly skipped; mode=${result.mode}`)
  } catch (error) {
    console.error(`::error::CI-SCOPE-02 FAIL: ${error.message}`)
    process.exitCode = 1
  }
}
