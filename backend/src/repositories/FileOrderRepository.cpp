#include "repositories/OrderRepository.h"

#include "utils/StringUtils.h"

#include <fstream>

namespace fds::repositories {

FileOrderRepository::FileOrderRepository(std::filesystem::path file) : file_(std::move(file)) {}

std::vector<domain::Order> FileOrderRepository::findAll() const {
    std::vector<domain::Order> orders;
    std::ifstream in(file_);
    std::string line;
    while (std::getline(in, line)) {
        auto parts = utils::split(line, '|');
        if (parts.size() != 9) {
            continue;
        }
        domain::Order order;
        order.id = parts[0];
        order.userId = std::stoi(parts[1]);
        order.merchantId = std::stoi(parts[2]);
        order.merchantName = utils::unescapeField(parts[3]);
        order.addressText = utils::unescapeField(parts[4]);
        order.deliveryTime = utils::unescapeField(parts[5]);
        order.createdAt = utils::unescapeField(parts[6]);
        order.status = domain::orderStatusFromCode(parts[7]);
        for (const auto& encodedItem : utils::split(parts[8], ';')) {
            if (encodedItem.empty()) {
                continue;
            }
            auto itemParts = utils::split(encodedItem, ',');
            if (itemParts.size() != 4) {
                continue;
            }
            order.items.push_back({std::stoi(itemParts[0]), utils::unescapeField(itemParts[1]),
                                   std::stoi(itemParts[2]), std::stoi(itemParts[3])});
        }
        orders.push_back(order);
    }
    return orders;
}

void FileOrderRepository::saveAll(const std::vector<domain::Order>& orders) {
    std::ofstream out(file_);
    for (const auto& order : orders) {
        out << order.id << '|' << order.userId << '|' << order.merchantId << '|'
            << utils::escapeField(order.merchantName) << '|' << utils::escapeField(order.addressText) << '|'
            << utils::escapeField(order.deliveryTime) << '|' << utils::escapeField(order.createdAt) << '|'
            << domain::toCode(order.status) << '|';
        for (size_t i = 0; i < order.items.size(); ++i) {
            const auto& item = order.items[i];
            if (i > 0) {
                out << ';';
            }
            out << item.dishId << ',' << utils::escapeField(item.dishName) << ',' << item.priceCents << ','
                << item.quantity;
        }
        out << '\n';
    }
}

}  // namespace fds::repositories

