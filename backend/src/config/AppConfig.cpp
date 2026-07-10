#include "config/AppConfig.h"

#include "utils/StringUtils.h"

#include <fstream>

namespace fds::config {

bool AppConfig::load(const std::filesystem::path& path) {
    if (!std::filesystem::exists(path)) {
        return false;
    }
    std::ifstream in(path);
    std::string section;
    std::string line;
    while (std::getline(in, line)) {
        const auto hash = line.find('#');
        if (hash != std::string::npos) {
            line = line.substr(0, hash);
        }
        if (utils::trim(line).empty()) {
            continue;
        }
        const size_t indent = line.find_first_not_of(' ');
        const std::string text = utils::trim(line);
        const auto colon = text.find(':');
        if (colon == std::string::npos) {
            continue;
        }
        std::string key = utils::trim(text.substr(0, colon));
        std::string value = utils::trim(text.substr(colon + 1));
        if (indent == 0 && value.empty()) {
            section = key;
            continue;
        }
        if (!section.empty()) {
            key = section + "." + key;
        }
        values_[key] = stripQuotes(value);
    }
    return true;
}

std::string AppConfig::get(const std::string& key, const std::string& fallback) const {
    const auto it = values_.find(key);
    return it == values_.end() ? fallback : it->second;
}

int AppConfig::getInt(const std::string& key, int fallback) const {
    const auto value = get(key, "");
    if (value.empty()) {
        return fallback;
    }
    return std::stoi(value);
}

std::string AppConfig::stripQuotes(const std::string& value) {
    if (value.size() >= 2 && ((value.front() == '"' && value.back() == '"') ||
                              (value.front() == '\'' && value.back() == '\''))) {
        return value.substr(1, value.size() - 2);
    }
    return value;
}

}  // namespace fds::config

