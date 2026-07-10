#include "services/CatalogService.h"

#include "utils/StringUtils.h"

#include <algorithm>

namespace fds::services {

CatalogService::CatalogService(std::shared_ptr<repositories::ICatalogRepository> catalog)
    : catalog_(std::move(catalog)) {}

std::vector<domain::Merchant> CatalogService::listMerchants() const {
    return catalog_->findAllMerchants();
}

std::vector<domain::Dish> CatalogService::listDishes(int merchantId) const {
    std::vector<domain::Dish> result;
    for (const auto& dish : catalog_->findAllDishes()) {
        if (dish.merchantId == merchantId) {
            result.push_back(dish);
        }
    }
    return result;
}

std::vector<domain::Dish> CatalogService::searchDishes(const std::string& keyword, const std::string& category,
                                                       int minPriceCents, int maxPriceCents, const std::string& sort) const {
    std::vector<domain::Dish> result;
    const auto needle = utils::lower(keyword);
    for (const auto& dish : catalog_->findAllDishes()) {
        const auto text = utils::lower(dish.name + " " + dish.category + " " + dish.description);
        if ((needle.empty() || text.find(needle) != std::string::npos) &&
            (category.empty() || dish.category == category) &&
            (minPriceCents <= 0 || dish.priceCents >= minPriceCents) &&
            (maxPriceCents <= 0 || dish.priceCents <= maxPriceCents)) {
            result.push_back(dish);
        }
    }
    if (sort == "price_asc") {
        std::sort(result.begin(), result.end(), [](const auto& left, const auto& right) { return left.priceCents < right.priceCents; });
    } else if (sort == "price_desc") {
        std::sort(result.begin(), result.end(), [](const auto& left, const auto& right) { return left.priceCents > right.priceCents; });
    } else if (sort == "sales_desc") {
        std::sort(result.begin(), result.end(), [](const auto& left, const auto& right) { return left.sales > right.sales; });
    }
    return result;
}

std::optional<domain::Dish> CatalogService::findDish(int dishId) const {
    for (const auto& dish : catalog_->findAllDishes()) {
        if (dish.id == dishId) {
            return dish;
        }
    }
    return std::nullopt;
}

std::optional<domain::Merchant> CatalogService::findMerchant(int merchantId) const {
    for (const auto& merchant : catalog_->findAllMerchants()) {
        if (merchant.id == merchantId) {
            return merchant;
        }
    }
    return std::nullopt;
}

ServiceResult<domain::Merchant> CatalogService::createMerchant(const std::string& name, const std::string& description) {
    const auto trimmedName = utils::trim(name);
    const auto trimmedDescription = utils::trim(description);
    if (trimmedName.empty() || trimmedDescription.empty()) {
        return ServiceResult<domain::Merchant>::fail("商家名称和描述不能为空");
    }
    auto merchants = catalog_->findAllMerchants();
    int id = 1;
    for (const auto& merchant : merchants) id = std::max(id, merchant.id + 1);
    domain::Merchant merchant{id, trimmedName, trimmedDescription, true};
    merchants.push_back(merchant);
    catalog_->saveMerchants(merchants);
    return ServiceResult<domain::Merchant>::ok(merchant, "商家已创建");
}

ServiceResult<domain::Merchant> CatalogService::updateMerchant(int id, const std::string& name,
                                                                const std::string& description, bool open) {
    auto merchants = catalog_->findAllMerchants();
    for (auto& merchant : merchants) {
        if (merchant.id == id) {
            if (utils::trim(name).empty() || utils::trim(description).empty()) {
                return ServiceResult<domain::Merchant>::fail("商家名称和描述不能为空");
            }
            merchant.name = utils::trim(name);
            merchant.description = utils::trim(description);
            merchant.open = open;
            catalog_->saveMerchants(merchants);
            return ServiceResult<domain::Merchant>::ok(merchant, "商家已修改");
        }
    }
    return ServiceResult<domain::Merchant>::fail("商家不存在");
}

ServiceResult<void> CatalogService::removeMerchant(int id) {
    auto merchants = catalog_->findAllMerchants();
    const auto oldSize = merchants.size();
    merchants.erase(std::remove_if(merchants.begin(), merchants.end(), [&](const domain::Merchant& merchant) {
        return merchant.id == id;
    }), merchants.end());
    if (merchants.size() == oldSize) return ServiceResult<void>::fail("商家不存在");
    catalog_->removeMerchant(id);
    return ServiceResult<void>::ok("商家已删除");
}

ServiceResult<domain::Dish> CatalogService::createDish(int merchantId, const std::string& category,
                                                        const std::string& name, const std::string& description,
                                                        int priceCents) {
    if (!findMerchant(merchantId).has_value()) return ServiceResult<domain::Dish>::fail("商家不存在");
    if (utils::trim(category).empty() || utils::trim(name).empty() || utils::trim(description).empty() || priceCents <= 0) {
        return ServiceResult<domain::Dish>::fail("菜品信息无效");
    }
    auto dishes = catalog_->findAllDishes();
    int id = 1;
    for (const auto& dish : dishes) id = std::max(id, dish.id + 1);
    domain::Dish dish{id, merchantId, utils::trim(category), utils::trim(name), utils::trim(description), priceCents, true, 0};
    dishes.push_back(dish);
    catalog_->saveDishes(dishes);
    return ServiceResult<domain::Dish>::ok(dish, "菜品已创建");
}

ServiceResult<domain::Dish> CatalogService::updateDish(int id, const std::string& category, const std::string& name,
                                                       const std::string& description, int priceCents, bool available) {
    auto dishes = catalog_->findAllDishes();
    for (auto& dish : dishes) {
        if (dish.id == id) {
            if (utils::trim(category).empty() || utils::trim(name).empty() || utils::trim(description).empty() || priceCents <= 0) {
                return ServiceResult<domain::Dish>::fail("菜品信息无效");
            }
            dish.category = utils::trim(category);
            dish.name = utils::trim(name);
            dish.description = utils::trim(description);
            dish.priceCents = priceCents;
            dish.available = available;
            catalog_->saveDishes(dishes);
            return ServiceResult<domain::Dish>::ok(dish, "菜品已修改");
        }
    }
    return ServiceResult<domain::Dish>::fail("菜品不存在");
}

ServiceResult<void> CatalogService::removeDish(int id) {
    if (!findDish(id).has_value()) return ServiceResult<void>::fail("菜品不存在");
    catalog_->removeDish(id);
    return ServiceResult<void>::ok("菜品已删除");
}

}  // namespace fds::services
