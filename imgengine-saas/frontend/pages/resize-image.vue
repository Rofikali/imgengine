<script setup lang="ts">
import FreeEditorFeedback from '~/components/free/FreeEditorFeedback.vue'
import { ref } from 'vue'
import { useLocalResize } from '~/composables/useLocalResize'
const { source, result, width, height, locked, busy, error, message, dimensionsError, select, change, toggleLock, resize, cancel, reset } = useLocalResize()
const input = ref<HTMLInputElement | null>(null)
const pickerError = ref('')
function choose(event: Event) {
  const target = event.target as HTMLInputElement
  const file = target.files?.[0]
  target.value = ''
  if (!file) return
  pickerError.value = ''
  void select(file)
}
function drop(event: DragEvent) {
  const files = event.dataTransfer?.files
  if (!files?.length) return
  if (files.length !== 1) {
    pickerError.value = 'Choose or drop one image at a time.'
    return
  }
  pickerError.value = ''
  void select(files[0])
}
function remove() { pickerError.value = ''; reset(); input.value?.focus() }
const guide = 'Choose a JPEG or PNG, set its width and height in pixels, then download the resized PNG. Your browser processes the image on your device.'
useSeoMeta({ title: 'Resize an image locally — IMGENGINE', description: guide })
</script>

<template>
  <main class="page-shell">
    <section class="render-card local-resize" aria-labelledby="resize-title">
      <p class="eyebrow">IMGENGINE · LOCAL TOOL</p>
      <h1 id="resize-title">Resize an image</h1>
      <p class="intro">{{ guide }}</p>
      <p class="help">No upload or account required.</p>
      <p class="help">Up to 4 MiB, 4 megapixels and 8192 pixels per side. Stored pixels are shown without EXIF rotation; metadata is not preserved. Colors may vary by browser.</p>
      <form class="render-form" @submit.prevent="resize">
        <div class="local-picker" role="group" aria-label="Local image selection" @dragover.prevent @drop.prevent="drop">
          <label for="local-file">Choose a JPEG or PNG</label>
          <p id="local-picker-help" class="help">Drop one image here, or use the file chooser. Your image stays on this device.</p>
          <input id="local-file" ref="input" type="file" accept="image/jpeg,image/png" aria-describedby="local-picker-help" @change="choose">
        </div>
        <fieldset v-if="source" class="layout-fields" :disabled="busy">
          <legend>Output size in pixels</legend>
          <label>Width <input :value="width" inputmode="numeric" aria-describedby="size-help" @input="change('width', ($event.target as HTMLInputElement).value)"></label>
          <label>Height <input :value="height" inputmode="numeric" aria-describedby="size-help" @input="change('height', ($event.target as HTMLInputElement).value)"></label>
          <label class="layout-note"><span><input type="checkbox" :checked="locked" @change="toggleLock(($event.target as HTMLInputElement).checked)"> Maintain aspect ratio</span></label>
          <p id="size-help" class="help layout-note">1–4096 pixels per side, up to 4 megapixels. Aspect lock rounds to the nearest pixel.</p>
        </fieldset>
        <p v-if="dimensionsError" class="error" role="alert">{{ dimensionsError }}</p>
        <div class="selection-actions">
          <button v-if="source" class="primary" type="submit" :disabled="busy || !!dimensionsError">Resize locally</button>
          <button v-if="busy" class="secondary" type="button" @click="cancel">Cancel</button>
          <button v-if="source || busy || error" class="secondary" type="button" @click="remove">Remove image</button>
        </div>
      </form>
      <FreeEditorFeedback :message="message" :error="pickerError || error" />
      <div v-if="source" class="result">
        <p class="help">Source: {{ source.width }} × {{ source.height }} pixels.</p>
        <img :src="source.url" alt="Local source image">
      </div>
      <section v-if="result" class="result" aria-label="Resized image">
        <img :src="result" alt="Resized PNG preview">
        <a class="primary" :href="result" download="imgengine-resized.png">Download PNG</a>
      </section>
    <FreeToolLinks current-path="/resize-image" />
    </section>
  </main>
</template>

<style scoped>
.local-resize > .help { margin-top: 1rem; }
.local-picker { display: grid; gap: .6rem; min-width: 0; padding: 1rem; border: 1px dashed #6987b8; border-radius: .85rem; background: #0a1526; }
.local-picker:focus-within { border-color: var(--img-color-link-focus); }
.local-picker .help { margin: 0; }
input[type=file] { max-width: 100%; min-width: 0; }
input:focus-visible { outline: 3px solid #b7d0ff; outline-offset: 3px; }
</style>
