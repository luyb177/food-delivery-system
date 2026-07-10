#include "http/JsonPresenter.h"

#include "utils/StringUtils.h"

#include <sstream>

namespace fds::http {

namespace {

std::string q(const std::string& value) {
    return "\"" + utils::jsonEscape(value) + "\"";
}

}  // namespace

std::string messageJson(bool success, const std::string& message) {
    return "{\"success\":" + std::string(success ? "true" : "false") + ",\"message\":" + q(message) + "}";
}

std::string userJson(const domain::User& user) {
    return "{\"id\":" + std::to_string(user.id) + ",\"email\":" + q(user.email) + ",\"name\":" + q(user.name) +
           ",\"role\":" + q(user.role) + ",\"merchantId\":" + std::to_string(user.merchantId) + "}";
}

std::string addressJson(const domain::Address& address) {
    return "{\"id\":" + std::to_string(address.id) + ",\"userId\":" + std::to_string(address.userId) +
           ",\"receiver\":" + q(address.receiver) + ",\"phone\":" + q(address.phone) + ",\"detail\":" +
           q(address.detail) + "}";
}

std::string addressListJson(const std::vector<domain::Address>& addresses) {
    std::ostringstream out;
    out << "{\"addresses\":[";
    for (size_t i = 0; i < addresses.size(); ++i) {
        if (i > 0) out << ',';
        out << addressJson(addresses[i]);
    }
    out << "]}";
    return out.str();
}

std::string merchantJson(const domain::Merchant& merchant) {
    return "{\"id\":" + std::to_string(merchant.id) + ",\"name\":" + q(merchant.name) + ",\"description\":" +
           q(merchant.description) + ",\"open\":" + (merchant.open ? "true" : "false") + "}";
}

std::string merchantListJson(const std::vector<domain::Merchant>& merchants) {
    std::ostringstream out;
    out << "{\"merchants\":[";
    for (size_t i = 0; i < merchants.size(); ++i) {
        const auto& merchant = merchants[i];
        if (i > 0) out << ',';
        out << merchantJson(merchant);
    }
    out << "]}";
    return out.str();
}

std::string dishJson(const domain::Dish& dish) {
    return "{\"id\":" + std::to_string(dish.id) + ",\"merchantId\":" + std::to_string(dish.merchantId) +
           ",\"category\":" + q(dish.category) + ",\"name\":" + q(dish.name) + ",\"description\":" +
           q(dish.description) + ",\"priceCents\":" + std::to_string(dish.priceCents) + ",\"available\":" +
           (dish.available ? "true" : "false") + ",\"sales\":" + std::to_string(dish.sales) + "}";
}

std::string dishListJson(const std::vector<domain::Dish>& dishes) {
    std::ostringstream out;
    out << "{\"dishes\":[";
    for (size_t i = 0; i < dishes.size(); ++i) {
        if (i > 0) out << ',';
        out << dishJson(dishes[i]);
    }
    out << "]}";
    return out.str();
}

std::string cartJson(const std::vector<domain::CartItem>& items) {
    std::ostringstream out;
    int total = 0;
    out << "{\"items\":[";
    for (size_t i = 0; i < items.size(); ++i) {
        const auto& item = items[i];
        total += item.dish.priceCents * item.quantity;
        if (i > 0) out << ',';
        out << "{\"dish\":" << dishJson(item.dish) << ",\"quantity\":" << item.quantity << ",\"subtotalCents\":"
            << item.dish.priceCents * item.quantity << "}";
    }
    out << "],\"totalCents\":" << total << "}";
    return out.str();
}

std::string orderJson(const domain::Order& order) {
    std::ostringstream out;
    out << "{\"id\":" << q(order.id) << ",\"userId\":" << order.userId << ",\"merchantId\":" << order.merchantId
        << ",\"merchantName\":" << q(order.merchantName) << ",\"addressText\":" << q(order.addressText)
        << ",\"deliveryTime\":" << q(order.deliveryTime) << ",\"createdAt\":" << q(order.createdAt)
        << ",\"status\":" << q(domain::toCode(order.status)) << ",\"statusText\":"
        << q(domain::toDisplayText(order.status)) << ",\"totalCents\":" << order.totalCents() << ",\"items\":[";
    for (size_t i = 0; i < order.items.size(); ++i) {
        const auto& item = order.items[i];
        if (i > 0) out << ',';
        out << "{\"dishId\":" << item.dishId << ",\"dishName\":" << q(item.dishName) << ",\"priceCents\":"
            << item.priceCents << ",\"quantity\":" << item.quantity << "}";
    }
    out << "]}";
    return out.str();
}

std::string orderListJson(const std::vector<domain::Order>& orders) {
    std::ostringstream out;
    out << "{\"orders\":[";
    for (size_t i = 0; i < orders.size(); ++i) {
        if (i > 0) out << ',';
        out << orderJson(orders[i]);
    }
    out << "]}";
    return out.str();
}

}  // namespace fds::http
