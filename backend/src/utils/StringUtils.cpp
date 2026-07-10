#include "utils/StringUtils.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iomanip>
#include <regex>
#include <sstream>

namespace fds::utils {

std::string trim(const std::string& value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

std::string lower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return value;
}

std::vector<std::string> split(const std::string& line, char delimiter) {
    std::vector<std::string> parts;
    std::stringstream stream(line);
    std::string part;
    while (std::getline(stream, part, delimiter)) {
        parts.push_back(part);
    }
    if (!line.empty() && line.back() == delimiter) {
        parts.emplace_back();
    }
    return parts;
}

std::string escapeField(const std::string& value) {
    std::ostringstream out;
    for (unsigned char ch : value) {
        if (ch == '%' || ch == '|' || ch == ';' || ch == ',') {
            out << '%' << std::uppercase << std::hex << std::setw(2) << std::setfill('0')
                << static_cast<int>(ch) << std::nouppercase << std::dec;
        } else {
            out << ch;
        }
    }
    return out.str();
}

std::string unescapeField(const std::string& value) {
    std::ostringstream out;
    for (size_t i = 0; i < value.size(); ++i) {
        if (value[i] == '%' && i + 2 < value.size()) {
            const std::string hex = value.substr(i + 1, 2);
            char* end = nullptr;
            const long decoded = std::strtol(hex.c_str(), &end, 16);
            if (end != nullptr && *end == '\0') {
                out << static_cast<char>(decoded);
                i += 2;
                continue;
            }
        }
        out << value[i];
    }
    return out.str();
}

bool isEmail(const std::string& email) {
    static const std::regex pattern(R"(^[A-Za-z0-9._%+\-]+@[A-Za-z0-9.\-]+\.[A-Za-z]{2,}$)");
    return std::regex_match(email, pattern);
}

std::string jsonEscape(const std::string& value) {
    std::ostringstream out;
    for (const unsigned char ch : value) {
        if (ch == '"') {
            out << "\\\"";
        } else if (ch == '\\') {
            out << "\\\\";
        } else if (ch == '\n') {
            out << "\\n";
        } else if (ch == '\r') {
            out << "\\r";
        } else if (ch == '\t') {
            out << "\\t";
        } else {
            out << ch;
        }
    }
    return out.str();
}

std::string jsonValue(const std::string& body, const std::string& key) {
    const std::regex pattern("\"" + key + "\"\\s*:\\s*\"([^\"]*)\"");
    std::smatch match;
    if (std::regex_search(body, match, pattern)) {
        return match[1].str();
    }
    return "";
}

int jsonIntValue(const std::string& body, const std::string& key, int fallback) {
    const std::regex pattern("\"" + key + R"("\s*:\s*(-?\d+))");
    std::smatch match;
    if (std::regex_search(body, match, pattern)) {
        return std::stoi(match[1].str());
    }
    return fallback;
}

bool jsonBoolValue(const std::string& body, const std::string& key, bool fallback) {
    const std::regex pattern("\\\"" + key + "\\\"\\s*:\\s*(true|false)");
    std::smatch match;
    if (std::regex_search(body, match, pattern)) {
        return match[1].str() == "true";
    }
    return fallback;
}

std::string urlDecode(const std::string& value) {
    std::ostringstream out;
    for (size_t i = 0; i < value.size(); ++i) {
        if (value[i] == '+' ) {
            out << ' ';
        } else if (value[i] == '%' && i + 2 < value.size()) {
            const std::string hex = value.substr(i + 1, 2);
            char* end = nullptr;
            const long decoded = std::strtol(hex.c_str(), &end, 16);
            if (end != nullptr && *end == '\0') {
                out << static_cast<char>(decoded);
                i += 2;
            }
        } else {
            out << value[i];
        }
    }
    return out.str();
}

}  // namespace fds::utils
