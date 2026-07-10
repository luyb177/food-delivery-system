#pragma once

#include "domain/Models.h"
#include "repositories/OrderRepository.h"
#include "services/AddressService.h"
#include "services/CartService.h"
#include "services/CatalogService.h"
#include "services/ServiceResult.h"

#include <functional>
#include <memory>
#include <vector>

namespace fds::services {

class IOrderService {
public:
    virtual ~IOrderService() = default;
    virtual ServiceResult<domain::Order> createOrder(int userId, int addressId, const std::string& deliveryTime) = 0;
    [[nodiscard]] virtual std::vector<domain::Order> listByUser(int userId) const = 0;
    virtual ServiceResult<domain::Order> pay(int userId, const std::string& orderId, int amountCents, bool simulateFailure) = 0;
    virtual ServiceResult<domain::Order> advance(int userId, const std::string& orderId) = 0;
    virtual ServiceResult<domain::Order> cancel(int userId, const std::string& orderId) = 0;
};

class OrderService final : public IOrderService {
public:
    OrderService(std::shared_ptr<repositories::IOrderRepository> orders,
                 std::shared_ptr<ICatalogService> catalog,
                 std::shared_ptr<IAddressService> addresses,
                 std::shared_ptr<ICartService> cart);

    ServiceResult<domain::Order> createOrder(int userId, int addressId, const std::string& deliveryTime) override;
    [[nodiscard]] std::vector<domain::Order> listByUser(int userId) const override;
    ServiceResult<domain::Order> pay(int userId, const std::string& orderId, int amountCents, bool simulateFailure) override;
    ServiceResult<domain::Order> advance(int userId, const std::string& orderId) override;
    ServiceResult<domain::Order> cancel(int userId, const std::string& orderId) override;

private:
    ServiceResult<domain::Order> updateStatus(int userId,
                                              const std::string& orderId,
                                              const std::function<ServiceResult<domain::Order>(domain::Order&)>& fn);

    std::shared_ptr<repositories::IOrderRepository> orders_;
    std::shared_ptr<ICatalogService> catalog_;
    std::shared_ptr<IAddressService> addresses_;
    std::shared_ptr<ICartService> cart_;
};

}  // namespace fds::services
