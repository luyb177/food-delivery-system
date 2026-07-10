<template>
  <div>
    <div class="sidebar-brand">外卖服务</div>
    <nav class="nav" aria-label="主导航">
      <button :class="{ active: activeView === 'catalog' }" @click="$emit('change', 'catalog')">
        <span>⌂</span> 商家与菜品
      </button>
      <button :class="{ active: activeView === 'cart' }" @click="$emit('change', 'cart')">
        <span>▣</span> 购物车 <em v-if="cartCount">{{ cartCount }}</em>
      </button>
      <button :class="{ active: activeView === 'addresses' }" @click="$emit('change', 'addresses')">
        <span>⌖</span> 收货地址
      </button>
      <button :class="{ active: activeView === 'orders' }" @click="$emit('change', 'orders')">
        <span>◷</span> 我的订单
      </button>
      <button :class="{ active: activeView === 'profile' }" @click="$emit('change', 'profile')">
        <span>◎</span> 个人中心
      </button>
      <button v-if="canManage" :class="{ active: activeView === 'merchant' }" @click="$emit('change', 'merchant')">
        <span>◆</span> 商家管理
      </button>
    </nav>
  </div>
</template>

<script setup>
defineProps({
  activeView: { type: String, required: true },
  cartCount: { type: Number, default: 0 },
  canManage: { type: Boolean, default: false }
})

defineEmits(['change'])
</script>
