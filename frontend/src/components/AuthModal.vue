<template>
  <div v-if="open" class="modal-backdrop" @click.self="$emit('close')">
    <section class="auth-modal panel" aria-label="用户认证">
      <button class="modal-close" aria-label="关闭" @click="$emit('close')">×</button>
      <div class="tabs">
        <button :class="{ active: mode === 'login' }" @click="$emit('update:mode', 'login')">登录</button>
        <button :class="{ active: mode === 'register' }" @click="$emit('update:mode', 'register')">注册</button>
      </div>

      <form v-if="mode === 'login'" class="form" @submit.prevent="$emit('login', { ...loginForm })">
        <label>邮箱<input v-model.trim="loginForm.email" type="email" required /></label>
        <label>密码<input v-model="loginForm.password" type="password" required /></label>
        <button class="primary" type="submit">登录</button>
      </form>

      <form v-else class="form" @submit.prevent="$emit('register', { ...registerForm })">
        <label>邮箱<input v-model.trim="registerForm.email" type="email" required /></label>
        <button class="secondary" type="button" @click="$emit('send-code', registerForm.email)">发送验证码</button>
        <label>验证码<input v-model.trim="registerForm.code" inputmode="numeric" required /></label>
        <label>昵称<input v-model.trim="registerForm.name" required /></label>
        <label>密码<input v-model="registerForm.password" type="password" required /></label>
        <button class="primary" type="submit">完成注册</button>
      </form>
    </section>
  </div>
</template>

<script setup>
import { reactive } from 'vue'

defineProps({
  open: { type: Boolean, default: false },
  mode: { type: String, default: 'login' }
})

defineEmits(['close', 'login', 'register', 'send-code', 'update:mode'])

const loginForm = reactive({ email: '', password: '' })
const registerForm = reactive({ email: '', password: '', name: '', code: '' })
</script>
