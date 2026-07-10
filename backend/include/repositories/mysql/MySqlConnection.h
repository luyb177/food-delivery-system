#pragma once

#ifdef FDS_ENABLE_MYSQL

#include "config/AppConfig.h"

#include <mysql.h>

#include <memory>
#include <string>

namespace fds::repositories::mysql {

class MySqlConnection {
public:
    explicit MySqlConnection(const config::AppConfig& config);
    ~MySqlConnection();

    MySqlConnection(const MySqlConnection&) = delete;
    MySqlConnection& operator=(const MySqlConnection&) = delete;

    MYSQL* get() const;
    void execute(const std::string& sql) const;
    [[nodiscard]] std::string escape(const std::string& value) const;

private:
    MYSQL* connection_{};
};

using MySqlConnectionPtr = std::shared_ptr<MySqlConnection>;

}  // namespace fds::repositories::mysql

#endif

