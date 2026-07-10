#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>

namespace fds::config {

class AppConfig {
public:
    bool load(const std::filesystem::path& path);
    [[nodiscard]] std::string get(const std::string& key, const std::string& fallback) const;
    [[nodiscard]] int getInt(const std::string& key, int fallback) const;

private:
    static std::string stripQuotes(const std::string& value);

    std::unordered_map<std::string, std::string> values_;
};

}  // namespace fds::config

