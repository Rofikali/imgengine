import { expect, test } from '@playwright/test'

const freeTools = [
  ['Resize locally — no upload', '/resize-image'],
  ['Crop locally — no upload', '/crop-image'],
  ['Compress locally — no upload', '/compress-image'],
  ['Rotate locally — no upload', '/rotate-image'],
  ['Convert locally — no upload', '/convert-image'],
] as const

test('the landing page exposes every browser-local Free tool in a labelled navigation region', async ({ page }) => {
  // This test verifies the navigable DOM and link destinations, not the
  // resource-load lifecycle. Keep full-load checks in Free privacy/CSP tests.
  await page.goto('/', { waitUntil: 'domcontentloaded' })

  const navigation = page.getByRole('navigation', { name: 'Free image tools' })
  await expect(navigation).toBeVisible()

  for (const [name, path] of freeTools) {
    await expect(navigation.getByRole('link', process.env.IMGENGINE_STATIC_E2E === '1' ? { name: new RegExp('^' + name.split(' ')[0] + ' ') } : { name, exact: true })).toHaveAttribute('href', path)
  }

  await expect(page.getByRole('heading', { name: process.env.IMGENGINE_STATIC_E2E === '1' ? 'Free image tools that run in your browser.' : 'Create printable photo layouts.' })).toBeVisible()
  if (process.env.IMGENGINE_STATIC_E2E === '1') {
    await expect(page.getByRole('heading', { name: 'Private by design' })).toBeVisible()
    await expect(page.getByText('Selected images are processed in this browser.')).toBeVisible()
    await expect(page.getByText('No account is required to use the Free tools.')).toBeVisible()
  }
  expect(await page.evaluate(() => document.documentElement.scrollWidth <= window.innerWidth)).toBe(true)
})

for (const [, path] of freeTools) {
  test(`shared local picker accepts one file and rejects multiple on ${path}`, async ({ page }) => {
    await page.goto(path, { waitUntil: 'domcontentloaded' })
    const input = page.getByLabel('Choose a JPEG or PNG', { exact: true })
    const picker = page.getByRole('group', { name: 'Local image selection' })
    await expect(input).toBeEnabled()
    await expect(picker).toBeVisible()
    const posts: string[] = []
    page.on('request', request => {
      if (/^https?:/.test(request.url()) && (request.method() !== 'GET' || request.postData())) posts.push(request.method())
    })
    const drop = (count: number) => picker.evaluate(async (element, count) => {
      const canvas = document.createElement('canvas')
      canvas.width = 8; canvas.height = 6
      canvas.getContext('2d')!.fillRect(0, 0, 8, 6)
      const blob = await new Promise<Blob>((resolve, reject) => canvas.toBlob(value => value ? resolve(value) : reject(Error('fixture encoding failed')), 'image/png'))
      const transfer = new DataTransfer()
      for (let i = 0; i < count; i++) transfer.items.add(new File([blob], 'synthetic-' + i + '.png', { type: 'image/png' }))
      element.dispatchEvent(new DragEvent('drop', { dataTransfer: transfer, bubbles: true, cancelable: true }))
    }, count)
    await drop(2)
    await expect(page.getByRole('alert')).toHaveText('Choose or drop one image at a time.')
    await expect(page.getByAltText('Local source image')).toHaveCount(0)
    await drop(1)
    const source = page.getByAltText('Local source image')
    await expect(source).toBeVisible()
    await expect(page.getByRole('alert')).toHaveCount(0)
    const sourceUrl = await source.getAttribute('src')
    expect(sourceUrl).toMatch(/^blob:/)
    await drop(2)
    await expect(page.getByRole('alert')).toHaveText('Choose or drop one image at a time.')
    await expect(source).toHaveAttribute('src', sourceUrl!)
    await page.getByRole('button', { name: 'Remove image' }).click()
    await expect(source).toHaveCount(0)
    await expect(page.getByRole('alert')).toHaveCount(0)
    await expect(input).toBeFocused()
    expect(posts).toEqual([])
  })
}
