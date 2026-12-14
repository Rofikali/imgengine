import { execFileSync } from 'node:child_process'
import { appendFileSync, readFileSync } from 'node:fs'
import { pathToFileURL } from 'node:url'

export const JOBS = Object.freeze([
  'infra-p8-parser', 'native-build-test', 'native-sanitizers', 'native-fuzz',
  'saas-integration', 'frontend-verification', 'frontend-browser-quality',
  'rust-api-container', 'docker-linux-verification',
])
export const OUTPUT_KEYS = Object.freeze(Object.fromEntries(JOBS.map(id => [id, id.replaceAll('-', '_')])))
const ALL = new Set(JOBS)
const SHA = /^[a-f0-9]{40}$/

function result(jobs, reason, freeOnly = false) {
  const full = jobs.size === JOBS.length
  return { version: 'ci-scope-02-v1', full, reason, freeOnly, jobs: Object.fromEntries(JOBS.map(id => [id, jobs.has(id)])) }
}
export function full(reason = 'fail-closed') { return result(ALL, reason) }
const select = (...names) => new Set(names)
const FRONTEND = select('frontend-verification', 'frontend-browser-quality')
const HTTP = select(...FRONTEND, 'rust-api-container')
const POLICY = new Set()
const P8 = select('infra-p8-parser')
const SAAS = select('saas-integration')

// Exact planning/agent Markdown paths only: executable policy and release/security docs remain full.
const PLANNING_DOCS = new Set([
  "AGENTS.md",
  "skills.md",
  "docs/engineering/live-status.md",
  "imgengine-saas/frontend/AGENTS.md",
  "docs/IMGENGINE_F6_SHARED_UI_DOMAIN_MONETIZATION_ROADMAP.md",
  "docs/IMGENGINE_FRONTEND_EXCELLENCE_PROGRAM_F6.md",
  "docs/IMGENGINE_FRONTEND_EXCELLENCE_F6_ACCEPTANCE_MATRIX.md",
  "docs/IMGENGINE_COMMERCIAL_READINESS_AND_UNIT_ECONOMICS.md",
  "docs/engineering/F6_SHARED_UI_HLD_LLD.md",
  // Non-executable, agent-maintained attempt records; never authority for scope.
  "docs/engineering/feature-budget.json"
])
const FREE_ONLY = new Set([
  'imgengine-saas/frontend/free-static/site/FreeSiteHeader.vue',
  'imgengine-saas/frontend/free-static/site/FreeSiteFooter.vue',
  'imgengine-saas/frontend/free-static/pages/landing.vue',
  'imgengine-saas/frontend/free-static/config/tools.ts',
  'imgengine-saas/frontend/free-static/config/products.ts',
  'imgengine-saas/frontend/tests/browser/free-static.spec.ts',
])
const REVIEWED_LOCAL_FRONTEND = new Set([
  "imgengine-saas/frontend/app.vue",
  "imgengine-saas/frontend/assets/css/tokens.css",
  "imgengine-saas/frontend/pages/resize-image.vue",
  "imgengine-saas/frontend/pages/crop-image.vue",
  "imgengine-saas/frontend/pages/compress-image.vue",
  "imgengine-saas/frontend/pages/rotate-image.vue",
  "imgengine-saas/frontend/pages/convert-image.vue",
  "imgengine-saas/frontend/composables/useLocalResize.ts",
  "imgengine-saas/frontend/composables/useLocalCompress.ts",
  "imgengine-saas/frontend/composables/useLocalConvert.ts",
  "imgengine-saas/frontend/utils/local-resize.ts",
  "imgengine-saas/frontend/utils/local-resize.test.ts",
  "imgengine-saas/frontend/tests/browser/local-resize.spec.ts",
  "imgengine-saas/frontend/utils/local-crop.ts",
  "imgengine-saas/frontend/utils/local-crop.test.ts",
  "imgengine-saas/frontend/tests/browser/local-crop.spec.ts",
  "imgengine-saas/frontend/utils/local-compress.ts",
  "imgengine-saas/frontend/utils/local-compress.test.ts",
  "imgengine-saas/frontend/tests/browser/local-compress.spec.ts",
  "imgengine-saas/frontend/utils/local-rotate.ts",
  "imgengine-saas/frontend/utils/local-rotate.test.ts",
  "imgengine-saas/frontend/tests/browser/local-rotate.spec.ts",
  "imgengine-saas/frontend/utils/local-convert.ts",
  "imgengine-saas/frontend/utils/local-convert.test.ts",
  "imgengine-saas/frontend/tests/browser/local-convert.spec.ts",
  "imgengine-saas/frontend/utils/local-canvas-fallback.ts",
  "imgengine-saas/frontend/tests/browser/tool-navigation.spec.ts",
  "imgengine-saas/frontend/tests/browser/orientation.ts",
  "imgengine-saas/frontend/tests/browser/static-payload.ts"
])

