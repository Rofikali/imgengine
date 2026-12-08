import assert from 'node:assert/strict'
import {fileURLToPath, pathToFileURL} from 'node:url'
import {resolve} from 'node:path'
import {FREE_ROUTES} from '../../../imgengine-saas/frontend/scripts/verify-free-static.mjs'
import {verifyFreeHeaders} from '../../../imgengine-saas/frontend/scripts/free-security-headers.mjs'

export const NEGATIVE_ROUTES = Object.freeze(['/_headers', '/_worker.js', '/_routes.json', '/__imgengine_missing_release_probe__', '/api/render', '/api/v1/render', '/api/sheet-render'])
export const STATIC_ROOT = fileURLToPath(new URL('../../../imgengine-saas/frontend/.output/public/', import.meta.url))
export const PRODUCTION_URL = 'https://imgengine.alirofikr.workers.dev'

export function assertResponseHeaders(headers, expected, path) {
  for (const [name, value] of expected) {
    assert.equal(headers.get(name), value, path + ': unexpected ' + name)
  }
}

async function sameOriginFetch(base, path, request) {
  let url = new URL(path, base)
  for (let hop = 0; hop <= 4; hop++) {
    const response = await request(url, {redirect: 'manual', signal: AbortSignal.timeout(15000)})
    if (![301, 302, 303, 307, 308].includes(response.status)) return response
    const location = response.headers.get('location')
    await response.body?.cancel()
    if (!location) throw Error(path + ': redirect without location')
    url = new URL(location, url)
    if (url.origin !== base.origin || url.username || url.password) throw Error(path + ': unexpected redirect destination')
  }
  throw Error(path + ': too many redirects')
}

export async function smokeHost(origin, expected, request = fetch) {
  const base = new URL(origin)
  for (const path of FREE_ROUTES) {
    const response = await sameOriginFetch(base, path, request)
    try {
      assert.equal(response.status, 200, path + ': expected 200')
      assertResponseHeaders(response.headers, expected, path)
    } finally { await response.body?.cancel() }
  }
  for (const path of NEGATIVE_ROUTES) {
    const response = await sameOriginFetch(base, path, request)
    try { assert.equal(response.status, 404, path + ': expected real 404') }
    finally { await response.body?.cancel() }
  }
  return {routes: FREE_ROUTES.length, negative: NEGATIVE_ROUTES.length}
}

if (process.argv[1] && import.meta.url === pathToFileURL(resolve(process.argv[1])).href) {
  if (process.argv[2] !== '--production' || process.argv.length !== 3) throw Error('Use --production only after authorized deployment')
  const result = await smokeHost(PRODUCTION_URL, verifyFreeHeaders(STATIC_ROOT))
  console.log('PASS: production Workers Static Assets smoke ' + JSON.stringify(result))
}
