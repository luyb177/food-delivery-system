# Frontend

Vue 3 前端应用，负责外卖平台的用户操作界面。

## 依赖

需要：

- Node.js
- npm

当前本机已验证：

```bash
node --version
npm --version
```

## 配置

前端默认请求后端：

```text
http://127.0.0.1:8888
```

如需修改后端地址，创建 `frontend/.env`：

```bash
cp .env.example .env
```

然后修改：

```text
VITE_API_BASE_URL=http://127.0.0.1:8888
```

## 安装依赖

在 `frontend/` 目录执行：

```bash
npm install
```

## 启动开发服务

在 `frontend/` 目录执行：

```bash
npm run dev
```

启动后访问 Vite 输出的地址，默认通常是：

```text
http://127.0.0.1:5173
```

## 构建

在 `frontend/` 目录执行：

```bash
npm run build
```

构建产物会输出到：

```text
frontend/dist/
```

## 使用顺序

先启动后端：

```bash
./build/backend/food_delivery_system
```

再启动前端：

```bash
cd frontend
npm run dev
```

前端当前支持：

- 邮箱验证码
- 注册
- 登录
- 商家列表
- 菜品列表
- 菜品搜索
- 添加地址
- 加入购物车
- 提交订单
- 查看订单
- 支付和推进订单状态

## 页面分区

前端使用侧边栏切换功能页面：

- 商家与菜品：无需登录，可以浏览、搜索商家和菜品
- 购物车：需要登录
- 收货地址：需要登录
- 我的订单：需要登录
- 个人中心：需要登录
- 商家管理：需要商家或管理员身份

未登录用户点击受保护页面时，会回到登录区域并显示登录提示；菜品的“加入购物车”按钮也会被禁用。

商家账号登录后会显示“商家管理”入口，可以进行商品上架、上架/下架和删除；普通用户不会显示该入口。

## 组件结构

页面状态和业务编排位于 `src/App.vue`，通用交互拆分为：

- `src/components/SidebarNav.vue`：侧边栏导航和角色入口
- `src/components/AuthModal.vue`：登录、注册和发送验证码表单
- `src/components/LoginRequired.vue`：受保护页面的未登录提示

API 请求统一由 `src/api.js` 处理，组件不直接拼接认证请求头。

## 登录状态

前端登录或注册成功后，会保存后端返回的 token：

```text
localStorage.food_delivery_token
```

同时保存当前用户信息：

```text
localStorage.food_delivery_user
```

后续请求会自动携带：

```http
Authorization: Bearer <token>
```

页面刷新后，如果本地仍有 token 和用户信息，会自动恢复登录态。

退出登录会清除本地 token 和用户信息。
