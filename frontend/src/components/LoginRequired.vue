<template>
  <div class="login-required">
    <strong>{{ title }}</strong>
    <span>{{ message }}</span>
    <button class="primary" @click="$emit('login')">去登录</button>
  </div>
</template>

<script setup>
defineProps({
  title: { type: String, required: true },
  message: { type: String, required: true }
})

defineEmits(['login'])
</script>
