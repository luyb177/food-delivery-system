<template>
  <main class="shell">
    <header class="topbar">
      <div class="topbar-left">
        <p class="eyebrow">Food Delivery System</p>
        <h1>外卖平台</h1>
        <div class="top-auth">
          <template v-if="currentUser">
            <span>{{ currentUser.name }} · {{ roleText }}</span>
            <button class="ghost small" @click="logout">退出登录</button>
          </template>
          <template v-else>
            <button class="small" @click="openAuth('login')">登录</button>
            <button class="primary small" @click="openAuth('register')">注册</button>
          </template>
        </div>
      </div>
      <div class="topbar-right">
        <div class="server-state" :class="{ online: healthOk }">
          {{ healthOk ? '后端已连接' : '等待后端' }}
        </div>
        <span v-if="currentUser" class="welcome">你好，{{ currentUser.name }}</span>
      </div>
    </header>

    <section class="app-layout">
      <aside class="sidebar">
        <SidebarNav
          :active-view="activeView"
          :cart-count="cart.items?.length || 0"
          :can-manage="canManage"
          @change="setView"
        />
      </aside>

      <section class="content">
        <template v-if="activeView === 'catalog'">
          <section class="toolbar">
            <input v-model.trim="keyword" placeholder="搜索菜品，例如 鸡、咖啡" @keyup.enter="searchDishes" />
            <button @click="searchDishes">搜索菜品</button>
            <button class="ghost" @click="loadMerchants">刷新商家</button>
          </section>

          <section class="grid two">
          <div class="panel">
            <h2>商家</h2>
            <div class="list">
              <button
                v-for="merchant in merchants"
                :key="merchant.id"
                class="merchant"
                :class="{ selected: selectedMerchant?.id === merchant.id }"
                @click="selectMerchant(merchant)"
              >
                <strong>{{ merchant.name }}</strong>
                <span>{{ merchant.description }}</span>
              </button>
            </div>
          </div>

          <div class="panel">
            <h2>菜品</h2>
            <div class="dish-list">
              <article v-for="dish in dishes" :key="dish.id" class="dish">
                <div>
                  <h3>{{ dish.name }}</h3>
                  <p>{{ dish.description }}</p>
                  <span>{{ dish.category }} · 销量 {{ dish.sales }}</span>
                </div>
                <div class="dish-action">
                  <strong>￥{{ (dish.priceCents / 100).toFixed(2) }}</strong>
                  <button :disabled="!currentUser" @click="addToCart(dish)">
                    {{ currentUser ? '加入购物车' : '登录后加入' }}
                  </button>
                </div>
              </article>
            </div>
          </div>
          </section>
          <p class="public-hint">浏览和搜索商家、菜品无需登录；加入购物车、地址和订单功能需要登录。</p>
        </template>

        <template v-else-if="activeView === 'cart'">
          <section v-if="currentUser" class="panel page-panel">
            <div class="section-heading"><div><p class="eyebrow">Current selection</p><h2>购物车</h2></div><button class="ghost" @click="loadCart">刷新</button></div>
            <div v-if="cart.items?.length" class="cart-items">
              <div v-for="item in cart.items" :key="item.dish.id" class="cart-row">
                <span>{{ item.dish.name }} x {{ item.quantity }}</span>
                <strong>￥{{ (item.subtotalCents / 100).toFixed(2) }}</strong>
                <div class="cart-actions">
                  <button @click="changeCartQuantity(item, item.quantity - 1)">−</button>
                  <button @click="changeCartQuantity(item, item.quantity + 1)">＋</button>
                  <button class="danger" @click="removeFromCart(item)">删除</button>
                </div>
              </div>
              <div class="total">合计 ￥{{ (cart.totalCents / 100).toFixed(2) }}</div>
              <div class="checkout-row">
                <select v-model.number="selectedAddressId">
                  <option :value="0">选择收货地址</option>
                  <option v-for="address in addresses" :key="address.id" :value="address.id">{{ address.receiver }} / {{ address.detail }}</option>
                </select>
                <button class="primary" :disabled="!selectedAddressId" @click="createOrder">提交订单</button>
                <button class="ghost" @click="clearCart">清空购物车</button>
              </div>
            </div>
            <p v-else class="empty">购物车为空</p>
          </section>
          <LoginRequired v-else title="登录后使用购物车" message="请先登录，才能添加菜品和提交订单。" @login="openLogin" />
        </template>

        <template v-else-if="activeView === 'addresses'">
          <section v-if="currentUser" class="panel page-panel">
            <div class="section-heading"><div><p class="eyebrow">Delivery</p><h2>收货地址</h2></div><button class="ghost" @click="loadAddresses">刷新</button></div>
            <form class="address-form" @submit.prevent="addAddress">
              <input v-model.trim="addressForm.receiver" placeholder="收货人" required />
              <input v-model.trim="addressForm.phone" placeholder="手机号" required />
              <input v-model.trim="addressForm.detail" placeholder="详细地址" required />
              <button class="primary" type="submit">添加地址</button>
            </form>
            <div class="address-list">
              <article v-for="address in addresses" :key="address.id" class="address-card">
                <strong>{{ address.receiver }}</strong><span>{{ address.phone }}</span><p>{{ address.detail }}</p>
              </article>
            </div>
          </section>
          <LoginRequired v-else title="登录后管理地址" message="请先登录，才能添加和选择收货地址。" @login="openLogin" />
        </template>

        <template v-else-if="activeView === 'orders'">
          <section v-if="currentUser" class="panel page-panel">
            <div class="section-heading"><div><p class="eyebrow">History</p><h2>我的订单</h2></div><button class="ghost" @click="loadOrders">刷新</button></div>
            <div class="orders">
              <article v-for="order in orders" :key="order.id" class="order">
                <strong>{{ order.merchantName }}</strong>
                <span>{{ order.statusText }} · ￥{{ (order.totalCents / 100).toFixed(2) }}</span>
                <small>{{ order.id }}</small>
                <div class="order-actions">
                  <button v-if="order.status === 'PendingPayment'" @click="payOrder(order)">支付</button>
                  <button v-if="['Paid', 'Accepted', 'Delivering'].includes(order.status)" @click="advanceOrder(order)">
                    推进
                  </button>
                </div>
              </article>
            </div>
          </section>
          <LoginRequired v-else title="登录后查看订单" message="请先登录，才能查看订单和支付状态。" @login="openLogin" />
        </template>

        <template v-else-if="activeView === 'profile'">
          <section v-if="currentUser" class="panel page-panel profile-panel">
            <p class="eyebrow">Account</p><h2>个人中心</h2>
            <p class="profile-email">{{ currentUser.email }}</p>
            <form class="form compact" @submit.prevent="updateProfile">
              <label>昵称<input v-model.trim="profileName" required /></label>
              <button class="primary" type="submit">保存修改</button>
            </form>
          </section>
          <LoginRequired v-else title="登录后查看个人中心" message="请先登录，才能修改个人信息。" @login="openLogin" />
        </template>

        <template v-else-if="activeView === 'merchant'">
          <section v-if="canManage" class="panel page-panel">
            <div class="section-heading"><div><p class="eyebrow">Merchant workspace</p><h2>商家管理</h2></div><span class="role-badge">{{ roleText }}</span></div>
            <form class="address-form" @submit.prevent="createDish">
              <input v-model.trim="merchantForm.category" placeholder="分类" required />
              <input v-model.trim="merchantForm.name" placeholder="商品名称" required />
              <input v-model.trim="merchantForm.description" placeholder="商品描述" required />
              <input v-model.number="merchantForm.priceCents" type="number" min="1" placeholder="价格(分)" required />
              <button class="primary" type="submit">上架商品</button>
            </form>
            <div class="dish-list">
              <article v-for="dish in dishes" :key="dish.id" class="dish">
                <div><h3>{{ dish.name }}</h3><p>{{ dish.description }}</p><span>{{ dish.available ? '已上架' : '已下架' }} · ￥{{ (dish.priceCents / 100).toFixed(2) }}</span></div>
                <div class="dish-action">
                  <button @click="toggleDish(dish)">{{ dish.available ? '下架' : '上架' }}</button>
                  <button class="danger" @click="removeDish(dish)">删除</button>
                </div>
              </article>
            </div>
          </section>
        </template>
      </section>
    </section>

    <AuthModal
      :open="authModalOpen"
      :mode="authMode"
      @close="authModalOpen = false"
      @update:mode="authMode = $event"
      @login="login"
      @register="register"
      @send-code="sendCode"
    />
    <div v-if="message" class="toast">{{ message }}</div>
  </main>
