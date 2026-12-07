import test from 'node:test'
import assert from 'node:assert/strict'
import {assertWorkerAbsent} from '../src/check-worker-absent.mjs'

const response = body => ({ok: true, status: 200, json: async () => body})
const base = {accountId: 'a'.repeat(32), token: 'synthetic-token'}

test('requires a valid account and token', async () => {
  await assert.rejects(assertWorkerAbsent({accountId: 'bad', token: 'x'}), /identity/)
})

test('allows a confirmed absent imgengine target', async () => {
  let requested
  await assertWorkerAbsent({...base, fetchImpl: async (url, options) => { requested = [url, options]; return response({success: true, result: [], result_info: {total_pages: 1}}) }})
  assert.match(requested[0], /workers\/scripts\?per_page=100$/)
  assert.equal(requested[1].headers.Authorization, 'Bearer synthetic-token')
})

test('blocks an existing target, unavailable inventory and incomplete pages', async () => {
  await assert.rejects(assertWorkerAbsent({...base, fetchImpl: async () => response({success: true, result: [{id: 'imgengine'}]})}), /already exists/)
  await assert.rejects(assertWorkerAbsent({...base, fetchImpl: async () => ({ok: false, status: 403})}), /HTTP 403/)
  await assert.rejects(assertWorkerAbsent({...base, fetchImpl: async () => response({success: true, result: [], result_info: {total_pages: 2}})}), /incomplete or paginated/)
  await assert.rejects(assertWorkerAbsent({...base, fetchImpl: async () => response({success: true, result: []})}), /incomplete or paginated/)
})
