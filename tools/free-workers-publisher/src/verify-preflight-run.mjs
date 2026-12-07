import {resolve} from 'node:path'
import {pathToFileURL} from 'node:url'

export function verifyPreflightRun(run, {runId, sourceSha}) {
  if (!/^\d+$/.test(String(runId)) || !/^[a-f0-9]{40}$/.test(sourceSha || '') ||
      String(run.id) !== String(runId) || run.path?.split('@')[0] !== '.github/workflows/free-v1-release-preflight.yml' ||
      run.event !== 'workflow_dispatch' || run.head_branch !== 'main' || run.head_sha !== sourceSha ||
      run.status !== 'completed' || run.conclusion !== 'success') {
    throw Error('Candidate run must be a successful manual Free release preflight on main at the exact source SHA')
  }
}

if (process.argv[1] && import.meta.url === pathToFileURL(resolve(process.argv[1])).href) {
  const [runId, sourceSha] = process.argv.slice(2)
  const repository = process.env.GITHUB_REPOSITORY
  const token = process.env.GITHUB_TOKEN
  if (!repository || !token) throw Error('Missing read-only GitHub run lookup context')
  const response = await fetch(`https://api.github.com/repos/${repository}/actions/runs/${runId}`, {
    headers: {Accept: 'application/vnd.github+json', Authorization: `Bearer ${token}`, 'X-GitHub-Api-Version': '2022-11-28'},
  })
  if (!response.ok) throw Error('Unable to verify candidate release workflow run metadata')
  verifyPreflightRun(await response.json(), {runId, sourceSha})
  console.log('Verified exact successful manual candidate run on main')
}
