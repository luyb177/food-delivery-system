#pragma once

#include "config/AppConfig.h"

#include <filesystem>

namespace fds::config {

struct Paths {
    std::filesystem::path dataDir;
    std::filesystem::path users;
    std::filesystem::path addresses;
    std::filesystem::path merchants;
    std::filesystem::path dishes;
    std::filesystem::path orders;
};

Paths buildPaths(const AppConfig& config, const std::filesystem::path& projectDir);
void prepareStorage(const Paths& paths);
std::filesystem::path projectDirPath();

}  // namespace fds::config

