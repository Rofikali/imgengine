export async function assertWorkerAbsent({accountId, token, fetchImpl = fetch}) {
  if (!/^[a-f0-9]{32}$/.test(accountId || '') || !token) throw Error('Missing Cloudflare read-only identity')
  const endpoint = `https://api.cloudflare.com/client/v4/accounts/${accountId}/workers/scripts?per_page=100`
  const response = await fetchImpl(endpoint, {headers: {Authorization: `Bearer ${token}`, Accept: 'application/json'}})
  if (!response.ok) throw Error(`Cloudflare Worker inventory unavailable (HTTP ${response.status})`)
  const payload = await response.json()
  if (payload.success !== true || !Array.isArray(payload.result)) throw Error('Cloudflare Worker inventory response is invalid')
  if (payload.result.some(script => script.id === 'imgengine')) throw Error('Dedicated imgengine Worker already exists; stop before any overwrite')
  if (!Number.isInteger(payload.result_info?.total_pages) || payload.result_info.total_pages !== 1) {
    throw Error('Worker inventory is incomplete or paginated; verify the full list before deployment')
  }
  return true
}

if (process.argv[1]?.endsWith('check-worker-absent.mjs')) {
  try {
    await assertWorkerAbsent({accountId: process.env.CLOUDFLARE_ACCOUNT_ID, token: process.env.CLOUDFLARE_API_TOKEN})
    console.log('Verified that the dedicated imgengine Worker does not already exist')
  } catch (error) {
    console.error('Worker target precondition blocked:', error.message)
    process.exitCode = 1
  }
}
