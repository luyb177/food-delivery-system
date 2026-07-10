#pragma once

#include "domain/Models.h"
#include "services/CatalogService.h"
#include "services/ServiceResult.h"

#include <memory>
#include <unordered_map>
#include <vector>

namespace fds::services {

class ICartService {
public:
    virtual ~ICartService() = default;
    [[nodiscard]] virtual std::vector<domain::CartItem> getCart(int userId) const = 0;
    virtual ServiceResult<void> addItem(int userId, int dishId, int quantity) = 0;
    virtual ServiceResult<void> updateItem(int userId, int dishId, int quantity) = 0;
    virtual ServiceResult<void> removeItem(int userId, int dishId) = 0;
    virtual void clear(int userId) = 0;
};

class CartService final : public ICartService {
public:
    explicit CartService(std::shared_ptr<ICatalogService> catalog);

    [[nodiscard]] std::vector<domain::CartItem> getCart(int userId) const override;
    ServiceResult<void> addItem(int userId, int dishId, int quantity) override;
    ServiceResult<void> updateItem(int userId, int dishId, int quantity) override;
    ServiceResult<void> removeItem(int userId, int dishId) override;
    void clear(int userId) override;

private:
    std::shared_ptr<ICatalogService> catalog_;
    std::unordered_map<int, std::vector<domain::CartItem>> carts_;
};

}  // namespace fds::services
