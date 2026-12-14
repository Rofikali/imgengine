import { test } from 'node:test'
import assert from 'node:assert/strict'
import { createHash } from 'node:crypto'
import { restoreSdk } from './ci-native-sdk.mjs'

const tree = 'a'.repeat(64), source = 'b'.repeat(40)
const repo = 'owner/project', repository = { full_name: repo }
const hash = bytes => createHash('sha256').update(bytes).digest('hex')
const zip = Buffer.from('verified ZIP'), tar = Buffer.from('SDK')
const artifact = { name: 'native-sdk-v1-' + tree, id: 7, expired: false, size_in_bytes: zip.length,
  workflow_run: { id: 10 }, digest: 'sha256:' + hash(zip) }
const run = { id: 10, repository, head_repository: repository, path: '.github/workflows/ci.yml',
  event: 'push', head_branch: 'main', status: 'completed', conclusion: 'success', head_sha: source }
const input = { artifacts: [artifact], tree, repo, ancestors: new Set([source]),
  getRun: () => run, getTree: () => tree, download: () => zip, unpack: () => tar }

test('main SDK survives unrelated commits and ignores an expired artifact', () => {
  assert.deepEqual(restoreSdk({ ...input, artifacts: [{ ...artifact, expired: true }, artifact] }),
    { tar, source, hash: hash(tar), run: 10 })
})
for (const [key, value] of Object.entries({ event: 'pull_request', status: 'in_progress', conclusion: 'failure',
  head_branch: 'feature', head_sha: tree, path: 'other.yml', id: 11, repository: {}, head_repository: {} })) {
  test('reject producer with mismatched ' + key, () => {
    assert.throws(() => restoreSdk({ ...input, getRun: () => ({ ...run, [key]: value }) }), /No verified/)
  })
}
test('missing, incompatible, expired and malformed SDKs cannot reach extraction', () => {
  for (const change of [{ artifacts: [] }, { getTree: () => source }, { download: () => Buffer.alloc(zip.length) },
    ...[{ expired: true }, { name: 'other' }, { digest: '' }, { size_in_bytes: 0 }]
      .map(fields => ({ artifacts: [{ ...artifact, ...fields }] }))]) {
    assert.throws(() => restoreSdk({ ...input, ...change, unpack: () => assert.fail() }), /No verified|digest mismatch/)
  }
})
