#ifdef FDS_ENABLE_MYSQL

#include "repositories/mysql/MySqlRepositories.h"

#include <map>
#include <stdexcept>

namespace fds::repositories::mysql {

namespace {

MYSQL_RES* query(MySqlConnectionPtr connection, const std::string& sql) {
    connection->execute(sql);
    auto* result = mysql_store_result(connection->get());
    if (result == nullptr && mysql_field_count(connection->get()) != 0) {
        throw std::runtime_error(mysql_error(connection->get()));
    }
    return result;
}

std::string q(const MySqlConnectionPtr& connection, const std::string& value) {
    return "'" + connection->escape(value) + "'";
}

}  // namespace

MySqlUserRepository::MySqlUserRepository(MySqlConnectionPtr connection) : connection_(std::move(connection)) {}

std::vector<domain::User> MySqlUserRepository::findAll() const {
    std::vector<domain::User> users;
    auto* result = query(connection_, "SELECT id, email, password_hash, name, role, merchant_id FROM users ORDER BY id");
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result)) != nullptr) {
        users.push_back({std::stoi(row[0]), row[1], row[2], row[3], row[4] == nullptr ? "customer" : row[4],
                         row[5] == nullptr ? 0 : std::stoi(row[5])});
    }
    mysql_free_result(result);
    return users;
}

void MySqlUserRepository::saveAll(const std::vector<domain::User>& users) {
    for (const auto& user : users) {
        connection_->execute("INSERT INTO users (id, email, password_hash, name, role, merchant_id) VALUES (" + std::to_string(user.id) +
                             ", " + q(connection_, user.email) + ", " + q(connection_, user.passwordHash) + ", " +
                             q(connection_, user.name) + ", " + q(connection_, user.role) + ", " + std::to_string(user.merchantId) + ") ON DUPLICATE KEY UPDATE email = VALUES(email), "
                             "password_hash = VALUES(password_hash), name = VALUES(name), role = VALUES(role), merchant_id = VALUES(merchant_id)");
    }
}

MySqlAddressRepository::MySqlAddressRepository(MySqlConnectionPtr connection) : connection_(std::move(connection)) {}

std::vector<domain::Address> MySqlAddressRepository::findAll() const {
    std::vector<domain::Address> addresses;
    auto* result = query(connection_, "SELECT id, user_id, receiver, phone, detail FROM addresses ORDER BY id");
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result)) != nullptr) {
        addresses.push_back({std::stoi(row[0]), std::stoi(row[1]), row[2], row[3], row[4]});
    }
    mysql_free_result(result);
    return addresses;
}

void MySqlAddressRepository::saveAll(const std::vector<domain::Address>& addresses) {
    connection_->execute("DELETE FROM addresses");
    for (const auto& address : addresses) {
        connection_->execute("INSERT INTO addresses (id, user_id, receiver, phone, detail) VALUES (" +
                             std::to_string(address.id) + ", " + std::to_string(address.userId) + ", " +
                             q(connection_, address.receiver) + ", " + q(connection_, address.phone) + ", " +
                             q(connection_, address.detail) + ")");
    }
}

MySqlCatalogRepository::MySqlCatalogRepository(MySqlConnectionPtr connection) : connection_(std::move(connection)) {}

std::vector<domain::Merchant> MySqlCatalogRepository::findAllMerchants() const {
    std::vector<domain::Merchant> merchants;
    auto* result = query(connection_, "SELECT id, name, description, open FROM merchants ORDER BY id");
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result)) != nullptr) {
        merchants.push_back({std::stoi(row[0]), row[1], row[2], std::stoi(row[3]) == 1});
    }
    mysql_free_result(result);
    return merchants;
}

std::vector<domain::Dish> MySqlCatalogRepository::findAllDishes() const {
    std::vector<domain::Dish> dishes;
    auto* result = query(
        connection_, "SELECT id, merchant_id, category, name, description, price_cents, available, sales FROM dishes ORDER BY id");
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result)) != nullptr) {
        dishes.push_back({std::stoi(row[0]), std::stoi(row[1]), row[2], row[3], row[4], std::stoi(row[5]),
                          std::stoi(row[6]) == 1, std::stoi(row[7])});
    }
    mysql_free_result(result);
    return dishes;
}

void MySqlCatalogRepository::saveMerchants(const std::vector<domain::Merchant>& merchants) {
    for (const auto& merchant : merchants) {
        connection_->execute("INSERT INTO merchants (id, name, description, open) VALUES (" + std::to_string(merchant.id) + ", " +
                             q(connection_, merchant.name) + ", " + q(connection_, merchant.description) + ", " +
                             std::to_string(merchant.open ? 1 : 0) + ") ON DUPLICATE KEY UPDATE name=VALUES(name), description=VALUES(description), open=VALUES(open)");
    }
}

void MySqlCatalogRepository::saveDishes(const std::vector<domain::Dish>& dishes) {
    for (const auto& dish : dishes) {
        connection_->execute("INSERT INTO dishes (id, merchant_id, category, name, description, price_cents, available, sales) VALUES (" +
                             std::to_string(dish.id) + ", " + std::to_string(dish.merchantId) + ", " + q(connection_, dish.category) + ", " +
                             q(connection_, dish.name) + ", " + q(connection_, dish.description) + ", " + std::to_string(dish.priceCents) + ", " +
                             std::to_string(dish.available ? 1 : 0) + ", " + std::to_string(dish.sales) + ") ON DUPLICATE KEY UPDATE merchant_id=VALUES(merchant_id), category=VALUES(category), name=VALUES(name), description=VALUES(description), price_cents=VALUES(price_cents), available=VALUES(available), sales=VALUES(sales)");
    }
}