</template>

<script setup>
import { computed, onMounted, reactive, ref } from 'vue'
import { api, getAuthToken, setAuthToken } from './api'
import AuthModal from './components/AuthModal.vue'
import LoginRequired from './components/LoginRequired.vue'
import SidebarNav from './components/SidebarNav.vue'

const healthOk = ref(false)
const message = ref('')
const authMode = ref('login')
const authModalOpen = ref(false)
const activeView = ref('catalog')
const currentUser = ref(null)
const merchants = ref([])
const dishes = ref([])
const addresses = ref([])
const orders = ref([])
const selectedMerchant = ref(null)
const selectedAddressId = ref(0)
const keyword = ref('')
const cart = reactive({ items: [], totalCents: 0 })

const addressForm = reactive({ receiver: '', phone: '', detail: '' })
const profileName = ref('')
const merchantForm = reactive({ category: '', name: '', description: '', priceCents: 0 })

const canManage = computed(() => currentUser.value && ['merchant', 'admin'].includes(currentUser.value.role))
const roleText = computed(() => {
  if (currentUser.value?.role === 'admin') return '管理员'
  if (currentUser.value?.role === 'merchant') return '商家'
  return '用户'
})

const savedUser = window.localStorage.getItem('food_delivery_user')
if (savedUser && getAuthToken()) {
  currentUser.value = JSON.parse(savedUser)
  profileName.value = currentUser.value.name
}

