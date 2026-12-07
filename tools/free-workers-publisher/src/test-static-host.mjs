import {spawn} from 'node:child_process'
import {createServer} from 'node:net'
import {once} from 'node:events'
import {fileURLToPath} from 'node:url'
import {resolve} from 'node:path'

const cwd = fileURLToPath(new URL('../../..', import.meta.url))
const wrangler = resolve(cwd, 'tools/free-workers-publisher/node_modules/.bin/wrangler')
const config = resolve(cwd, 'wrangler.free-static.json')
const {port} = await new Promise((done, fail) => {
  const server = createServer()
  server.once('error', fail)
  server.listen(0, '127.0.0.1', () => {
    const address = server.address()
    server.close(error => error ? fail(error) : done(address))
  })
})
const child = spawn(wrangler, ['dev', '--local', '--ip', '127.0.0.1', '--port', String(port), '--local-protocol', 'http', '--config', config], {
  cwd, env: {...process.env, CLOUDFLARE_API_TOKEN: '', CLOUDFLARE_ACCOUNT_ID: ''}, stdio: ['ignore', 'pipe', 'pipe'],
})
let logs = ''
for (const stream of [child.stdout, child.stderr]) stream.setEncoding('utf8').on('data', chunk => { logs = (logs + chunk).slice(-12000) })
const base = `http://127.0.0.1:${port}`
const routes = ['/', '/resize-image', '/crop-image', '/compress-image', '/rotate-image', '/convert-image', '/photo-sheet', '/signature-maker', '/application-photo', '/image-to-pdf', '/privacy', '/terms', '/support']
try {
  let ready = false
  for (let i = 0; i < 80 && !ready; i++) {
    if (child.exitCode !== null) throw Error('Wrangler local static server exited early')
    try {
      const response = await fetch(base + '/')
      ready = response.status === 200
    } catch {}
    if (!ready) await new Promise(resolve => setTimeout(resolve, 250))
  }
  if (!ready) throw Error('Wrangler local static server did not become ready')
  for (const path of routes) {
    const response = await fetch(base + path)
    if (response.status !== 200) throw Error(`${path}: expected 200, received ${response.status}`)
    for (const [name, expected] of [['content-security-policy', "default-src 'none'"], ['x-content-type-options', 'nosniff'], ['x-frame-options', 'DENY'], ['referrer-policy', 'strict-origin-when-cross-origin']]) {
      const actual = response.headers.get(name)
      if (!actual?.includes(expected)) throw Error(`${path}: ${name} expected ${JSON.stringify(expected)}, received ${JSON.stringify(actual)}`)
    }
  }
  for (const path of ['/_headers', '/_worker.js', '/_routes.json', '/__imgengine_missing_release_probe__', '/api/render', '/api/v1/render', '/api/sheet-render']) {
    const response = await fetch(base + path)
    if (response.status !== 404) throw Error(`${path}: expected real 404, received ${response.status}`)
  }
  console.log(`PASS: Workers Static Assets local smoke (${routes.length} routes, 7 negative paths, headers and 404 handling)`)
} catch (error) {
  const detail = String(error?.message ?? error).replaceAll('%', '%25').replaceAll('\r', '%0D').replaceAll('\n', '%0A').replaceAll(':', '%3A').replaceAll(',', '%2C')
  console.error(`::error title=Workers Static Assets local smoke failed::${detail}`)
  console.error('Workers Static Assets local smoke failed:', error.message)
  if (logs) console.error(logs)
  process.exitCode = 1
} finally {
  child.kill('SIGTERM')
  await Promise.race([once(child, 'exit'), new Promise(resolve => setTimeout(resolve, 5000))])
  if (child.exitCode === null) child.kill('SIGKILL')
}
