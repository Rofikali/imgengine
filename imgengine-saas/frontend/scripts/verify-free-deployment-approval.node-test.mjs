import assert from 'node:assert/strict'
import { createHash, generateKeyPairSync, sign } from 'node:crypto'
import { mkdtempSync, rmSync, writeFileSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join } from 'node:path'
import test from 'node:test'
import { verifyApproval } from './verify-free-deployment-approval.mjs'

test('deployment requires the trusted signature, exact destination, candidate and evidence within validity', t => {
  const directory = mkdtempSync(join(tmpdir(), 'approval-test-'))
  t.after(() => rmSync(directory, {recursive: true, force: true}))
  const {privateKey, publicKey} = generateKeyPairSync('ed25519')
  const pem = publicKey.export({type: 'spki', format: 'pem'})
  const expected = {source_sha: 'a'.repeat(40), archive_sha256: 'b'.repeat(64), static_tree_sha256: 'c'.repeat(64), account_id: 'd'.repeat(32), project: 'test-pages'}
  const evidence_sha256 = {}
  for (const kind of ['provenance', 'sbom', 'licenses', 'legal_privacy', 'security', 'acceptance', 'hosting_billing_rollback']) {
    writeFileSync(join(directory, kind), kind)
    evidence_sha256[kind] = createHash('sha256').update(kind).digest('hex')
  }
  const now = Date.UTC(2026, 11, 4)
  const bytes = Buffer.from(JSON.stringify({...expected, action: 'deploy-imgengine-free-v1.0.0-cloudflare-pages-direct-upload', evidence_sha256,
    issued_at: new Date(now).toISOString(), expires_at: new Date(now + 60000).toISOString()}))
  const signature = sign(null, bytes, privateKey)
  const check = (overrides = {}, at = now, sig = signature) => verifyApproval(bytes, sig, pem, {...expected, ...overrides}, directory, at)
  check()
  assert.throws(() => check({}, now, Buffer.alloc(64)), /signature/)
  assert.throws(() => check({}, now + 60000), /validity/)
  assert.throws(() => check({}, now - 1), /validity/)
  for (const [field, other] of Object.entries({project:'wrong-site', account_id:'e'.repeat(32), source_sha:'f'.repeat(40), archive_sha256:'1'.repeat(64), static_tree_sha256:'2'.repeat(64)})) {
    assert.throws(() => check({[field]: other}), /mismatch/)
  }
  writeFileSync(join(directory, 'security'), 'changed')
  assert.throws(() => check(), /changed evidence/)
})