// Only modifications to the existing private PNG/JPEG reader qualify.
const STB_READER = new Set([
  'imgengine/src/third_party/stb/stb_image.h',
  'imgengine/src/third_party/stb/stb_image_impl.c',
])
const C_INTERNAL = /^imgengine\/(?:src|include)\/(?:arch|cmd|cold|core|hot|io|memory|observability|pipeline|plugins|runtime|startup|tests|tools)\/(?:[\w-]+\/)*[\w-]+\.[ch]$/
const C_TEST = /^imgengine\/tests\/(?:benchmark|fuzz)\/[\w-]+\.[ch]$/
const C_API = /^imgengine\/(?:(?:src|include)\/api|include\/imgengine\/api|tests\/abi)\/(?:[\w-]+\/)*[\w-]+\.[ch]$/
const RUST_SOURCE = /^backend\/imgengine(?:-ffi-smoke|-supervisor|-api)?\/src\/(?:[\w-]+\/)*[\w-]+\.rs$/
const NATIVE_DOCS = new Set([
  'docs/P7_4_C2_ALLOCATOR_QUEUE_OWNERSHIP.md', 'infra/NATIVE_PHASES.md',
  'imgengine/README.md', 'imgengine/AGENTS.md', 'backend/AGENTS.md',
  'backend/README.md', 'imgengine/tests/fixtures/README.md',
  'docs/ASTRA_NATIVE_FIRST_HANDOFF.md', 'docs/ADR_NATIVE_FIRST_2026-12-11.md',
  'docs/M0_C17_PORTABILITY_AND_WASM_ADR.md', 'infra/README.md', 'infra/AGENTS.md',
  'docs/CI_SCOPE_02_SELECTION_GATE.md', 'docs/ABI.md', 'docs/RUST_FFI.md',
  'docs/RUST_SUPERVISOR.md', 'docs/ENGINE_SPEC.md', 'docs/NATIVE_BENCHMARKING.md',
])

const cJobs = ['native-build-test', 'native-sanitizers', 'native-fuzz', 'docker-linux-verification']
export const NATIVE_PHASE_JOBS = Object.freeze({
  'c-only': cJobs,
  'rust-only': ['rust-api-container'],
  'c-then-rust': [...cJobs, 'rust-api-container'],
})
const C = select(...NATIVE_PHASE_JOBS['c-only'])
const RUST = select(...NATIVE_PHASE_JOBS['rust-only'])
const C_AND_RUST = select(...NATIVE_PHASE_JOBS['c-then-rust'])

