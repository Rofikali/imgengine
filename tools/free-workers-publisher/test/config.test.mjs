import {spawnSync} from 'node:child_process'
import {fileURLToPath} from 'node:url'
import test from 'node:test'
import assert from 'node:assert/strict'

test('checked-in Wrangler config fails closed for an assets-only Free Worker', () => {
  const script = fileURLToPath(new URL('../src/check-config.mjs', import.meta.url))
  const result = spawnSync(process.execPath, [script], {encoding: 'utf8'})
  assert.equal(result.status, 0, result.stderr || result.stdout)
  assert.match(result.stdout, /static assets only/)
})
