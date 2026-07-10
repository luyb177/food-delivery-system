#include "services/CartService.h"

#include <algorithm>

namespace fds::services {

CartService::CartService(std::shared_ptr<ICatalogService> catalog) : catalog_(std::move(catalog)) {}

std::vector<domain::CartItem> CartService::getCart(int userId) const {
    const auto it = carts_.find(userId);
    return it == carts_.end() ? std::vector<domain::CartItem>{} : it->second;
}

ServiceResult<void> CartService::addItem(int userId, int dishId, int quantity) {
    if (quantity <= 0) {
        return ServiceResult<void>::fail("数量必须大于 0");
    }
    auto dish = catalog_->findDish(dishId);
    if (!dish.has_value() || !dish->available) {
        return ServiceResult<void>::fail("菜品不存在或已下架");
    }
    auto& cart = carts_[userId];
    if (!cart.empty() && cart.front().dish.merchantId != dish->merchantId) {
        return ServiceResult<void>::fail("购物车仅支持同一家商家的菜品");
    }
    for (auto& item : cart) {
        if (item.dish.id == dishId) {
            item.quantity += quantity;
            return ServiceResult<void>::ok("购物车已更新");
        }
    }
    cart.push_back({*dish, quantity});
    return ServiceResult<void>::ok("已加入购物车");
}

ServiceResult<void> CartService::updateItem(int userId, int dishId, int quantity) {
    if (quantity <= 0) {
        return ServiceResult<void>::fail("数量必须大于 0");
    }
    auto& cart = carts_[userId];
    for (auto& item : cart) {
        if (item.dish.id == dishId) {
            item.quantity = quantity;
            return ServiceResult<void>::ok("购物车数量已更新");
        }
    }
    return ServiceResult<void>::fail("购物车中不存在该菜品");
}

ServiceResult<void> CartService::removeItem(int userId, int dishId) {
    auto it = carts_.find(userId);
    if (it == carts_.end()) {
        return ServiceResult<void>::fail("购物车为空");
    }
    const auto oldSize = it->second.size();
    it->second.erase(std::remove_if(it->second.begin(), it->second.end(), [&](const domain::CartItem& item) {
        return item.dish.id == dishId;
    }), it->second.end());
    if (it->second.size() == oldSize) {
        return ServiceResult<void>::fail("购物车中不存在该菜品");
    }
    if (it->second.empty()) {
        carts_.erase(it);
    }
    return ServiceResult<void>::ok("菜品已从购物车删除");
}

void CartService::clear(int userId) {
    carts_.erase(userId);
}

}  // namespace fds::services
