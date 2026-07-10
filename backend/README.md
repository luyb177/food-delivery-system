# Backend

C++ HTTP 后端服务，负责用户、邮箱验证码、商家菜品、地址、购物车、订单和 MySQL 持久化。

## 依赖

需要：

- CMake 3.20+
- C++20 编译器
- MySQL client 开发库
- libcurl

macOS 可安装：

```bash
brew install mysql-client
```

本项目已经通过 Homebrew 的 `mysql-client` 构建验证。

## 配置

配置文件：

```text
backend/config/app.yaml
```

当前后端默认：

- HTTP 地址：`127.0.0.1:8888`
- 存储：远程 MySQL
- 邮件：QQ SMTP，465 SSL，`AUTH=LOGIN`

MySQL 建表脚本：

```text
backend/sql/schema.sql
```

导入建表脚本：

```bash
MYSQL_PWD='你的MySQL密码' /opt/homebrew/opt/mysql-client/bin/mysql \
  -h 你的MySQL地址 \
  -P 3306 \
  -u root \
  < backend/sql/schema.sql
```

## 构建

在项目根目录执行：

```bash
cmake -S . -B build -DFDS_ENABLE_MYSQL=ON
cmake --build build
```

生成的后端可执行文件：

```text
build/backend/food_delivery_system
```

## 启动

在项目根目录执行：

```bash
./build/backend/food_delivery_system
```

启动成功后会看到：

```text
HTTP 服务已启动: http://127.0.0.1:8888
```

## 验证

健康检查：

```bash
curl http://127.0.0.1:8888/health
```

商家列表：

```bash
curl http://127.0.0.1:8888/merchants
```

发送邮箱验证码：

```bash
curl -X POST http://127.0.0.1:8888/auth/code \
  -H 'Content-Type: application/json' \
  -d '{"email":"你的邮箱@qq.com"}'
```

注册：

```bash
curl -X POST http://127.0.0.1:8888/auth/register \
  -H 'Content-Type: application/json' \
  -d '{"email":"你的邮箱@qq.com","password":"123456","name":"测试用户","code":"邮件验证码"}'
```

登录：

```bash
curl -X POST http://127.0.0.1:8888/auth/login \
  -H 'Content-Type: application/json' \
  -d '{"email":"你的邮箱@qq.com","password":"123456"}'
```

登录成功会返回 `token`。当前教学版 token 的结构为 `userId.expiresAt.role.signature`：

```json
{
  "success": true,
  "message": "登录成功",
  "user": {
    "id": 1,
    "email": "user@example.com",
    "name": "测试用户"
  },
  "token": "1.1783668175.customer.9959104417070662791"
}
```

需要登录的接口必须携带：

```http
Authorization: Bearer <token>
```

例如查看地址：

```bash
curl http://127.0.0.1:8888/addresses \
  -H 'Authorization: Bearer <token>'
```

添加地址不再需要传 `userId`，后端会从 token 中解析当前用户：

```bash
curl -X POST http://127.0.0.1:8888/addresses \
  -H 'Authorization: Bearer <token>' \
  -H 'Content-Type: application/json' \
  -d '{"receiver":"张三","phone":"13800000000","detail":"上海市测试路 1 号"}'
```

支付时必须传订单金额，后端会重新计算订单总额并进行校验：

```bash
curl -X POST http://127.0.0.1:8888/orders/pay \
  -H 'Authorization: Bearer <token>' \
  -H 'Content-Type: application/json' \
  -d '{"orderId":"OD订单号","amountCents":5180}'
```

## 身份认证

后端已加入鉴权中间件：

- `/auth/code`、`/auth/register`、`/auth/login`、商家和菜品浏览接口不需要 token
- 地址、购物车、订单接口需要 token
- 登录和注册成功后由后端生成 token
- 前端通过 `Authorization: Bearer <token>` 传递 token
- 后端中间件校验 token 后，把 `userId` 写入请求上下文
- 业务接口使用请求上下文中的 `userId`，不再相信前端传来的 `userId`

## 用户角色和商家绑定

当前 MVP 包含三种角色：

- `customer`：普通用户，可以浏览、购物车、地址和订单
- `merchant`：商家用户，只能管理自己绑定店铺的商品
- `admin`：管理员，可以管理全部商家和商品

商家用户通过 `users.merchant_id` 绑定 `merchants.id`。商家上架商品时，后端会忽略请求中的 `merchantId`，自动使用当前用户绑定的店铺，避免越权操作。

远程数据库已经创建以下测试账号，密码统一为 `123456`：

| 邮箱 | 角色 | 绑定店铺 |
| --- | --- | --- |
| `customer@test.com` | 普通用户 | 无 |
| `merchant@test.com` | 商家 | 店铺 1：青禾简餐 |
| `admin@test.com` | 管理员 | 全部店铺 |

## 主要接口

商家和菜品浏览：

- `GET /merchants`
- `GET /dishes?merchantId=1`
- `GET /dishes/search?q=鸡&category=套餐&minPriceCents=2000&maxPriceCents=5000&sort=price_asc`

管理商家和菜品：

- `POST /admin/merchants`
- `PUT /admin/merchants`
- `DELETE /admin/merchants`
- `POST /admin/dishes`
- `PUT /admin/dishes`
- `DELETE /admin/dishes`

地址：

- `GET /addresses`
- `POST /addresses`
- `PUT /addresses`
- `DELETE /addresses`

购物车：

- `GET /cart`
- `POST /cart/items`
- `PUT /cart/items`
- `DELETE /cart/items`
- `DELETE /cart`

订单：

- `POST /orders`
- `GET /orders`
- `POST /orders/pay`
- `POST /orders/advance`
- `POST /orders/cancel`

当前 token 格式是课程项目用的轻量签名 token：

```text
userId.expiresAt.role.signature
```

配置项：

```yaml
security:
  token_secret: food_delivery_system_token_secret
  token_ttl_seconds: 86400
```

## 邮件说明

Go 项目中使用的是 `gomail`。C++ 后端使用 `libcurl` 对齐了它的关键行为：

- 465 端口使用 SSL
- 强制 `AUTH=LOGIN`
- 发送 HTML 邮件

QQ 邮箱验证码发送已验证通过。
