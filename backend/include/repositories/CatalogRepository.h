#pragma once

#include "domain/Models.h"

#include <filesystem>
#include <vector>

namespace fds::repositories {

class ICatalogRepository {
public:
    virtual ~ICatalogRepository() = default;
    [[nodiscard]] virtual std::vector<domain::Merchant> findAllMerchants() const = 0;
    [[nodiscard]] virtual std::vector<domain::Dish> findAllDishes() const = 0;
    virtual void saveMerchants(const std::vector<domain::Merchant>& merchants) = 0;
    virtual void saveDishes(const std::vector<domain::Dish>& dishes) = 0;
    virtual void removeMerchant(int id) = 0;
    virtual void removeDish(int id) = 0;
    virtual void seedIfEmpty() = 0;
};

class FileCatalogRepository final : public ICatalogRepository {
public:
    FileCatalogRepository(std::filesystem::path merchantsFile, std::filesystem::path dishesFile);

    [[nodiscard]] std::vector<domain::Merchant> findAllMerchants() const override;
    [[nodiscard]] std::vector<domain::Dish> findAllDishes() const override;
    void saveMerchants(const std::vector<domain::Merchant>& merchants) override;
    void saveDishes(const std::vector<domain::Dish>& dishes) override;
    void removeMerchant(int id) override;
    void removeDish(int id) override;
    void seedIfEmpty() override;

private:
    std::filesystem::path merchantsFile_;
    std::filesystem::path dishesFile_;
};

}  // namespace fds::repositories
