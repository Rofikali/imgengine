import assert from 'node:assert/strict'
import test from 'node:test'
import {parseStaticInventory, validateRegularTarFiles, validateTarInventory} from '../src/verify-candidate-artifact.mjs'
import {mkdtempSync, rmSync, symlinkSync, writeFileSync} from 'node:fs'
import {tmpdir} from 'node:os'
import {join} from 'node:path'
import {spawnSync} from 'node:child_process'

test('static archive inventory accepts only unique relative checksum paths', () => {
  const good = 'a'.repeat(64) + '  ./404.html\n' + 'b'.repeat(64) + '  ./index.html\n'
  assert.deepEqual(parseStaticInventory(good).map(item => item.name), ['404.html', 'index.html'])
  for (const bad of [
    'a'.repeat(64) + '  ../secret.txt\n',
    'a'.repeat(64) + '  ./nested/../../secret.txt\n',
    'a'.repeat(64) + '  ./nested\\secret.txt\n',
    'a'.repeat(64) + '  ./same.txt\n' + 'b'.repeat(64) + '  ./same.txt\n',
  ]) assert.throws(() => parseStaticInventory(bad))
})

test('tar entries must exactly equal the approved checksum inventory', () => {
  validateTarInventory('404.html\nindex.html\n', ['404.html', 'index.html'])
  assert.throws(() => validateTarInventory('../secret\n', ['../secret']), /Unsafe/)
  assert.throws(() => validateTarInventory('404.html\n', ['404.html', 'index.html']), /differ/)
  assert.throws(() => validateTarInventory('404.html\n404.html\n', ['404.html']), /Duplicate/)
})

test('candidate archive accepts regular files and rejects symlinks', () => {
  const directory = mkdtempSync(join(tmpdir(), 'imgengine-tar-test-'))
  try {
    writeFileSync(join(directory, 'asset'), 'asset')
    symlinkSync('asset', join(directory, 'link'))
    const fileArchive = join(directory, 'file.tar')
    const linkArchive = join(directory, 'link.tar')
    assert.equal(spawnSync('tar', ['-cf', fileArchive, '-C', directory, 'asset']).status, 0)
    assert.doesNotThrow(() => validateRegularTarFiles(fileArchive))
    assert.equal(spawnSync('tar', ['-cf', linkArchive, '-C', directory, 'link']).status, 0)
    assert.throws(() => validateRegularTarFiles(linkArchive), /regular files only/)
  } finally { rmSync(directory, {recursive: true, force: true}) }
})