function openAuth(mode) {
  authMode.value = mode
  authModalOpen.value = true
}

function openLogin() {
  authMode.value = 'login'
  activeView.value = 'catalog'
  authModalOpen.value = true
  notify('请先登录后使用该功能')
}

function setView(view) {
  // 页面导航只做前端体验拦截，后端仍会通过 AuthMiddleware 做最终鉴权。
  if (view !== 'catalog' && !currentUser.value) {
    openLogin()
    return
  }
  activeView.value = view
}

function notify(text) {
  message.value = text
  window.setTimeout(() => {
    if (message.value === text) message.value = ''
  }, 3500)
}

async function safeRun(fn) {
  try {
    await fn()
  } catch (error) {
    notify(error.message)
  }
}

async function checkHealth() {
  await safeRun(async () => {
    await api.health()
    healthOk.value = true
  })
}

async function sendCode(email) {
  await safeRun(async () => {
    const result = await api.sendCode(email)
    notify(result.message)
  })
}

async function register(payload) {
  await safeRun(async () => {
    const result = await api.register(payload)
    currentUser.value = result.user
    profileName.value = result.user.name
    setAuthToken(result.token)
    window.localStorage.setItem('food_delivery_user', JSON.stringify(result.user))
    authModalOpen.value = false
    notify(result.message)
    await refreshUserData()
  })
}

async function login(payload) {
  await safeRun(async () => {
    const result = await api.login(payload)
    currentUser.value = result.user
    profileName.value = result.user.name
    setAuthToken(result.token)
    window.localStorage.setItem('food_delivery_user', JSON.stringify(result.user))
    authModalOpen.value = false
    notify(result.message)
    await refreshUserData()
  })
}

async function updateProfile() {
  await safeRun(async () => {
    const result = await api.updateProfile({ name: profileName.value })
    currentUser.value = result.user
    profileName.value = result.user.name
    window.localStorage.setItem('food_delivery_user', JSON.stringify(result.user))
    notify(result.message)
  })
}

