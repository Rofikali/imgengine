import { execFileSync } from 'node:child_process'
import { createHash } from 'node:crypto'
import { appendFileSync, writeFileSync } from 'node:fs'
import { join } from 'node:path'
import { pathToFileURL } from 'node:url'

const sha256 = bytes => createHash('sha256').update(bytes).digest('hex')
const sha = /^[0-9a-f]{40}$/
const digest = /^sha256:[0-9a-f]{64}$/
const limit = 16 * 1024 * 1024
const command = (bin, args) => execFileSync(bin, args, { timeout: 60000, maxBuffer: limit })
const git = (...args) => command('git', args).toString().trim()

// Include modes, names and blob IDs for every C input except the three
// non-executable records that may accompany a Rust-only change.
function getTree(ref) {
  const rows = command('git', ['ls-tree', '-r', '-z', ref, '--', 'imgengine']).toString('latin1').split('\0')
  return sha256(rows.filter(row => !/\timgengine\/(AGENTS|README|tests\/fixtures\/README)\.md$/.test(row)).join('\0'))
}

// Trust GitHub's digest for the immutable ZIP, never a checksum supplied by a PR.
// Only the SDK tarball is forwarded to the isolated, non-root consumer.
export function restoreSdk({ artifacts, tree, ancestors, repo, getRun, getTree, download, unpack }) {
  if (!/^[a-f0-9]{64}$/.test(tree)) throw Error('invalid C tree')
  for (const artifact of artifacts) {
    if (artifact.name !== 'native-sdk-v1-' + tree || artifact.expired !== false ||
        !Number.isSafeInteger(artifact.id) || !Number.isSafeInteger(artifact.workflow_run?.id) ||
        !digest.test(artifact.digest) || !(artifact.size_in_bytes > 0 && artifact.size_in_bytes <= limit)) continue
    const run = getRun(artifact.workflow_run.id)
    if (run.id !== artifact.workflow_run.id || run.repository?.full_name !== repo ||
        run.head_repository?.full_name !== repo || run.path !== '.github/workflows/ci.yml' ||
        run.event !== 'push' || run.head_branch !== 'main' || run.status !== 'completed' ||
        run.conclusion !== 'success' || !sha.test(run.head_sha) || !ancestors.has(run.head_sha) ||
        getTree(run.head_sha) !== tree) continue
    const zip = download(artifact.id)
    if (zip.length !== artifact.size_in_bytes || 'sha256:' + sha256(zip) !== artifact.digest)
      throw Error('GitHub artifact digest mismatch')
    const tar = unpack(zip)
    if (!tar.length || tar.length > limit) throw Error('invalid SDK size')
    return { tar, hash: sha256(tar), source: run.head_sha, run: run.id }
  }
  throw Error('No verified main SDK for this C tree. Re-run the matching protected main C producer.')
}

if (process.argv[1] && import.meta.url === pathToFileURL(process.argv[1]).href) {
  if (process.argv[2] === '--key') {
    console.log(getTree('HEAD'))
    process.exit(0)
  }
  const { GITHUB_REPOSITORY: repo, SDK_BASE: base, RUNNER_TEMP: temp, GITHUB_OUTPUT: output } = process.env
  if (!sha.test(base)) throw Error('missing trusted base')
  const tree = getTree('HEAD')
  if (tree !== getTree(base)) throw Error('C inputs differ from the trusted base')
  const api = route => command('gh', ['api', 'repos/' + repo + '/actions/' + route])
  const json = route => JSON.parse(api(route))
  const sdk = restoreSdk({
    tree, repo, getTree,
    ancestors: new Set(git('rev-list', '--first-parent', base).split('\n')),
    artifacts: json('artifacts?per_page=100&name=native-sdk-v1-' + tree).artifacts,
    getRun: id => json('runs/' + id),
    download: id => api('artifacts/' + id + '/zip'),
    unpack(zip) {
      const file = join(temp, 'sdk.zip')
      writeFileSync(file, zip, { flag: 'wx' })
      return command('unzip', ['-p', file, 'native-sdk.tar.gz'])
    },
  })
  writeFileSync(join(temp, 'native-sdk.tar.gz'), sdk.tar, { flag: 'wx' })
  appendFileSync(output, `source=${sdk.source}\nhash=${sdk.hash}\n`)
  console.log(`Verified SDK from main run ${sdk.run}, source ${sdk.source}, C tree ${tree}, SHA-256 ${sdk.hash}`)
}
