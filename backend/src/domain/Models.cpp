#include "domain/Models.h"

namespace fds::domain {

int Order::totalCents() const {
    int total = 0;
    for (const auto& item : items) {
        total += item.priceCents * item.quantity;
    }
    return total;
}

std::string toCode(OrderStatus status) {
    switch (status) {
        case OrderStatus::PendingPayment:
            return "PendingPayment";
        case OrderStatus::Paid:
            return "Paid";
        case OrderStatus::Accepted:
            return "Accepted";
        case OrderStatus::Delivering:
            return "Delivering";
        case OrderStatus::Completed:
            return "Completed";
        case OrderStatus::Cancelled:
            return "Cancelled";
    }
    return "PendingPayment";
}

std::string toDisplayText(OrderStatus status) {
    switch (status) {
        case OrderStatus::PendingPayment:
            return "待支付";
        case OrderStatus::Paid:
            return "已支付/待接单";
        case OrderStatus::Accepted:
            return "商家已接单";
        case OrderStatus::Delivering:
            return "配送中";
        case OrderStatus::Completed:
            return "已完成";
        case OrderStatus::Cancelled:
            return "已取消";
    }
    return "未知";
}

OrderStatus orderStatusFromCode(const std::string& code) {
    if (code == "Paid") return OrderStatus::Paid;
    if (code == "Accepted") return OrderStatus::Accepted;
    if (code == "Delivering") return OrderStatus::Delivering;
    if (code == "Completed") return OrderStatus::Completed;
    if (code == "Cancelled") return OrderStatus::Cancelled;
    return OrderStatus::PendingPayment;
}

}  // namespace fds::domain

