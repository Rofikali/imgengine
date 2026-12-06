import assert from 'node:assert/strict'
import test from 'node:test'
import {verifyPreflightRun} from '../src/verify-preflight-run.mjs'

const sourceSha = 'a'.repeat(40)
const run = {id: 1234, path: '.github/workflows/free-v1-release-preflight.yml@refs/heads/main', event: 'workflow_dispatch',
  head_branch: 'main', head_sha: sourceSha, status: 'completed', conclusion: 'success'}

test('candidate workflow must be successful, manually dispatched on main at exact source', () => {
  verifyPreflightRun(run, {runId: '1234', sourceSha})
  for (const changes of [
    {event: 'push'}, {head_branch: 'pull/169/merge'}, {head_sha: 'b'.repeat(40)},
    {status: 'in_progress'}, {conclusion: 'failure'}, {path: '.github/workflows/ci.yml@refs/heads/main'},
  ]) assert.throws(() => verifyPreflightRun({...run, ...changes}, {runId: '1234', sourceSha}))
})
