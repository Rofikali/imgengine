import assert from 'node:assert/strict'
import test from 'node:test'
import {mkdtempSync, mkdirSync, writeFileSync, rmSync} from 'node:fs'
import {tmpdir} from 'node:os'
import {join} from 'node:path'
import {FREE_ROUTES} from '../../../imgengine-saas/frontend/scripts/verify-free-static.mjs'
import {assertResponseHeaders, smokeHost, NEGATIVE_ROUTES} from '../src/smoke-host.mjs'
import {countEntries, verifyDiscoveryCount} from '../src/check-asset-discovery.mjs'

test('shared smoke requires exact approved headers and all routes including about/contact', async () => {
  const expected = new Map([['Referrer-Policy', 'strict-origin-when-cross-origin'], ['Content-Security-Policy', "default-src 'none'"]])
  const seen = []
  const request = async url => {
    seen.push(url.pathname)
    return new Response(null, {status: NEGATIVE_ROUTES.includes(url.pathname) ? 404 : 200, headers: Object.fromEntries(expected)})
  }
  assert.deepEqual(await smokeHost('http://127.0.0.1:1234', expected, request), {routes: FREE_ROUTES.length, negative: NEGATIVE_ROUTES.length})
  assert.deepEqual(seen, [...FREE_ROUTES, ...NEGATIVE_ROUTES])
  assert.ok(seen.includes('/about') && seen.includes('/contact'))
  assert.throws(() => assertResponseHeaders(new Headers({'referrer-policy': 'no-referrer'}), expected, '/'), /Referrer-Policy/)
  await assert.rejects(smokeHost('http://127.0.0.1:1234', expected, async () => new Response(null, {status: 302, headers: {location: 'https://example.invalid/'}})), /redirect destination/)
})

test('discovery counts directories separately and rejects inventory drift', () => {
  const root = mkdtempSync(join(tmpdir(), 'free-discovery-'))
  try {
    mkdirSync(join(root, 'nested'))
    writeFileSync(join(root, 'index.html'), 'home')
    writeFileSync(join(root, 'nested', 'index.html'), 'nested')
    const counts = countEntries(root)
    assert.deepEqual(counts, {files: 2, directories: 1, entries: 3})
    verifyDiscoveryCount('Read 3 files from the assets directory /fixture', counts, 2)
    assert.throws(() => verifyDiscoveryCount('Read 2 files from the assets directory /fixture', counts, 2))
    assert.throws(() => verifyDiscoveryCount('Read 3 files from the assets directory /fixture', counts, 1))
    assert.throws(() => verifyDiscoveryCount('No count', counts, 2))
  } finally { rmSync(root, {recursive: true, force: true}) }
})