function impact(path, status) {
  if (status === 'M' && STB_READER.has(path)) return C
  if (/^(?:imgengine|backend)\//.test(path) &&
      /(?:^|[\/_-])(?:security|secure|sandbox|seccomp|auth|secrets?)(?:[\/_.-]|$)/i.test(path)) return null
  if (C_INTERNAL.test(path) || C_TEST.test(path)) return C
  if (C_API.test(path) || ['imgengine/abi/exported_symbols.json', 'imgengine/cmake/libimgengine.map'].includes(path)) return C_AND_RUST
  if (RUST_SOURCE.test(path)) return RUST
  if (/^docs\/NATIVE_FIRST_(ENGINEERING_ROADMAP|PRODUCT_CONTRACTS|FRONTEND_INTEGRATION)\.md$/.test(path)) return POLICY
  if (/^scripts\/(ci-scope(-select|-gate)?|docs-sync-check)\.test\.mjs$/.test(path)) return POLICY
  if (status === 'M') {
    if (/^imgengine\/tests\/regression\/(geometry_regression|output_format_regression|progressive_regression|scalar_equivalence)\.sh$/.test(path) ||
        path === 'imgengine/scripts/run_native_fuzz.sh') return C
    if (path === 'imgengine/scripts/verify_linux.sh' || path === 'imgengine/tests/abi/real_image_verification.sh') return C_AND_RUST
    if (/^infra\/scripts\/(test-run-p8-vps-sim-parser|run-p8-vps-sim)\.ps1$/.test(path)) return P8
    if (path === 'imgengine-saas/scripts/integration_smoke.sh') return SAAS
    if (/^imgengine-saas\/scripts\/(rust_api|frontend_proxy)_smoke\.sh$/.test(path)) return HTTP
    if (path === 'infra/docker-compose.native-c.yml') return C
    if (/^infra\/docker-compose\.native-(rust|integration)\.yml$/.test(path) ||
        ['infra/Dockerfile.native-phases', 'infra/scripts/run-native-phase.sh',
          'infra/scripts/check-native-handoff.sh'].includes(path)) return C_AND_RUST
    if (path === '.github/workflows/native-coverage.yml') return POLICY
  }
  if (NATIVE_DOCS.has(path) || PLANNING_DOCS.has(path)) return POLICY
  if (FREE_ONLY.has(path) || REVIEWED_LOCAL_FRONTEND.has(path)) return FRONTEND
  if (['README.md', 'next.md', 'next-history.md', 'docs/README.md'].includes(path) || /^docs\/notes\/[^/]+\.md$/.test(path)) return new Set()
  if (/^docs\/(FRONTEND_[A-Z0-9_]+|IMGENGINE_FRONTEND_[A-Z0-9_]+)\.md$/.test(path)) return POLICY
  if (path === 'docs/api.md' || /^docs\/P1[23]_[A-Z0-9_]+\.md$/.test(path)) return POLICY
  if (path.startsWith('docs/')) return null
  if (path.startsWith('imgengine/')) return null
  if (path.startsWith('backend/imgengine/')) return null
  if (path.startsWith('backend/')) return null
  if (path.startsWith('imgengine-saas/backend/') || path.startsWith('imgengine-saas/infra/')) return null
  if (path.startsWith('imgengine-saas/frontend/')) {
    const rest = path.slice('imgengine-saas/frontend/'.length)
    if (rest === 'AGENTS.md' || rest.includes('lock') || /(^|\/)(Dockerfile[^/]*|[^/]+\.config\.[cm]?[jt]s|package\.json)$/.test(rest)) return null
    if (/^(pages|components|composables|utils|tests|types|assets|public|server)\//.test(rest)) {
      if (/^server\//.test(rest) || /^(types\/api\.ts|utils\/render-form\.ts|composables\/useImgengineApi\.ts)$/.test(rest)) return HTTP
      return FRONTEND
    }
    return null
  }
  if (path.startsWith('.github/') || path.startsWith('infra/') || path.startsWith('scripts/')) return null
  // No approved isolated browser/Wasm lane exists yet. Any unknown path is full.
  return null
}

export function classifyDiff(raw) {
  if (typeof raw !== 'string' || !raw.endsWith('\0')) return full('invalid-diff')
  const entries = raw.slice(0, -1).split('\0')
  if (entries.length < 2 || entries.length > 20000 || entries.length % 2) return full('empty-large-or-malformed-diff')
  const selected = new Set()
  let hasFree = false
  let onlyFree = true
  let nativePhase = ''
  let otherRuntime = false
  for (let i = 0; i < entries.length; i += 2) {
    const [status, path] = [entries[i], entries[i + 1]]
    // Renames, deletions, submodules and unresolved conflicts all fail closed.
    if (!['A', 'M'].includes(status)) return full('unsupported-git-status')
    if (!path || path.length > 1024 || /[\\\x00-\x1f\x7f]/.test(path) || path.startsWith('/') || path.split('/').some(p => !p || p === '.' || p === '..')) return full('unsafe-git-path')
    const required = impact(path, status)
    if (required === null) return full('shared-policy-unknown-or-high-risk')
    if (required === C_AND_RUST || (required === C && nativePhase === 'rust-only') ||
        (required === RUST && nativePhase === 'c-only')) nativePhase = 'c-then-rust'
    else if (required === C) nativePhase ||= 'c-only'
    else if (required === RUST) nativePhase ||= 'rust-only'
    else if (required.size) otherRuntime = true
    if (nativePhase && otherRuntime) return full('mixed-native-boundaries')
    if (status === 'M' && FREE_ONLY.has(path)) hasFree = true
    else if (required.size !== 0) onlyFree = false
    for (const name of required) selected.add(name)
  }
  if (nativePhase) return result(selected, nativePhase)
  return result(selected, selected.size ? 'impacted-boundaries' : 'docs-only', hasFree && onlyFree)
}

function validateSha(value) {
  if (!SHA.test(value ?? '') || /^0{40}$/.test(value)) throw Error('invalid SHA')
  return value
}

export function selectFromEvent(eventName, event, git) {
  if (eventName === 'merge_group') return full('merge-queue-full')
  if (eventName === 'push') {
    try {
      if (event?.ref !== 'refs/heads/main' || event.created !== false || event.deleted !== false || event.forced !== false) return full('unsupported-main-push')
      const base = validateSha(event.before)
      const head = validateSha(event.after)
      if (base === head || git(['rev-parse', 'HEAD']).trim() !== base) return full('untrusted-push-base')
      if (git(['rev-parse', head + '^{commit}']).trim() !== head) return full('untrusted-push-head')
      git(['merge-base', '--is-ancestor', base, head])
      // The always-on diff guard covers HEAD^..HEAD. Require the same range.
      if (git(['rev-parse', head + '^']).trim() !== base) return full('main-multi-commit-or-unexpected-parent')
      const raw = git(['diff', '--name-status', '-z', '--find-renames', base, head, '--'])
      return classifyDiff(raw)
    } catch { return full('push-git-or-history-failure') }
  }
  if (eventName !== 'pull_request') return full('unsupported-event')
  try {
    const pr = event?.pull_request
    const number = pr?.number
    if (!Number.isSafeInteger(number) || number < 1 || number > 1000000000) return full('invalid-pr-number')
    const base = validateSha(pr.base.sha)
    const head = validateSha(pr.head.sha)
    // Read-only PR ref works with forks. Check the fetched object against the
    // webhook head SHA; never trust user-controlled branch names or shell input.
    git(['fetch', '--no-tags', 'origin', `+refs/pull/${number}/head:refs/remotes/origin/ci-scope-pr-head`])
    const fetched = git(['rev-parse', 'refs/remotes/origin/ci-scope-pr-head']).trim()
    if (fetched !== head) return full('head-changed-during-fetch')
    const mergeBase = validateSha(git(['merge-base', base, head]).trim())
    return classifyDiff(git(['diff', '--name-status', '-z', '--find-renames', mergeBase, head, '--']))
  } catch {
    return full('event-git-or-history-failure')
  }
}

export function encodeOutputs(selection) {
  if (selection.version !== 'ci-scope-02-v1' || !selection.jobs || JOBS.some(id => typeof selection.jobs[id] !== 'boolean')) throw Error('invalid selector result')
  const fields = [`version=${selection.version}`, `mode=${selection.full ? 'full' : 'selective'}`, `reason=${selection.reason}`, `free_only=${selection.freeOnly === true}`]
  for (const job of JOBS) fields.push(`${OUTPUT_KEYS[job]}=${selection.jobs[job]}`)
  return `${fields.join('\n')}\n`
}

if (process.argv[1] && import.meta.url === pathToFileURL(process.argv[1]).href) {
  let selection
  try {
    const event = JSON.parse(readFileSync(process.env.GITHUB_EVENT_PATH, 'utf8'))
    const git = args => execFileSync('git', args, { encoding: 'utf8', timeout: 45000, maxBuffer: 4 * 1024 * 1024, stdio: ['ignore', 'pipe', 'pipe'] })
    selection = selectFromEvent(process.env.GITHUB_EVENT_NAME, event, git)
  } catch { selection = full('unreadable-event') }
  // The caller supplied GITHUB_OUTPUT; do not emit raw paths, tokens or logs.
  if (!process.env.GITHUB_OUTPUT) throw Error('missing GITHUB_OUTPUT')
  appendFileSync(process.env.GITHUB_OUTPUT, encodeOutputs(selection))
  console.log(JSON.stringify({ version: selection.version, full: selection.full, reason: selection.reason, freeOnly: selection.freeOnly, selected: JOBS.filter(id => selection.jobs[id]) }))
}