function logout() {
  currentUser.value = null
  activeView.value = 'catalog'
  authModalOpen.value = false
  setAuthToken('')
  window.localStorage.removeItem('food_delivery_user')
  addresses.value = []
  orders.value = []
  cart.items = []
  cart.totalCents = 0
}

async function loadMerchants() {
  await safeRun(async () => {
    const result = await api.merchants()
    merchants.value = result.merchants
    if (!selectedMerchant.value && merchants.value.length) {
      await selectMerchant(merchants.value[0])
    }
  })
}

async function selectMerchant(merchant) {
  selectedMerchant.value = merchant
  const result = await api.dishes(merchant.id)
  dishes.value = result.dishes
}

async function searchDishes() {
  await safeRun(async () => {
    const result = await api.searchDishes(keyword.value)
    dishes.value = result.dishes
  })
}

async function addToCart(dish) {
  await safeRun(async () => {
    const result = await api.addCartItem({ dishId: dish.id, quantity: 1 })
    notify(result.message)
    await loadCart()
  })
}

async function changeCartQuantity(item, quantity) {
  await safeRun(async () => {
    if (quantity <= 0) {
      await removeFromCart(item)
      return
    }
    await api.updateCartItem({ dishId: item.dish.id, quantity })
    await loadCart()
  })
}

async function removeFromCart(item) {
  await safeRun(async () => {
    await api.removeCartItem({ dishId: item.dish.id })
    await loadCart()
  })
}

async function clearCart() {
  await safeRun(async () => {
    await api.clearCart()
    await loadCart()
  })
}

async function loadCart() {
  if (!currentUser.value) return
  const result = await api.cart()
  cart.items = result.items
  cart.totalCents = result.totalCents
}

async function addAddress() {
  await safeRun(async () => {
    if (!currentUser.value) return
    await api.addAddress(addressForm)
    addressForm.receiver = ''
    addressForm.phone = ''
    addressForm.detail = ''
    await loadAddresses()
    notify('地址已添加')
  })
}

async function loadAddresses() {
  if (!currentUser.value) return
  const result = await api.addresses()
  addresses.value = result.addresses
  if (!selectedAddressId.value && addresses.value.length) {
    selectedAddressId.value = addresses.value[0].id
  }
}

async function createOrder() {
  await safeRun(async () => {
    const result = await api.createOrder({
      addressId: selectedAddressId.value,
      deliveryTime: '尽快送达'
    })
    notify(result.message)
    await loadCart()
    await loadOrders()
  })
}

async function loadOrders() {
  if (!currentUser.value) return
  const result = await api.orders()
  orders.value = result.orders
}

async function payOrder(order) {
  await safeRun(async () => {
    await api.payOrder({ orderId: order.id, amountCents: order.totalCents })
    await loadOrders()
  })
}

async function advanceOrder(order) {
  await safeRun(async () => {
    await api.advanceOrder({ orderId: order.id })
    await loadOrders()
  })
}

async function createDish() {
  await safeRun(async () => {
    await api.createDish({ merchantId: selectedMerchant.value?.id || 1, ...merchantForm })
    merchantForm.category = ''
    merchantForm.name = ''
    merchantForm.description = ''
    merchantForm.priceCents = 0
    if (selectedMerchant.value) await selectMerchant(selectedMerchant.value)
    notify('商品已上架')
  })
}

async function toggleDish(dish) {
  await safeRun(async () => {
    await api.updateDish({
      id: dish.id,
      category: dish.category,
      name: dish.name,
      description: dish.description,
      priceCents: dish.priceCents,
      available: !dish.available
    })
    if (selectedMerchant.value) await selectMerchant(selectedMerchant.value)
  })
}

async function removeDish(dish) {
  await safeRun(async () => {
    await api.removeDish(dish.id)
    if (selectedMerchant.value) await selectMerchant(selectedMerchant.value)
    notify('商品已删除')
  })
}

async function refreshUserData() {
  await Promise.all([loadAddresses(), loadCart(), loadOrders()])
}

onMounted(async () => {
  await checkHealth()
  await loadMerchants()
  if (currentUser.value) {
    await refreshUserData()
  }
})
</script>
