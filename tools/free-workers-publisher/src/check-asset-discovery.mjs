import assert from 'node:assert/strict'
import {readdirSync} from 'node:fs'
import {spawnSync} from 'node:child_process'
import {fileURLToPath, pathToFileURL} from 'node:url'
import {resolve} from 'node:path'
import {auditFreeStatic} from '../../../imgengine-saas/frontend/scripts/verify-free-static.mjs'
import {STATIC_ROOT} from './smoke-host.mjs'

// Pinned Wrangler 4.171.0 buildAssetManifest logs recursive readdir entries
// before filtering directories and control files. Never call this count uploads.
export function countEntries(root) {
  const entries = readdirSync(root, {recursive: true, withFileTypes: true})
  let files = 0, directories = 0
  for (const entry of entries) {
    if (entry.isFile()) files++
    else if (entry.isDirectory()) directories++
    else throw Error('Unexpected filesystem entry in static output')
  }
  return {files, directories, entries: entries.length}
}

export function verifyDiscoveryCount(output, counts, auditedFiles) {
  const matches = [...output.matchAll(/Read (\d+) files from the assets directory/g)]
  assert.equal(matches.length, 1, 'Expected exactly one Wrangler discovery count')
  assert.equal(counts.files, auditedFiles, 'Regular file count differs from audited inventory')
  assert.equal(Number(matches[0][1]), counts.entries, 'Wrangler discovery count differs from recursive filesystem entry count')
  assert.equal(counts.entries, counts.files + counts.directories)
}

if (process.argv[1] && import.meta.url === pathToFileURL(resolve(process.argv[1])).href) {
  const cwd = fileURLToPath(new URL('../../..', import.meta.url))
  const before = auditFreeStatic(STATIC_ROOT)
  const counts = countEntries(STATIC_ROOT)
  const result = spawnSync(resolve(cwd, 'tools/free-workers-publisher/node_modules/.bin/wrangler'),
    ['deploy', '--dry-run', '--config', resolve(cwd, 'wrangler.free-static.json')],
    {cwd, encoding: 'utf8', timeout: 120000, maxBuffer: 4 * 1024 * 1024,
      env: {...process.env, CLOUDFLARE_API_TOKEN: '', WRANGLER_SEND_METRICS: 'false', NO_COLOR: '1'}})
  const output = (result.stdout ?? '') + '\n' + (result.stderr ?? '')
  console.log(output)
  if (result.error || result.status !== 0) throw Error('Wrangler dry-run failed')
  verifyDiscoveryCount(output, counts, before.fileCount)
  assert.deepEqual(auditFreeStatic(STATIC_ROOT), before, 'Static tree changed during dry-run')
  console.log('PASS: Wrangler discovery reconciled; audited regular files, directories, recursive entries: ' + JSON.stringify(counts))
}
