import { MAX_LOCAL_PIXELS } from './local-resize'

export const SIGNATURE_MAX_EDGE = 2048
export const SIGNATURE_MAX_PIXELS = 1_000_000
export const SIGNATURE_PAD_WIDTH = 800
export const SIGNATURE_PAD_HEIGHT = 300
export const SIGNATURE_MAX_POINTS = 8192
export const SIGNATURE_MAX_STROKES = 128
export interface SignatureBounds { x: number, y: number, width: number, height: number }

export function signatureSize(width: string, height: string) {
  if (![width, height].every(v => /^\d{1,4}$/.test(v))) throw Error('Enter whole-number output dimensions.')
  const w = Number(width), h = Number(height)
  if (w < 1 || h < 1 || w > SIGNATURE_MAX_EDGE || h > SIGNATURE_MAX_EDGE || w * h > SIGNATURE_MAX_PIXELS) throw Error('Use up to 2048 pixels per side and 1 megapixel.')
  return { width: w, height: h }
}

/** Convert a white/transparent-background source to black ink and alpha.
 * Integer luminance and white compositing; near-white cutoff is explicit.
 * Mutates only the caller-owned RGBA buffer. No recognition or authenticity claim.
 */
export function cleanSignaturePixels(data: Uint8ClampedArray, width: number, height: number, cutoff: number): SignatureBounds {
  if (![width, height].every(v => Number.isSafeInteger(v) && v > 0 && v <= 8192)
    || width * height > MAX_LOCAL_PIXELS || data.length !== width * height * 4
    || !Number.isInteger(cutoff) || cutoff < 128 || cutoff > 255) throw Error('Invalid signature raster.')
  let minX = width, minY = height, maxX = -1, maxY = -1
  for (let y = 0, i = 0; y < height; y++) {
    for (let x = 0; x < width; x++, i += 4) {
      const luminance = Math.round((299 * data[i]! + 587 * data[i + 1]! + 114 * data[i + 2]!) / 1000)
      const darkness = Math.round((255 - luminance) * data[i + 3]! / 255)
      const alpha = 255 - darkness >= cutoff ? 0 : darkness
      data[i] = data[i + 1] = data[i + 2] = 0
      data[i + 3] = alpha
      if (alpha) { minX = Math.min(minX, x); minY = Math.min(minY, y); maxX = Math.max(maxX, x); maxY = Math.max(maxY, y) }
    }
  }
  if (maxX < 0) throw Error('No visible signature ink. Draw or choose an image with dark ink on a light background.')
  return { x: minX, y: minY, width: maxX - minX + 1, height: maxY - minY + 1 }
}

export function fitSignature(bounds: SignatureBounds, width: number, height: number) {
  const margin = Math.floor(Math.min(width, height) * 0.05)
  const scale = Math.min((width - 2 * margin) / bounds.width, (height - 2 * margin) / bounds.height)
  const w = Math.max(1, Math.round(bounds.width * scale)), h = Math.max(1, Math.round(bounds.height * scale))
  return { x: Math.floor((width - w) / 2), y: Math.floor((height - h) / 2), width: w, height: h }
}
