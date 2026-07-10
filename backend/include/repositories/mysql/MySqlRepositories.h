#pragma once

#ifdef FDS_ENABLE_MYSQL

#include "repositories/AddressRepository.h"
#include "repositories/CatalogRepository.h"
#include "repositories/OrderRepository.h"
#include "repositories/UserRepository.h"
#include "repositories/mysql/MySqlConnection.h"

namespace fds::repositories::mysql {

class MySqlUserRepository final : public IUserRepository {
public:
    explicit MySqlUserRepository(MySqlConnectionPtr connection);
    std::vector<domain::User> findAll() const override;
    void saveAll(const std::vector<domain::User>& users) override;

private:
    MySqlConnectionPtr connection_;
};

class MySqlAddressRepository final : public IAddressRepository {
public:
    explicit MySqlAddressRepository(MySqlConnectionPtr connection);
    std::vector<domain::Address> findAll() const override;
    void saveAll(const std::vector<domain::Address>& addresses) override;

private:
    MySqlConnectionPtr connection_;
};

class MySqlCatalogRepository final : public ICatalogRepository {
public:
    explicit MySqlCatalogRepository(MySqlConnectionPtr connection);
    std::vector<domain::Merchant> findAllMerchants() const override;
    std::vector<domain::Dish> findAllDishes() const override;
    void saveMerchants(const std::vector<domain::Merchant>& merchants) override;
    void saveDishes(const std::vector<domain::Dish>& dishes) override;
    void removeMerchant(int id) override;
    void removeDish(int id) override;
    void seedIfEmpty() override;

private:
    MySqlConnectionPtr connection_;
};

class MySqlOrderRepository final : public IOrderRepository {
public:
    explicit MySqlOrderRepository(MySqlConnectionPtr connection);
    std::vector<domain::Order> findAll() const override;
    void saveAll(const std::vector<domain::Order>& orders) override;

private:
    MySqlConnectionPtr connection_;
};

}  // namespace fds::repositories::mysql

#endif
