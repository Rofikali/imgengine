import { existsSync, readFileSync, rmSync, writeFileSync } from 'node:fs'
import { buildFreeHeaders, parseFreeHeaders, stripFreeSpeculativePrefetch, assertNoFreeSpeculativePrefetch } from './free-security-headers.mjs'
import { fileURLToPath } from 'node:url'
import { createRequire } from 'node:module'
import { dirname, join } from 'node:path'

const folder = fileURLToPath(new URL('../.output/public/', import.meta.url))
if (!existsSync(folder)) throw Error('Nuxt did not generate .output/public')
const spaFallback = fileURLToPath(new URL('../.output/public/200.html', import.meta.url))
// Nuxt can emit this fallback. Cloudflare must return a genuine 404 for
// missing /api URLs, not silently serve the Vue router with HTTP 200.
if (existsSync(spaFallback)) {
  rmSync(spaFallback)
  console.log('Removed generated SPA 200.html fallback')
}
if (!existsSync(fileURLToPath(new URL('../.output/public/404.html', import.meta.url)))) {
  throw Error('Free static build requires an explicit 404.html')
}

const licenseFile = new URL('../.output/public/_nuxt/third-party-licenses.txt', import.meta.url)
if (!/^## .+/m.test(readFileSync(licenseFile, 'utf8'))) throw Error('Free bundle license report is empty')

// Worker bundles may not be covered by the main Vite license report.
const pdfLicenses = new Map([
  ['pdf-lib',['1.17.1','MIT','LICENSE.md']],
  ['@pdf-lib/standard-fonts',['1.0.0','MIT','LICENSE.md']],
  ['@pdf-lib/upng',['1.0.1','MIT','LICENSE']],
  ['pako',['1.0.11','(MIT AND Zlib)','LICENSE']],
  ['tslib',['1.14.1','0BSD','LICENSE.txt']],
])
const inspected = new Set()
const notices = []
function inspectPdfLicense(name, req) {
  let file
  try { file = req.resolve(name + '/package.json') }
  catch {
    let dir = dirname(req.resolve(name))
    for (;;) {
      const candidate = join(dir,'package.json')
      if (existsSync(candidate) && JSON.parse(readFileSync(candidate,'utf8')).name === name) { file = candidate; break }
      const parent = dirname(dir)
      if (parent === dir) throw Error('PDF package manifest missing: '+name)
      dir = parent
    }
  }
  if (inspected.has(file)) return
  const pkg = JSON.parse(readFileSync(file,'utf8'))
  const expected = pdfLicenses.get(name)
  if (!expected || pkg.version !== expected[0] || pkg.license !== expected[1]) throw Error('PDF dependency/license inventory changed: '+name)
  inspected.add(file)
  const text = readFileSync(join(dirname(file),expected[2]),'utf8')
  if (!text.trim()) throw Error('Empty PDF license: '+name)
  notices.push('## PDF worker dependency: '+name+'@'+pkg.version+' ('+pkg.license+')\n'+text)
  for (const extra of ['NOTICE','NOTICE.txt','CopyrightNotice.txt']) {
    const path = join(dirname(file),extra)
    if (existsSync(path)) notices.push(readFileSync(path,'utf8'))
  }
  for (const dep of Object.keys(pkg.dependencies??{})) inspectPdfLicense(dep,createRequire(file))
}
inspectPdfLicense('pdf-lib',createRequire(import.meta.url))
if (inspected.size !== pdfLicenses.size) throw Error('Incomplete PDF worker license inventory')
writeFileSync(licenseFile,readFileSync(licenseFile,'utf8')+'\n\n'+notices.join('\n\n')+'\n')
const strippedPrefetch = stripFreeSpeculativePrefetch(folder)
assertNoFreeSpeculativePrefetch(folder)
console.log('Removed ' + strippedPrefetch + ' Nuxt speculative prefetch hints from Free HTML')
const headers = buildFreeHeaders(folder)
parseFreeHeaders(headers)
writeFileSync(fileURLToPath(new URL('../.output/public/_headers', import.meta.url)), headers, { mode: 0o644 })
console.log('Free static security headers generated from compiled HTML')
