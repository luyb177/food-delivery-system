#ifdef FDS_ENABLE_MYSQL

#include "repositories/mysql/MySqlConnection.h"

#include <stdexcept>
#include <vector>

namespace fds::repositories::mysql {

MySqlConnection::MySqlConnection(const config::AppConfig& config) {
    // MySQL 连接由仓储层共享，统一设置 utf8mb4 并从 YAML 读取远程连接参数。
    connection_ = mysql_init(nullptr);
    if (connection_ == nullptr) {
        throw std::runtime_error("mysql_init failed");
    }
    mysql_options(connection_, MYSQL_SET_CHARSET_NAME, "utf8mb4");
    const auto host = config.get("mysql.host", "127.0.0.1");
    const auto user = config.get("mysql.user", "root");
    const auto password = config.get("mysql.password", "");
    const auto database = config.get("mysql.database", "food_delivery_system");
    const auto port = static_cast<unsigned int>(config.getInt("mysql.port", 3306));
    if (mysql_real_connect(connection_, host.c_str(), user.c_str(), password.c_str(), database.c_str(), port, nullptr,
                           0) == nullptr) {
        const std::string error = mysql_error(connection_);
        mysql_close(connection_);
        connection_ = nullptr;
        throw std::runtime_error("连接 MySQL 失败: " + error);
    }
}

MySqlConnection::~MySqlConnection() {
    if (connection_ != nullptr) {
        mysql_close(connection_);
    }
}

MYSQL* MySqlConnection::get() const {
    return connection_;
}

void MySqlConnection::execute(const std::string& sql) const {
    if (mysql_query(connection_, sql.c_str()) != 0) {
        throw std::runtime_error(mysql_error(connection_));
    }
}

std::string MySqlConnection::escape(const std::string& value) const {
    std::vector<char> buffer(value.size() * 2 + 1);
    const auto size = mysql_real_escape_string(connection_, buffer.data(), value.c_str(), value.size());
    return std::string(buffer.data(), size);
}

}  // namespace fds::repositories::mysql

#endif
