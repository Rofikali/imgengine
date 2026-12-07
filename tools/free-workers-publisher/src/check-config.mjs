import assert from 'node:assert/strict'
import {readFileSync} from 'node:fs'
import {fileURLToPath} from 'node:url'

const file = fileURLToPath(new URL('../../../wrangler.free-static.json', import.meta.url))
const config = JSON.parse(readFileSync(file, 'utf8'))
assert.equal(config.name, 'imgengine')
assert.equal(config.compatibility_date, '2026-12-06')
assert.equal(config.workers_dev, true)
assert.equal(config.preview_urls, false)
assert.equal(config.main, undefined, 'assets-only release cannot contain executable Worker code')
assert.equal(config.route, undefined)
assert.equal(config.routes, undefined)
assert.equal(config.assets?.directory, 'imgengine-saas/frontend/.output/public')
assert.equal(config.assets?.binding, undefined, 'no Worker script means no assets binding')
assert.equal(config.assets?.run_worker_first, false)
assert.equal(config.assets?.not_found_handling, '404-page')
assert.equal(config.assets?.html_handling, 'auto-trailing-slash')
for (const forbidden of [
  'vars', 'secrets', 'kv_namespaces', 'r2_buckets', 'd1_databases', 'durable_objects',
  'queues', 'services', 'analytics_engine_datasets', 'logfwdr', 'tail_consumers',
  'triggers', 'containers', 'build', 'env', 'dev', 'observability', 'assets_dir',
]) assert.equal(config[forbidden], undefined, `disallowed Wrangler config key: ${forbidden}`)
for (const forbidden of ['binding', 'run_worker_first']) {
  assert.equal(config.assets[forbidden], forbidden === 'run_worker_first' ? false : undefined)
}
console.log('PASS: imgengine is static assets only, Free route on workers.dev, previews off, no script or bindings')
