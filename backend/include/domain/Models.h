#pragma once

#include <string>
#include <vector>

namespace fds::domain {

struct User {
    int id{};
    std::string email;
    std::string passwordHash;
    std::string name;
    std::string role{"customer"};
    int merchantId{};
};

struct Address {
    int id{};
    int userId{};
    std::string receiver;
    std::string phone;
    std::string detail;
};

struct Merchant {
    int id{};
    std::string name;
    std::string description;
    bool open{true};
};

struct Dish {
    int id{};
    int merchantId{};
    std::string category;
    std::string name;
    std::string description;
    int priceCents{};
    bool available{true};
    int sales{};
};

struct CartItem {
    Dish dish;
    int quantity{};
};

enum class OrderStatus {
    PendingPayment,
    Paid,
    Accepted,
    Delivering,
    Completed,
    Cancelled
};

struct OrderItem {
    int dishId{};
    std::string dishName;
    int priceCents{};
    int quantity{};
};

struct Order {
    std::string id;
    int userId{};
    int merchantId{};
    std::string merchantName;
    std::string addressText;
    std::string deliveryTime;
    std::string createdAt;
    OrderStatus status{OrderStatus::PendingPayment};
    std::vector<OrderItem> items;

    [[nodiscard]] int totalCents() const;
};

std::string toCode(OrderStatus status);
std::string toDisplayText(OrderStatus status);
OrderStatus orderStatusFromCode(const std::string& code);

}  // namespace fds::domain