void MySqlCatalogRepository::removeMerchant(int id) {
    connection_->execute("DELETE FROM merchants WHERE id=" + std::to_string(id));
}

void MySqlCatalogRepository::removeDish(int id) {
    connection_->execute("DELETE FROM dishes WHERE id=" + std::to_string(id));
}

void MySqlCatalogRepository::seedIfEmpty() {
    auto* result = query(connection_, "SELECT COUNT(*) FROM merchants");
    MYSQL_ROW row = mysql_fetch_row(result);
    const int count = row == nullptr ? 0 : std::stoi(row[0]);
    mysql_free_result(result);
    if (count > 0) {
        return;
    }
    connection_->execute("INSERT INTO merchants (id, name, description, open) VALUES "
                         "(1,'青禾简餐','米饭套餐、轻食和热汤',1),"
                         "(2,'川味小馆','麻辣川菜和下饭小炒',1),"
                         "(3,'晨光咖啡','咖啡、甜点和早餐',1)");
    connection_->execute("INSERT INTO dishes (id, merchant_id, category, name, description, price_cents, available, sales) VALUES "
                         "(1,1,'套餐','黑椒鸡腿饭','鸡腿肉搭配时蔬和米饭',2590,1,120),"
                         "(2,1,'轻食','牛油果鸡胸沙拉','高蛋白轻食沙拉',3290,1,80),"
                         "(3,1,'汤品','番茄牛肉汤','酸甜番茄汤底',1290,1,64),"
                         "(4,2,'热菜','宫保鸡丁','经典川味小炒',2290,1,210),"
                         "(5,2,'热菜','麻婆豆腐','麻辣鲜香',1690,1,180),"
                         "(6,2,'主食','担担面','香辣肉臊拌面',1590,1,160),"
                         "(7,3,'咖啡','拿铁','中杯热拿铁',2100,1,95),"
                         "(8,3,'早餐','火腿芝士可颂','酥皮可颂夹火腿芝士',2400,1,70),"
                         "(9,3,'甜点','巴斯克蛋糕','焦香芝士蛋糕',2800,1,55)");
}

MySqlOrderRepository::MySqlOrderRepository(MySqlConnectionPtr connection) : connection_(std::move(connection)) {}

std::vector<domain::Order> MySqlOrderRepository::findAll() const {
    std::map<std::string, domain::Order> orders;
    auto* orderResult = query(connection_,
                              "SELECT id, user_id, merchant_id, merchant_name, address_text, delivery_time, created_at, status FROM orders ORDER BY created_at DESC");
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(orderResult)) != nullptr) {
        domain::Order order;
        order.id = row[0];
        order.userId = std::stoi(row[1]);
        order.merchantId = std::stoi(row[2]);
        order.merchantName = row[3];
        order.addressText = row[4];
        order.deliveryTime = row[5];
        order.createdAt = row[6];
        order.status = domain::orderStatusFromCode(row[7]);
        orders[order.id] = order;
    }
    mysql_free_result(orderResult);

    auto* itemResult =
        query(connection_, "SELECT order_id, dish_id, dish_name, price_cents, quantity FROM order_items ORDER BY id");
    while ((row = mysql_fetch_row(itemResult)) != nullptr) {
        const std::string orderId = row[0];
        if (orders.contains(orderId)) {
            orders[orderId].items.push_back({std::stoi(row[1]), row[2], std::stoi(row[3]), std::stoi(row[4])});
        }
    }
    mysql_free_result(itemResult);

    std::vector<domain::Order> result;
    for (auto& [_, order] : orders) {
        result.push_back(order);
    }
    return result;
}

void MySqlOrderRepository::saveAll(const std::vector<domain::Order>& orders) {
    connection_->execute("DELETE FROM order_items");
    connection_->execute("DELETE FROM orders");
    for (const auto& order : orders) {
        connection_->execute("INSERT INTO orders (id, user_id, merchant_id, merchant_name, address_text, delivery_time, created_at, status) VALUES (" +
                             q(connection_, order.id) + ", " + std::to_string(order.userId) + ", " +
                             std::to_string(order.merchantId) + ", " + q(connection_, order.merchantName) + ", " +
                             q(connection_, order.addressText) + ", " + q(connection_, order.deliveryTime) + ", " +
                             q(connection_, order.createdAt) + ", " + q(connection_, domain::toCode(order.status)) + ")");
        for (const auto& item : order.items) {
            connection_->execute("INSERT INTO order_items (order_id, dish_id, dish_name, price_cents, quantity) VALUES (" +
                                 q(connection_, order.id) + ", " + std::to_string(item.dishId) + ", " +
                                 q(connection_, item.dishName) + ", " + std::to_string(item.priceCents) + ", " +
                                 std::to_string(item.quantity) + ")");
        }
    }
}

}  // namespace fds::repositories::mysql

#endif
