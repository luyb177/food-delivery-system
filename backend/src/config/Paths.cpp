#include "config/Paths.h"

#include <fstream>

namespace fds::config {

Paths buildPaths(const AppConfig& config, const std::filesystem::path& projectDir) {
    Paths paths;
    paths.dataDir = config.get("data.directory", "data");
    if (paths.dataDir.is_relative()) {
        paths.dataDir = projectDir / paths.dataDir;
    }
    paths.users = paths.dataDir / config.get("data.users_file", "users.txt");
    paths.addresses = paths.dataDir / config.get("data.addresses_file", "addresses.txt");
    paths.merchants = paths.dataDir / config.get("data.merchants_file", "merchants.txt");
    paths.dishes = paths.dataDir / config.get("data.dishes_file", "dishes.txt");
    paths.orders = paths.dataDir / config.get("data.orders_file", "orders.txt");
    return paths;
}

void prepareStorage(const Paths& paths) {
    std::filesystem::create_directories(paths.dataDir);
    for (const auto& file : {paths.users, paths.addresses, paths.orders}) {
        if (!std::filesystem::exists(file)) {
            std::ofstream out(file);
        }
    }
}

std::filesystem::path projectDirPath() {
#ifdef FOOD_DELIVERY_PROJECT_DIR
    return std::filesystem::path(FOOD_DELIVERY_PROJECT_DIR);
#else
    return std::filesystem::current_path();
#endif
}

}  // namespace fds::config

