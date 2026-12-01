import { expect, type Page } from '@playwright/test'

/** Run inside an existing lifecycle case, after native selection/removal proves hydration. */
export async function checkLocalPickerDrops(page: Page, buffer: Buffer) {
  const input = page.getByLabel('Choose a JPEG or PNG', { exact: true })
  const picker = page.getByRole('group', { name: 'Local image selection' })
  await expect(input).toBeEnabled()
  await expect(input).toBeFocused()
  const requests: string[] = []
  const observe = (request: import('@playwright/test').Request) => {
    if (/^https?:/.test(request.url()) && (request.method() !== 'GET' || request.postData())) requests.push(request.method())
  }
  page.on('request', observe)
  try {
    const drop = (count: number) => picker.evaluate((element, { bytes, count }) => {
      const transfer = new DataTransfer()
      for (let i = 0; i < count; i++) {
        transfer.items.add(new File([new Uint8Array(bytes)], 'synthetic-' + i + '.png', { type: 'image/png' }))
      }
      element.dispatchEvent(new DragEvent('drop', { dataTransfer: transfer, bubbles: true, cancelable: true }))
    }, { bytes: Array.from(buffer), count })
    const source = page.getByAltText('Local source image')
    await drop(2)
    await expect(page.getByRole('alert')).toHaveText('Choose or drop one image at a time.')
    await expect(source).toHaveCount(0)
    await drop(1)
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
    expect(requests).toEqual([])
  } finally { page.off('request', observe) }
}
