#include "repositories/CatalogRepository.h"

#include "utils/StringUtils.h"

#include <fstream>
#include <algorithm>

namespace fds::repositories {

FileCatalogRepository::FileCatalogRepository(std::filesystem::path merchantsFile, std::filesystem::path dishesFile)
    : merchantsFile_(std::move(merchantsFile)), dishesFile_(std::move(dishesFile)) {}

std::vector<domain::Merchant> FileCatalogRepository::findAllMerchants() const {
    std::vector<domain::Merchant> merchants;
    std::ifstream in(merchantsFile_);
    std::string line;
    while (std::getline(in, line)) {
        auto parts = utils::split(line, '|');
        if (parts.size() != 4) {
            continue;
        }
        merchants.push_back({std::stoi(parts[0]), utils::unescapeField(parts[1]), utils::unescapeField(parts[2]),
                             parts[3] == "1"});
    }
    return merchants;
}

std::vector<domain::Dish> FileCatalogRepository::findAllDishes() const {
    std::vector<domain::Dish> dishes;
    std::ifstream in(dishesFile_);
    std::string line;
    while (std::getline(in, line)) {
        auto parts = utils::split(line, '|');
        if (parts.size() != 8) {
            continue;
        }
        dishes.push_back({std::stoi(parts[0]), std::stoi(parts[1]), utils::unescapeField(parts[2]),
                          utils::unescapeField(parts[3]), utils::unescapeField(parts[4]), std::stoi(parts[5]),
                          parts[6] == "1", std::stoi(parts[7])});
    }
    return dishes;
}

void FileCatalogRepository::saveMerchants(const std::vector<domain::Merchant>& merchants) {
    std::ofstream out(merchantsFile_);
    for (const auto& merchant : merchants) {
        out << merchant.id << '|' << utils::escapeField(merchant.name) << '|'
            << utils::escapeField(merchant.description) << '|' << (merchant.open ? 1 : 0) << '\n';
    }
}

void FileCatalogRepository::saveDishes(const std::vector<domain::Dish>& dishes) {
    std::ofstream out(dishesFile_);
    for (const auto& dish : dishes) {
        out << dish.id << '|' << dish.merchantId << '|' << utils::escapeField(dish.category) << '|'
            << utils::escapeField(dish.name) << '|' << utils::escapeField(dish.description) << '|'
            << dish.priceCents << '|' << (dish.available ? 1 : 0) << '|' << dish.sales << '\n';
    }
}

void FileCatalogRepository::removeMerchant(int id) {
    auto merchants = findAllMerchants();
    merchants.erase(std::remove_if(merchants.begin(), merchants.end(), [id](const domain::Merchant& merchant) { return merchant.id == id; }), merchants.end());
    auto dishes = findAllDishes();
    dishes.erase(std::remove_if(dishes.begin(), dishes.end(), [id](const domain::Dish& dish) { return dish.merchantId == id; }), dishes.end());
    saveMerchants(merchants);
    saveDishes(dishes);
}

void FileCatalogRepository::removeDish(int id) {
    auto dishes = findAllDishes();
    dishes.erase(std::remove_if(dishes.begin(), dishes.end(), [id](const domain::Dish& dish) { return dish.id == id; }), dishes.end());
    saveDishes(dishes);
}

void FileCatalogRepository::seedIfEmpty() {
    if (!std::filesystem::exists(merchantsFile_) || std::filesystem::is_empty(merchantsFile_)) {
        std::ofstream out(merchantsFile_);
        out << "1|青禾简餐|米饭套餐、轻食和热汤|1\n";
        out << "2|川味小馆|麻辣川菜和下饭小炒|1\n";
        out << "3|晨光咖啡|咖啡、甜点和早餐|1\n";
    }
    if (!std::filesystem::exists(dishesFile_) || std::filesystem::is_empty(dishesFile_)) {
        std::ofstream out(dishesFile_);
        out << "1|1|套餐|黑椒鸡腿饭|鸡腿肉搭配时蔬和米饭|2590|1|120\n";
        out << "2|1|轻食|牛油果鸡胸沙拉|高蛋白轻食沙拉|3290|1|80\n";
        out << "3|1|汤品|番茄牛肉汤|酸甜番茄汤底|1290|1|64\n";
        out << "4|2|热菜|宫保鸡丁|经典川味小炒|2290|1|210\n";
        out << "5|2|热菜|麻婆豆腐|麻辣鲜香|1690|1|180\n";
        out << "6|2|主食|担担面|香辣肉臊拌面|1590|1|160\n";
        out << "7|3|咖啡|拿铁|中杯热拿铁|2100|1|95\n";
        out << "8|3|早餐|火腿芝士可颂|酥皮可颂夹火腿芝士|2400|1|70\n";
        out << "9|3|甜点|巴斯克蛋糕|焦香芝士蛋糕|2800|1|55\n";
    }
}

}  // namespace fds::repositories
