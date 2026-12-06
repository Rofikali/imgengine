import { createHash, createPublicKey, verify } from 'node:crypto'
import { execFileSync } from 'node:child_process'
import { mkdtempSync, readFileSync, rmSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join, resolve } from 'node:path'
import { fileURLToPath, pathToFileURL } from 'node:url'
import { writeFreeArchiveCandidate } from './write-free-static-archive.mjs'

const sha256 = bytes => createHash('sha256').update(bytes).digest('hex')
const reviews = ['provenance', 'sbom', 'licenses', 'legal_privacy', 'security', 'acceptance', 'hosting_billing_rollback']

export function verifyApproval(bytes, signature, publicKey, expected, evidenceDir, now = Date.now()) {
  const key = createPublicKey(publicKey)
  if (key.asymmetricKeyType !== 'ed25519' || !verify(null, bytes, key, signature)) throw Error('Invalid operator signature')
  const approval = JSON.parse(bytes)
  if (approval.action !== 'deploy-imgengine-free-v1.0.0-cloudflare-workers-static-assets' ||
      !/^[0-9a-f]{40}$/.test(expected.source_sha) || !/^[0-9a-f]{32}$/.test(expected.account_id) ||
      expected.worker_name !== 'imgengine' || expected.public_url !== 'https://imgengine.alirofikr.workers.dev' ||
      !/^[a-f0-9]{64}$/.test(expected.wrangler_config_sha256) ||
      !/^[a-f0-9]{64}$/.test(expected.archive_sha256) || !/^[a-f0-9]{64}$/.test(expected.static_tree_sha256)) {
    throw Error('Invalid deployment scope')
  }
  for (const [field, value] of Object.entries(expected)) {
    if (approval[field] !== value) throw Error('Approval mismatch for ' + field)
  }
  const issued = Date.parse(approval.issued_at)
  const expires = Date.parse(approval.expires_at)
  if (!(issued <= now && now < expires)) throw Error('Approval outside validity period')
  for (const name of reviews) {
    const evidence = readFileSync(join(evidenceDir, name))
    if (!evidence.length || approval.evidence_sha256?.[name] !== sha256(evidence)) throw Error('Missing or changed evidence for ' + name)
  }
}

if (process.argv[1] && import.meta.url === pathToFileURL(resolve(process.argv[1])).href) {
  let temp
  try {
    if (process.argv.length !== 7) throw Error('Expected STATIC_ROOT EVIDENCE_DIR SOURCE_SHA ACCOUNT_ID WORKER_NAME')
    const [root, dir, source_sha, account_id, worker_name] = process.argv.slice(2)
    const key = readFileSync('/run/imgengine-release-trust/operator.pem')
    const gitOptions = {encoding: 'utf8', cwd: fileURLToPath(new URL('../', import.meta.url))}
    const head = execFileSync('git', ['rev-parse', 'HEAD'], gitOptions).trim()
    if (source_sha !== head || execFileSync('git', ['status', '--porcelain'], gitOptions).trim()) throw Error('Expected a clean frozen source checkout')
    execFileSync(process.execPath, [fileURLToPath(new URL('./check-free-publication-ready.mjs', import.meta.url)), root], {stdio: 'inherit'})
    temp = mkdtempSync(join(tmpdir(), 'free-release-approval-'))
    const archive = writeFreeArchiveCandidate(root, temp, source_sha)
    if (sha256(readFileSync(join(dir, archive.archive_filename))) !== archive.archive_sha256) throw Error('Archive differs from audited static output')
    verifyApproval(readFileSync(join(dir, 'approval.json')), readFileSync(join(dir, 'approval.sig')), key, {
      account_id, worker_name, public_url: 'https://imgengine.alirofikr.workers.dev', source_sha,
      wrangler_config_sha256: sha256(readFileSync(new URL('../../../wrangler.free-static.json', import.meta.url))),
      archive_sha256: archive.archive_sha256, static_tree_sha256: archive.static_tree_sha256,
    }, dir)
    console.log('Verified signed Workers Static Assets approval for archive ' + archive.archive_sha256)
  } catch (error) {
    console.error('DEPLOYMENT BLOCKED:', error.message)
    process.exitCode = 1
  } finally {
    if (temp) rmSync(temp, {recursive: true, force: true})
  }
}
