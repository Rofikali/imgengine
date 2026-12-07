import { execFileSync } from 'node:child_process'
import { createHash } from 'node:crypto'
import { readFileSync } from 'node:fs'
import { join, resolve } from 'node:path'
import { fileURLToPath } from 'node:url'
import { auditFreeStatic } from './verify-free-static.mjs'

const frontend = fileURLToPath(new URL('../', import.meta.url))
const output = resolve(process.argv[2] || join(frontend, '.output/public'))
const placeholders = /pre-launch draft|launch (pending|blocker):|not yet approved:|pending actual publication|proposed text only|\bTODO\b/i

try {
  const plan = JSON.parse(readFileSync(new URL('../../../docs/releases/free/v1.0.0/release-manifest.json', import.meta.url)))
  if (plan.product !== 'imgengine-free' || plan.version !== '1.0.0' || plan.publicly_released !== false ||
      plan.state !== 'READY_FOR_RELEASE_REVIEW' || plan.distribution.hosting_target !== 'cloudflare-workers-static-assets' ||
      plan.distribution.upload_method !== 'pinned-wrangler-assets-only' ||
      plan.distribution.type !== 'verified-static-assets-only' ||
      plan.distribution.nuxt_server_runtime_allowed !== false || plan.distribution.cloudflare_pages_functions_allowed !== false ||
      plan.distribution.cloudflare_worker_script_allowed !== false || plan.distribution.worker_bindings_allowed !== false ||
      plan.distribution.worker_previews_allowed !== false || plan.distribution.workers_paid_allowed !== false ||
      plan.distribution.server_image_upload_allowed !== false || plan.distribution.automatic_git_deployment_allowed !== false ||
      plan.production.worker_name !== 'imgengine' ||
      plan.production.target_url !== 'https://imgengine.alirofikr.workers.dev' ||
      plan.production.public_url !== null || plan.production.deployment_id !== null) throw Error('Unexpected Free release plan')
  const audit = auditFreeStatic(output)
  const informationRoutes = new Set(['/', '/about', '/contact', '/privacy', '/terms', '/support'])
  const toolRoutes = audit.routes.filter(route => !informationRoutes.has(route)).sort()
  const imageTools = new Set(['resize', 'crop', 'compress', 'rotate', 'convert'])
  const plannedRoutes = plan.capabilities.map(tool => '/' + tool + (imageTools.has(tool) ? '-image' : '')).sort()
  if (JSON.stringify(plannedRoutes) !== JSON.stringify(toolRoutes)) throw Error('Release capabilities differ from verified tool routes')
  for (const name of ['pages/privacy', 'pages/terms', 'pages/support', 'site/FreeNoticeContact']) {
    if (placeholders.test(readFileSync(join(frontend, 'free-static', name + '.vue'), 'utf8'))) throw Error('Placeholder in ' + name)
  }
  const report = readFileSync(join(output, '_nuxt/third-party-licenses.txt'))
  const fontTerms = readFileSync(join(output, '_nuxt/Adobe-Core14-MustRead.html.txt'))
  if (createHash('sha256').update(fontTerms).digest('hex') !== 'b226bfc00e1b8b8a80c7b3cfbbc322d13b4b0401f94cdeafdd93b2210ad802eb') throw Error('Changed Adobe font metrics distribution terms')
  // Exact report reconciled against production inventory in read-only probe
  // 47024032183 (16 unchanged base packages and five PDF worker packages).
  // This is technical inventory verification, not legal release authorization.
  if (createHash('sha256').update(report).digest('hex') !== 'c8ed09f2ed03d217b74e657a72b8867de6f7fa400bbc3674f6e3f25622db6c26') throw Error('Reconcile bundled licenses and font data notices with the production inventory')
  const reportText = report.toString()
  const appendix = reportText.indexOf('\nFont metrics and upstream attribution\n')
  if (appendix < 0 || createHash('sha256').update(reportText.slice(0, appendix)).digest('hex') !== '559e2a268b3bf0cac9b49678d7e63608731e70cc1f80d8041e19ff5ca837a629') throw Error('Previously reviewed PDF worker license report changed')
  const split = reportText.indexOf('\n\n## PDF worker dependency: ')
  if (split < 0 || createHash('sha256').update(reportText.slice(0, split)).digest('hex') !== 'e3c00e1a449a0af05aa57b90189b39857e8f0b1e0d54357262ee17c07dc0c25e') throw Error('Previously reviewed base license report changed')
  const inventory = new Set()
  function collect(dependencies = {}) {
    for (const [name, dependency] of Object.entries(dependencies)) {
      inventory.add(name + '@' + dependency.version)
      collect(dependency.dependencies)
    }
  }
  const projects = JSON.parse(execFileSync('pnpm', ['list', '--prod', '--depth', 'Infinity', '--json'],
    { cwd: frontend, encoding: 'utf8', maxBuffer: 64 * 1024 * 1024 }))
  for (const project of projects) collect(project.dependencies)
  for (const [, name, version] of report.toString().matchAll(/^## (.+) - ([^ ]+) \(MIT\)$/gm)) {
    if (!inventory.has(name + '@' + version)) throw Error('Bundled license absent from production inventory: ' + name)
  }
  const expectedPdf = new Map([
    ['pdf-lib@1.17.1', 'MIT'],
    ['@pdf-lib/standard-fonts@1.0.0', 'MIT'],
    ['pako@1.0.11', '(MIT AND Zlib)'],
    ['@pdf-lib/upng@1.0.1', 'MIT'],
    ['tslib@1.14.1', '0BSD'],
  ])
  const seenPdf = new Set()
  for (const [, name, version, license] of reportText.matchAll(/^## PDF worker dependency: (.+)@([^ ]+) \((.+)\)$/gm)) {
    const key = name + '@' + version
    if (seenPdf.has(key) || expectedPdf.get(key) !== license || !inventory.has(key)) throw Error('Unreconciled PDF worker license: ' + key)
    seenPdf.add(key)
  }
  if (seenPdf.size !== expectedPdf.size) throw Error('Incomplete PDF worker license reconciliation')
  for (const route of ['privacy', 'terms', 'support']) {
    const page = readFileSync(join(output, route, 'index.html'), 'utf8')
    if (placeholders.test(page) || !page.includes('mailto:alirofikr@gmail.com')) throw Error('Invalid compiled notice: ' + route)
    if (route === 'privacy' && (!page.includes('Cloudflare Workers Static Assets delivers the static site.') ||
        page.includes('Cloudflare Pages'))) throw Error('Privacy notice host disclosure does not match the Workers Static Assets release target')
    if (route === 'terms' && !page.includes('href="/_nuxt/third-party-licenses.txt"')) throw Error('Missing Terms license link')
    if (route === 'terms' && !page.includes('href="/_nuxt/Adobe-Core14-MustRead.html.txt"')) throw Error('Missing Terms font data link')
  }
  console.log('Verified Free static candidate', audit.staticTreeSha256)
} catch (error) {
  console.error('PUBLICATION BLOCKED:', error.message)
  process.exitCode = 1
}
