import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'
import {readdirSync, readFileSync} from 'node:fs'
import {spawnSync} from 'node:child_process'
import {join, resolve} from 'node:path'
import {pathToFileURL} from 'node:url'

const sha256 = bytes => createHash('sha256').update(bytes).digest('hex')
const SHA = /^[a-f0-9]{40}$/
const SHA256 = /^[a-f0-9]{64}$/
const expectedFiles = [
  'browser-sbom.json', 'candidate-archive.json', 'candidate-manifest.json',
  'candidate-static.tar', 'static-files.sha256', 'wrangler-config.sha256', 'wrangler.free-static.json',
]

export function parseStaticInventory(text) {
  const items = text.trimEnd().split('\n').map(line => {
    const match = /^([a-f0-9]{64})  (\.\/.+)$/.exec(line)
    if (!match) throw Error('Invalid static-file checksum line')
    const name = match[2].slice(2)
    if (name.includes('\\') || name.split('/').some(part => !part || part === '.' || part === '..')) throw Error('Unsafe asset path')
    return {sha256: match[1], name}
  })
  if (new Set(items.map(item => item.name)).size !== items.length) throw Error('Duplicate static asset path')
  return items
}

export function validateTarInventory(output, expectedNames) {
  const names = output.trimEnd().split('\n')
  if (names.some(name => !name || name.startsWith('/') || name.includes('\\') || name.split('/').some(part => part === '..'))) {
    throw Error('Unsafe tar entry path')
  }
  if (new Set(names).size !== names.length) throw Error('Duplicate tar entry path')
  if (JSON.stringify([...names].sort()) !== JSON.stringify([...expectedNames].sort())) throw Error('Tar entries differ from static checksum inventory')
}

export function verifyCandidateArtifact(directory, {sourceSha, archiveSha256, staticTreeSha256}) {
  if (!SHA.test(sourceSha || '') || !SHA256.test(archiveSha256 || '') || !SHA256.test(staticTreeSha256 || '')) throw Error('Invalid deployment artifact identity')
  const root = resolve(directory)
  const archive = JSON.parse(readFileSync(join(root, 'candidate-archive.json'), 'utf8'))
  const source = JSON.parse(readFileSync(join(root, 'candidate-manifest.json'), 'utf8'))
  const config = readFileSync(join(root, 'wrangler.free-static.json'))
  const configDigestLine = readFileSync(join(root, 'wrangler-config.sha256'), 'utf8').trim()
  const configDigestMatch = /^([a-f0-9]{64})  wrangler\.free-static\.json$/.exec(configDigestLine)
  if (!configDigestMatch) throw Error('Invalid Wrangler config checksum record')
  const configDigest = configDigestMatch[1]
  const bytes = readFileSync(join(root, 'candidate-static.tar'))
  if (archive.kind !== 'imgengine-free-static-archive-candidate' || archive.status !== 'CANDIDATE_NOT_APPROVED' ||
      archive.source_sha !== sourceSha || archive.archive_sha256 !== archiveSha256 || archive.static_tree_sha256 !== staticTreeSha256 ||
      source.kind !== 'imgengine-free-static-candidate-evidence' || source.source_sha !== sourceSha ||
      source.static_tree_sha256 !== staticTreeSha256 || source.status !== 'CANDIDATE_NOT_APPROVED' ||
      sha256(bytes) !== archiveSha256 || sha256(config) !== configDigest) throw Error('Candidate artifact metadata, bytes or Wrangler config do not match inputs')
  return {archive, inventory: parseStaticInventory(readFileSync(join(root, 'static-files.sha256'), 'utf8')), configDigest}
}

export function checkArtifactFiles(directory) {
  const entries = readdirSync(directory, {withFileTypes: true})
  if (entries.some(entry => !entry.isFile())) throw Error('Candidate artifact must contain only flat files')
  const names = entries.map(entry => entry.name).sort()
  if (JSON.stringify(names) !== JSON.stringify([...expectedFiles].sort())) throw Error('Candidate artifact contains missing or unexpected files')
  return names
}

export function listTarFiles(path) {
  const listed = spawnSync('tar', ['-tf', path], {encoding: 'utf8', maxBuffer: 1024 * 1024})
  if (listed.error || listed.status !== 0) throw Error('Cannot inspect candidate tar archive')
  return listed.stdout
}

export function validateRegularTarFiles(path) {
  const listed = spawnSync('tar', ['-tvf', path], {encoding: 'utf8', maxBuffer: 1024 * 1024})
  if (listed.error || listed.status !== 0) throw Error('Cannot inspect candidate tar entry types')
  const lines = listed.stdout.trimEnd().split('\n')
  if (!lines.length || lines.some(line => !line.startsWith('-'))) throw Error('Candidate tar may contain regular files only')
}

if (process.argv[1] && import.meta.url === pathToFileURL(resolve(process.argv[1])).href) {
  try {
    const [directory, sourceSha, archiveSha256, staticTreeSha256] = process.argv.slice(2)
    checkArtifactFiles(directory)
    const result = verifyCandidateArtifact(directory, {sourceSha, archiveSha256, staticTreeSha256})
    const archivePath = join(resolve(directory), 'candidate-static.tar')
    validateRegularTarFiles(archivePath)
    validateTarInventory(listTarFiles(archivePath), result.inventory.map(item => item.name))
    console.log('Verified candidate archive, source, static inventory and Wrangler config: ' + result.archive.archive_sha256)
  } catch (error) {
    console.error('CANDIDATE ARTIFACT BLOCKED:', error.message)
    process.exitCode = 1
  }
}
