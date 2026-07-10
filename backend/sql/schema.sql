CREATE DATABASE IF NOT EXISTS food_delivery_system
  DEFAULT CHARACTER SET utf8mb4
  DEFAULT COLLATE utf8mb4_unicode_ci;

USE food_delivery_system;

CREATE TABLE IF NOT EXISTS users (
  id INT PRIMARY KEY AUTO_INCREMENT,
  email VARCHAR(255) NOT NULL UNIQUE,
  password_hash VARCHAR(255) NOT NULL,
  name VARCHAR(100) NOT NULL,
  role VARCHAR(20) NOT NULL DEFAULT 'customer',
  merchant_id INT NULL
);

SET @role_column_exists = (SELECT COUNT(*) FROM information_schema.columns
  WHERE table_schema = DATABASE() AND table_name = 'users' AND column_name = 'role');
SET @role_sql = IF(@role_column_exists = 0,
  'ALTER TABLE users ADD COLUMN role VARCHAR(20) NOT NULL DEFAULT ''customer''',
  'SELECT 1');
PREPARE role_stmt FROM @role_sql;
EXECUTE role_stmt;
DEALLOCATE PREPARE role_stmt;

SET @merchant_id_column_exists = (SELECT COUNT(*) FROM information_schema.columns
  WHERE table_schema = DATABASE() AND table_name = 'users' AND column_name = 'merchant_id');
SET @merchant_id_sql = IF(@merchant_id_column_exists = 0,
  'ALTER TABLE users ADD COLUMN merchant_id INT NULL',
  'SELECT 1');
PREPARE merchant_id_stmt FROM @merchant_id_sql;
EXECUTE merchant_id_stmt;
DEALLOCATE PREPARE merchant_id_stmt;

CREATE TABLE IF NOT EXISTS addresses (
  id INT PRIMARY KEY AUTO_INCREMENT,
  user_id INT NOT NULL,
  receiver VARCHAR(100) NOT NULL,
  phone VARCHAR(50) NOT NULL,
  detail VARCHAR(500) NOT NULL,
  INDEX idx_addresses_user_id (user_id),
  CONSTRAINT fk_addresses_user FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS merchants (
  id INT PRIMARY KEY AUTO_INCREMENT,
  name VARCHAR(100) NOT NULL,
  description VARCHAR(500) NOT NULL,
  open TINYINT(1) NOT NULL DEFAULT 1
);

CREATE TABLE IF NOT EXISTS dishes (
  id INT PRIMARY KEY AUTO_INCREMENT,
  merchant_id INT NOT NULL,
  category VARCHAR(100) NOT NULL,
  name VARCHAR(100) NOT NULL,
  description VARCHAR(500) NOT NULL,
  price_cents INT NOT NULL,
  available TINYINT(1) NOT NULL DEFAULT 1,
  sales INT NOT NULL DEFAULT 0,
  INDEX idx_dishes_merchant_id (merchant_id),
  CONSTRAINT fk_dishes_merchant FOREIGN KEY (merchant_id) REFERENCES merchants(id) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS orders (
  id VARCHAR(64) PRIMARY KEY,
  user_id INT NOT NULL,
  merchant_id INT NOT NULL,
  merchant_name VARCHAR(100) NOT NULL,
  address_text VARCHAR(800) NOT NULL,
  delivery_time VARCHAR(100) NOT NULL,
  created_at VARCHAR(50) NOT NULL,
  status VARCHAR(50) NOT NULL,
  INDEX idx_orders_user_id (user_id),
  CONSTRAINT fk_orders_user FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS order_items (
  id INT PRIMARY KEY AUTO_INCREMENT,
  order_id VARCHAR(64) NOT NULL,
  dish_id INT NOT NULL,
  dish_name VARCHAR(100) NOT NULL,
  price_cents INT NOT NULL,
  quantity INT NOT NULL,
  INDEX idx_order_items_order_id (order_id),
  CONSTRAINT fk_order_items_order FOREIGN KEY (order_id) REFERENCES orders(id) ON DELETE CASCADE
);

INSERT INTO merchants (id, name, description, open)
VALUES
  (1, '青禾简餐', '米饭套餐、轻食和热汤', 1),
  (2, '川味小馆', '麻辣川菜和下饭小炒', 1),
  (3, '晨光咖啡', '咖啡、甜点和早餐', 1)
ON DUPLICATE KEY UPDATE name = VALUES(name);

INSERT INTO users (email, password_hash, name, role, merchant_id)
VALUES
  ('customer@test.com', '1862733987598248703', '测试用户', 'customer', NULL),
  ('merchant@test.com', '1862733987598248703', '测试商家', 'merchant', 1),
  ('admin@test.com', '1862733987598248703', '测试管理员', 'admin', NULL)
ON DUPLICATE KEY UPDATE name = VALUES(name), role = VALUES(role), merchant_id = VALUES(merchant_id);

INSERT INTO dishes (id, merchant_id, category, name, description, price_cents, available, sales)
VALUES
  (1, 1, '套餐', '黑椒鸡腿饭', '鸡腿肉搭配时蔬和米饭', 2590, 1, 120),
  (2, 1, '轻食', '牛油果鸡胸沙拉', '高蛋白轻食沙拉', 3290, 1, 80),
  (3, 1, '汤品', '番茄牛肉汤', '酸甜番茄汤底', 1290, 1, 64),
  (4, 2, '热菜', '宫保鸡丁', '经典川味小炒', 2290, 1, 210),
  (5, 2, '热菜', '麻婆豆腐', '麻辣鲜香', 1690, 1, 180),
  (6, 2, '主食', '担担面', '香辣肉臊拌面', 1590, 1, 160),
  (7, 3, '咖啡', '拿铁', '中杯热拿铁', 2100, 1, 95),
  (8, 3, '早餐', '火腿芝士可颂', '酥皮可颂夹火腿芝士', 2400, 1, 70),
  (9, 3, '甜点', '巴斯克蛋糕', '焦香芝士蛋糕', 2800, 1, 55)
ON DUPLICATE KEY UPDATE name = VALUES(name);
