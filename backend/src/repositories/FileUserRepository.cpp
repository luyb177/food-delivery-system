#include "repositories/UserRepository.h"

#include "utils/StringUtils.h"

#include <fstream>

namespace fds::repositories {

FileUserRepository::FileUserRepository(std::filesystem::path file) : file_(std::move(file)) {}

std::vector<domain::User> FileUserRepository::findAll() const {
    std::vector<domain::User> users;
    std::ifstream in(file_);
    std::string line;
    while (std::getline(in, line)) {
        auto parts = utils::split(line, '|');
        if (parts.size() < 4 || parts.size() > 6) {
            continue;
        }
        const auto role = parts.size() >= 5 ? parts[4] : "customer";
        const auto merchantId = parts.size() >= 6 ? std::stoi(parts[5]) : 0;
        users.push_back({std::stoi(parts[0]), utils::unescapeField(parts[1]), parts[2],
                         utils::unescapeField(parts[3]), role, merchantId});
    }
    return users;
}

void FileUserRepository::saveAll(const std::vector<domain::User>& users) {
    std::ofstream out(file_);
    for (const auto& user : users) {
        out << user.id << '|' << utils::escapeField(user.email) << '|' << user.passwordHash << '|'
            << utils::escapeField(user.name) << '|' << user.role << '|' << user.merchantId << '\n';
    }
}

}  // namespace fds::repositories
