#pragma once

#include "domain/Models.h"
#include "repositories/CatalogRepository.h"
#include "services/ServiceResult.h"

#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace fds::services {

class ICatalogService {
public:
    virtual ~ICatalogService() = default;
    [[nodiscard]] virtual std::vector<domain::Merchant> listMerchants() const = 0;
    [[nodiscard]] virtual std::vector<domain::Dish> listDishes(int merchantId) const = 0;
    [[nodiscard]] virtual std::vector<domain::Dish> searchDishes(const std::string& keyword,
                                                                 const std::string& category = "",
                                                                 int minPriceCents = 0,
                                                                 int maxPriceCents = 0,
                                                                 const std::string& sort = "") const = 0;
    [[nodiscard]] virtual std::optional<domain::Dish> findDish(int dishId) const = 0;
    [[nodiscard]] virtual std::optional<domain::Merchant> findMerchant(int merchantId) const = 0;
    virtual ServiceResult<domain::Merchant> createMerchant(const std::string& name, const std::string& description) = 0;
    virtual ServiceResult<domain::Merchant> updateMerchant(int id, const std::string& name, const std::string& description, bool open) = 0;
    virtual ServiceResult<void> removeMerchant(int id) = 0;
    virtual ServiceResult<domain::Dish> createDish(int merchantId, const std::string& category, const std::string& name,
                                                   const std::string& description, int priceCents) = 0;
    virtual ServiceResult<domain::Dish> updateDish(int id, const std::string& category, const std::string& name,
                                                   const std::string& description, int priceCents, bool available) = 0;
    virtual ServiceResult<void> removeDish(int id) = 0;
};

class CatalogService final : public ICatalogService {
public:
    explicit CatalogService(std::shared_ptr<repositories::ICatalogRepository> catalog);

    [[nodiscard]] std::vector<domain::Merchant> listMerchants() const override;
    [[nodiscard]] std::vector<domain::Dish> listDishes(int merchantId) const override;
    [[nodiscard]] std::vector<domain::Dish> searchDishes(const std::string& keyword,
                                                         const std::string& category = "",
                                                         int minPriceCents = 0,
                                                         int maxPriceCents = 0,
                                                         const std::string& sort = "") const override;
    [[nodiscard]] std::optional<domain::Dish> findDish(int dishId) const override;
    [[nodiscard]] std::optional<domain::Merchant> findMerchant(int merchantId) const override;
    ServiceResult<domain::Merchant> createMerchant(const std::string& name, const std::string& description) override;
    ServiceResult<domain::Merchant> updateMerchant(int id, const std::string& name, const std::string& description, bool open) override;
    ServiceResult<void> removeMerchant(int id) override;
    ServiceResult<domain::Dish> createDish(int merchantId, const std::string& category, const std::string& name,
                                           const std::string& description, int priceCents) override;
    ServiceResult<domain::Dish> updateDish(int id, const std::string& category, const std::string& name,
                                           const std::string& description, int priceCents, bool available) override;
    ServiceResult<void> removeDish(int id) override;

private:
    std::shared_ptr<repositories::ICatalogRepository> catalog_;
};

}  // namespace fds::services
