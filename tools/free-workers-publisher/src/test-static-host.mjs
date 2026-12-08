import {spawn} from 'node:child_process'
import {createServer} from 'node:net'
import {once} from 'node:events'
import {fileURLToPath} from 'node:url'
import {resolve} from 'node:path'
import {smokeHost, STATIC_ROOT} from './smoke-host.mjs'
import {verifyFreeHeaders} from '../../../imgengine-saas/frontend/scripts/free-security-headers.mjs'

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
  const result = await smokeHost(base, verifyFreeHeaders(STATIC_ROOT))
  console.log('PASS: Workers Static Assets local smoke ' + JSON.stringify(result))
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
