# 外卖平台

一个适合课程展示和 CLion 开发的前后端分离外卖平台 MVP。后端使用 C++20 提供 HTTP API，前端使用 Vue 3，数据层支持远程 MySQL，邮件验证码通过 SMTP 发送。

## 已实现功能

### 用户端

- 邮箱验证码注册、登录、退出登录
- Token 登录态恢复和 Bearer Token 请求认证
- 个人昵称修改
- 商家列表和菜品列表浏览
- 菜品关键字搜索
- 登录后添加、修改、删除和清空购物车
- 登录后添加收货地址
- 从购物车创建订单
- 模拟支付和订单状态推进

未登录用户可以浏览和搜索商家、菜品，但不能使用购物车、地址、订单和个人中心。

### 商家端

- 商家账号与店铺绑定
- 上架商品
- 商品上架/下架
- 删除自己店铺的商品
- 商家只能修改绑定店铺的数据

### 管理员端

- 使用 `admin` 角色访问平台管理接口
- 管理商家和菜品
- 管理员可访问商家管理范围内的全部店铺

## 技术栈

| 部分 | 技术 |
| --- | --- |
| 后端语言 | C++20 |
| HTTP 服务 | 项目内置轻量 HTTP Server |
| 后端构建 | CMake 3.20+ |
| 后端 IDE | CLion |
| 前端 | Vue 3 + Vite + JavaScript + CSS |
| 数据库 | MySQL / MySQL Connector/C |
| 邮件 | libcurl + SMTP |
| 配置 | YAML 配置文件 |

## 项目结构

```text
food-delivery-system/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── backend/
│   ├── CMakeLists.txt
│   ├── config/
│   │   ├── app.example.yaml   # 可提交的配置模板
│   │   └── app.yaml            # 本地配置，不提交
│   ├── include/
│   │   ├── app/                # 应用装配接口
│   │   ├── config/             # 配置读取接口
│   │   ├── domain/             # 领域模型
│   │   ├── http/               # HTTP、路由、中间件、控制器
│   │   ├── repositories/       # 仓储接口
│   │   └── services/           # 服务接口
│   ├── src/
│   │   ├── app/                # 组合根和依赖注入
│   │   ├── config/             # YAML 和路径处理
│   │   ├── domain/             # User、Merchant、Dish、Order 等模型
│   │   ├── http/               # Server、Router、AuthMiddleware、ApiController
│   │   ├── repositories/       # 文件仓储和 MySQL 仓储实现
│   │   ├── services/           # 认证、目录、购物车、订单等业务
│   │   └── utils/              # 字符串和时间工具
│   ├── sql/schema.sql          # 建表、迁移和演示数据
│   └── data/                   # 文件存储模式下的本地数据
└── frontend/
    ├── src/App.vue             # 页面状态和业务编排
    ├── src/components/         # AuthModal、SidebarNav、LoginRequired
    ├── src/api.js              # 统一 HTTP 请求和 Token 注入
    ├── src/styles.css          # 页面样式
    └── .env.example            # 前端 API 地址模板
```

## 环境要求

- macOS 或 Linux
- CMake 3.20 或更高版本
- 支持 C++20 的编译器
- MySQL Connector/C 或 MySQL client 开发库
- libcurl
- Node.js 18+ 和 npm
- 可访问的 MySQL 实例。项目当前支持远程 MySQL

macOS 使用 Homebrew 安装依赖：

```bash
brew install cmake mysql-client curl
```

如果 MySQL client 安装在非默认目录，需要在 CLion 或 CMake 中补充 include/library 路径。

## 配置后端

首次配置：

```bash
cp backend/config/app.example.yaml backend/config/app.yaml
```

然后编辑 `backend/config/app.yaml`，填写远程 MySQL 和邮件参数：

```yaml
storage:
  type: mysql

mysql:
  host: your-mysql-host
  port: 3306
  database: food_delivery_system
  user: your-user
  password: your-password

email:
  enabled: true
  from: your-mail@qq.com
  password: smtp-app-password
  smtp_host: smtp.qq.com
  smtp_port: 465
```

`app.yaml` 已被 `.gitignore` 忽略，请不要把真实数据库密码、邮箱授权码或 Token 密钥提交到 Git。

邮件配置说明：

- QQ 邮箱使用 SMTP 授权码，不是邮箱登录密码
- 465 端口使用 SSL
- 本地不需要发送验证码时，可设置 `email.enabled: false`，验证码会输出到后端控制台

## 初始化 MySQL

创建数据库后执行 schema：

```bash
mysql -h your-mysql-host \
  -P 3306 \
  -u your-user \
  -p food_delivery_system < backend/sql/schema.sql
```

也可以使用 MySQL client 的绝对路径，例如 macOS Homebrew：

```bash
/opt/homebrew/opt/mysql-client/bin/mysql \
  -h your-mysql-host -P 3306 -u your-user -p \
  food_delivery_system < backend/sql/schema.sql
```

数据库脚本包含用户、商家、菜品、地址、订单相关表，以及用于演示的测试账号和店铺数据。远程数据库还需要允许当前电脑 IP 访问 3306 端口。

## 启动后端

在项目根目录执行：

```bash
cmake -S . -B build -DFDS_ENABLE_MYSQL=ON
cmake --build build
./build/backend/food_delivery_system
```

后端默认监听：

```text
http://127.0.0.1:8888
```

健康检查：

```bash
curl http://127.0.0.1:8888/health
```

