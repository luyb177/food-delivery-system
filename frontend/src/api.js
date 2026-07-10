const API_BASE_URL = import.meta.env.VITE_API_BASE_URL || 'http://127.0.0.1:8888'

let authToken = window.localStorage.getItem('food_delivery_token') || ''

export function setAuthToken(token) {
  authToken = token || ''
  if (authToken) {
    window.localStorage.setItem('food_delivery_token', authToken)
  } else {
    window.localStorage.removeItem('food_delivery_token')
  }
}

export function getAuthToken() {
  return authToken
}

async function request(path, options = {}) {
  // 所有接口从这里统一注入 Bearer Token，组件无需重复处理请求头。
  const response = await fetch(`${API_BASE_URL}${path}`, {
    headers: {
      'Content-Type': 'application/json',
      ...(authToken ? { Authorization: `Bearer ${authToken}` } : {}),
      ...(options.headers || {})
    },
    ...options
  })
  const text = await response.text()
  const data = text ? JSON.parse(text) : {}
  if (!response.ok) {
    throw new Error(data.message || `请求失败：${response.status}`)
  }
  return data
}

export const api = {
  health: () => request('/health'),
  sendCode: (email) => request('/auth/code', {
    method: 'POST',
    body: JSON.stringify({ email })
  }),
  register: (payload) => request('/auth/register', {
    method: 'POST',
    body: JSON.stringify(payload)
  }),
  login: (payload) => request('/auth/login', {
    method: 'POST',
    body: JSON.stringify(payload)
  }),
  updateProfile: (payload) => request('/users/profile', {
    method: 'PUT',
    body: JSON.stringify(payload)
  }),
  merchants: () => request('/merchants'),
  dishes: (merchantId) => request(`/dishes?merchantId=${merchantId}`),
  searchDishes: (keyword) => request(`/dishes/search?q=${encodeURIComponent(keyword)}`),
  addresses: () => request('/addresses'),
  addAddress: (payload) => request('/addresses', {
    method: 'POST',
    body: JSON.stringify(payload)
  }),
  cart: () => request('/cart'),
  addCartItem: (payload) => request('/cart/items', {
    method: 'POST',
    body: JSON.stringify(payload)
  }),
  updateCartItem: (payload) => request('/cart/items', {
    method: 'PUT',
    body: JSON.stringify(payload)
  }),
  removeCartItem: (payload) => request('/cart/items', {
    method: 'DELETE',
    body: JSON.stringify(payload)
  }),
  clearCart: () => request('/cart', { method: 'DELETE' }),
  createOrder: (payload) => request('/orders', {
    method: 'POST',
    body: JSON.stringify(payload)
  }),
  orders: () => request('/orders'),
  payOrder: (payload) => request('/orders/pay', {
    method: 'POST',
    body: JSON.stringify(payload)
  }),
  advanceOrder: (payload) => request('/orders/advance', {
    method: 'POST',
    body: JSON.stringify(payload)
  }),
  cancelOrder: (payload) => request('/orders/cancel', {
    method: 'POST',
    body: JSON.stringify(payload)
  }),
  createDish: (payload) => request('/admin/dishes', { method: 'POST', body: JSON.stringify(payload) }),
  updateDish: (payload) => request('/admin/dishes', { method: 'PUT', body: JSON.stringify(payload) }),
  removeDish: (id) => request('/admin/dishes', { method: 'DELETE', body: JSON.stringify({ id }) })
}
