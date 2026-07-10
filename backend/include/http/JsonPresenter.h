#pragma once

#include "domain/Models.h"

#include <string>
#include <vector>

namespace fds::http {

std::string messageJson(bool success, const std::string& message);
std::string userJson(const domain::User& user);
std::string addressJson(const domain::Address& address);
std::string addressListJson(const std::vector<domain::Address>& addresses);
std::string merchantJson(const domain::Merchant& merchant);
std::string merchantListJson(const std::vector<domain::Merchant>& merchants);
std::string dishJson(const domain::Dish& dish);
std::string dishListJson(const std::vector<domain::Dish>& dishes);
std::string cartJson(const std::vector<domain::CartItem>& items);
std::string orderJson(const domain::Order& order);
std::string orderListJson(const std::vector<domain::Order>& orders);

}  // namespace fds::http