也可以在 CLion 中打开项目根目录，选择 `food_delivery_system` 运行目标。后端启动时会从项目目录读取 `backend/config/app.yaml`。

## 启动前端

```bash
cd frontend
npm install
npm run dev
```

Vite 默认地址通常是：

```text
http://localhost:5173
```

前端默认请求 `http://127.0.0.1:8888`。如需修改后端地址：

```bash
cp frontend/.env.example frontend/.env
```

编辑 `frontend/.env`：

```env
VITE_API_BASE_URL=http://127.0.0.1:8888
```

注意：当前 API 路径直接使用 `/health`、`/merchants`、`/orders` 等路径，不额外添加 `/api` 前缀。

## 演示账号

数据库脚本会创建以下账号，密码均为 `123456`：

| 邮箱 | 角色 | 用途 |
| --- | --- | --- |
| `customer@test.com` | `customer` | 用户端购物、地址和订单 |
| `merchant@test.com` | `merchant` | 管理绑定店铺的商品 |
| `admin@test.com` | `admin` | 平台级商家和商品管理 |

商家账号绑定演示店铺“青禾简餐”。登录后刷新页面即可看到对应角色入口。

## 架构和请求流程

```text
HTTP Request
    -> Router
    -> AuthMiddleware
       （解析 Bearer Token、验证签名、检查过期时间和角色）
    -> ApiController
    -> Service
       （认证、目录、购物车、地址、订单业务规则）
    -> Repository Interface
    -> MySQL Repository / File Repository
```

后端使用接口隔离各层：

- Controller 负责 HTTP 参数和响应
- Service 负责业务规则和权限边界
- Repository 负责数据读写
- Domain 只表达领域数据和状态
- Application 负责依赖注入和存储实现选择

需要登录的请求必须携带：

```http
Authorization: Bearer <token>
```

前端会自动将登录返回的 Token 保存到浏览器 `localStorage`，并由 `frontend/src/api.js` 统一注入请求头。后端不会信任前端传入的 `userId`，而是从 Token 中读取当前用户身份。

## 主要接口

### 公开接口

| 方法 | 路径 | 说明 |
| --- | --- | --- |
| `GET` | `/health` | 健康检查 |
| `POST` | `/auth/code` | 发送邮箱验证码 |
| `POST` | `/auth/register` | 邮箱注册 |
| `POST` | `/auth/login` | 登录并返回 Token |
| `GET` | `/merchants` | 商家列表 |
| `GET` | `/dishes?merchantId=1` | 商家菜品 |
| `GET` | `/dishes/search?q=鸡` | 搜索菜品 |

### 用户接口

| 方法 | 路径 | 说明 |
| --- | --- | --- |
| `GET/POST/PUT/DELETE` | `/addresses` | 地址查询和管理 |
| `GET/POST/PUT/DELETE` | `/cart`、`/cart/items` | 购物车管理 |
| `GET/POST` | `/orders` | 查询和创建订单 |
| `POST` | `/orders/pay` | 模拟支付 |
| `POST` | `/orders/advance` | 推进订单状态 |
| `POST` | `/orders/cancel` | 取消订单 |
| `PUT` | `/users/profile` | 修改个人资料 |

### 管理接口

| 方法 | 路径 | 权限 |
| --- | --- | --- |
| `POST/PUT/DELETE` | `/admin/merchants` | `admin` |
| `POST/PUT/DELETE` | `/admin/dishes` | `merchant` 或 `admin` |

## 订单状态

```text
PendingPayment -> Paid -> Accepted -> Delivering -> Completed
PendingPayment -> Cancelled
Paid -> Cancelled
```

订单创建时会保存菜品名称和价格快照，之后修改商品不会影响历史订单。

## 构建验证

后端：

```bash
cmake -S . -B build -DFDS_ENABLE_MYSQL=ON
cmake --build build --clean-first
```

前端：

```bash
cd frontend
npm install
npm run build
```

## 常见问题

### 后端提示找不到 MySQL client

确认已安装 `mysql-client` 或 MySQL Connector/C，并使用 `-DFDS_ENABLE_MYSQL=ON` 重新配置 CMake。必要时删除旧的 build 目录后重新执行配置。

### 前端显示“等待后端”

确认后端已经启动、端口为 8888，并检查 `frontend/.env` 中的 `VITE_API_BASE_URL` 是否正确。修改 `.env` 后需要重启 Vite。

### 登录后仍然显示登录提示

刷新页面后确认顶部显示用户昵称，并检查浏览器 `localStorage` 中是否存在 `food_delivery_token`。如果后端重置了 `security.token_secret`，需要退出登录后重新登录。

### 邮件验证码收不到

确认邮箱 SMTP 授权码正确、QQ 邮箱 SMTP 服务已开启，并检查后端控制台输出。开发时可以暂时关闭邮件发送，直接使用控制台验证码。

## MVP 边界

- 当前购物车保存在服务进程内存中，后端重启后会清空。
- 用户、商家、菜品、地址和订单使用 MySQL 持久化。
- 支付和订单推进是演示流程，不连接真实支付平台。
- 当前 Token 是教学用途的轻量签名格式，生产环境应替换为标准 JWT/OIDC，并增加刷新、撤销和密钥轮换。
- 当前 HTTP Server 是轻量课程实现，后续可在不改变 Service/Repository 接口的前提下替换为 Crow、Drogon 或 Boost.Beast。
