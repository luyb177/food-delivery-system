#pragma once

#include <string>
#include <vector>

namespace fds::utils {

std::string trim(const std::string& value);
std::string lower(std::string value);
std::vector<std::string> split(const std::string& line, char delimiter);
std::string escapeField(const std::string& value);
std::string unescapeField(const std::string& value);
bool isEmail(const std::string& email);
std::string jsonEscape(const std::string& value);
std::string jsonValue(const std::string& body, const std::string& key);
int jsonIntValue(const std::string& body, const std::string& key, int fallback);
bool jsonBoolValue(const std::string& body, const std::string& key, bool fallback);
std::string urlDecode(const std::string& value);

}  // namespace fds::utils
