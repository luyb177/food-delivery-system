#include "repositories/AddressRepository.h"

#include "utils/StringUtils.h"

#include <fstream>

namespace fds::repositories {

FileAddressRepository::FileAddressRepository(std::filesystem::path file) : file_(std::move(file)) {}

std::vector<domain::Address> FileAddressRepository::findAll() const {
    std::vector<domain::Address> addresses;
    std::ifstream in(file_);
    std::string line;
    while (std::getline(in, line)) {
        auto parts = utils::split(line, '|');
        if (parts.size() != 5) {
            continue;
        }
        addresses.push_back({std::stoi(parts[0]), std::stoi(parts[1]), utils::unescapeField(parts[2]),
                             utils::unescapeField(parts[3]), utils::unescapeField(parts[4])});
    }
    return addresses;
}

void FileAddressRepository::saveAll(const std::vector<domain::Address>& addresses) {
    std::ofstream out(file_);
    for (const auto& address : addresses) {
        out << address.id << '|' << address.userId << '|' << utils::escapeField(address.receiver) << '|'
            << utils::escapeField(address.phone) << '|' << utils::escapeField(address.detail) << '\n';
    }
}

}  // namespace fds::repositories

