<script setup lang="ts">
import { computed } from 'vue'
import { tools } from '../../free-static/config/tools'

const props = defineProps<{ currentPath: string }>()
const alternatives = computed(() => tools.filter(tool => tool.path !== props.currentPath))
</script>

<template>
  <nav aria-label="Other Free tools" class="free-tool-links">
    <NuxtLink v-for="tool in alternatives" :key="tool.path" :to="tool.path">{{ tool.name }} locally</NuxtLink>
    <NuxtLink to="/">All Free tools</NuxtLink>
  </nav>
</template>

<style scoped>
.free-tool-links { display: flex; flex-wrap: wrap; gap: .25rem .55rem; margin-top: 1.25rem; }
.free-tool-links a { color: #b7d0ff; }
.free-tool-links a + a::before { color: var(--img-color-muted); content: '·'; margin-right: .55rem; }
</style>
