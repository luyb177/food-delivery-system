#include "services/OrderService.h"

#include "utils/StringUtils.h"
#include "utils/TimeUtils.h"

#include <algorithm>
#include <functional>

namespace fds::services {

OrderService::OrderService(std::shared_ptr<repositories::IOrderRepository> orders,
                           std::shared_ptr<ICatalogService> catalog,
                           std::shared_ptr<IAddressService> addresses,
                           std::shared_ptr<ICartService> cart)
    : orders_(std::move(orders)),
      catalog_(std::move(catalog)),
      addresses_(std::move(addresses)),
      cart_(std::move(cart)) {}

ServiceResult<domain::Order> OrderService::createOrder(int userId, int addressId, const std::string& deliveryTime) {
    // 创建订单时复制菜品名称和单价，形成订单快照，避免后续商品修改影响历史订单。
    const auto cartItems = cart_->getCart(userId);
    if (cartItems.empty()) {
        return ServiceResult<domain::Order>::fail("购物车为空");
    }
    const auto userAddresses = addresses_->listByUser(userId);
    const auto addressIt = std::find_if(userAddresses.begin(), userAddresses.end(), [&](const domain::Address& item) {
        return item.id == addressId;
    });
    if (addressIt == userAddresses.end()) {
        return ServiceResult<domain::Order>::fail("地址不存在");
    }

    const int merchantId = cartItems.front().dish.merchantId;
    const auto merchant = catalog_->findMerchant(merchantId);
    domain::Order order;
    order.id = utils::nowId("OD");
    order.userId = userId;
    order.merchantId = merchantId;
    order.merchantName = merchant ? merchant->name : "未知商家";
    order.addressText = addressIt->receiver + " / " + addressIt->phone + " / " + addressIt->detail;
    order.deliveryTime = utils::trim(deliveryTime).empty() ? "尽快送达" : utils::trim(deliveryTime);
    order.createdAt = utils::nowText();
    for (const auto& item : cartItems) {
        order.items.push_back({item.dish.id, item.dish.name, item.dish.priceCents, item.quantity});
    }

    auto orders = orders_->findAll();
    orders.push_back(order);
    orders_->saveAll(orders);
    cart_->clear(userId);
    return ServiceResult<domain::Order>::ok(order, "订单创建成功");
}

std::vector<domain::Order> OrderService::listByUser(int userId) const {
    std::vector<domain::Order> result;
    for (const auto& order : orders_->findAll()) {
        if (order.userId == userId) {
            result.push_back(order);
        }
    }
    std::sort(result.begin(), result.end(), [](const domain::Order& a, const domain::Order& b) {
        return a.createdAt > b.createdAt;
    });
    return result;
}

ServiceResult<domain::Order> OrderService::pay(int userId, const std::string& orderId, int amountCents, bool simulateFailure) {
    return updateStatus(userId, orderId, [amountCents, simulateFailure](domain::Order& order) {
        if (order.status != domain::OrderStatus::PendingPayment) {
            return ServiceResult<domain::Order>::fail("只有待支付订单可以支付");
        }
        if (amountCents != order.totalCents()) {
            return ServiceResult<domain::Order>::fail("支付金额校验失败");
        }
        if (simulateFailure) {
            return ServiceResult<domain::Order>::fail("模拟支付失败");
        }
        order.status = domain::OrderStatus::Paid;
        return ServiceResult<domain::Order>::ok(order, "支付成功");
    });
}

ServiceResult<domain::Order> OrderService::advance(int userId, const std::string& orderId) {
    return updateStatus(userId, orderId, [](domain::Order& order) {
        if (order.status == domain::OrderStatus::Paid) {
            order.status = domain::OrderStatus::Accepted;
        } else if (order.status == domain::OrderStatus::Accepted) {
            order.status = domain::OrderStatus::Delivering;
        } else if (order.status == domain::OrderStatus::Delivering) {
            order.status = domain::OrderStatus::Completed;
        } else {
            return ServiceResult<domain::Order>::fail("当前状态不能继续推进");
        }
        return ServiceResult<domain::Order>::ok(order, "订单状态已更新");
    });
}

ServiceResult<domain::Order> OrderService::cancel(int userId, const std::string& orderId) {
    return updateStatus(userId, orderId, [](domain::Order& order) {
        if (order.status == domain::OrderStatus::PendingPayment || order.status == domain::OrderStatus::Paid) {
            order.status = domain::OrderStatus::Cancelled;
            return ServiceResult<domain::Order>::ok(order, "订单已取消");
        }
        return ServiceResult<domain::Order>::fail("当前状态不能取消");
    });
}

ServiceResult<domain::Order> OrderService::updateStatus(
    int userId,
    const std::string& orderId,
    const std::function<ServiceResult<domain::Order>(domain::Order&)>& fn) {
    // 所有状态变更都经过用户归属校验，支付、配送推进和取消共用这一条边界。
    auto orders = orders_->findAll();
    for (auto& order : orders) {
        if (order.userId == userId && order.id == orderId) {
            auto result = fn(order);
            if (result.success) {
                orders_->saveAll(orders);
            }
            return result;
        }
    }
    return ServiceResult<domain::Order>::fail("订单不存在");
}

}  // namespace fds::services
