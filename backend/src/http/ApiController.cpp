#include "http/ApiController.h"

#include "http/JsonPresenter.h"
#include "utils/StringUtils.h"

namespace fds::http {

namespace {

int queryInt(const HttpRequest& request, const std::string& key) {
    const auto value = request.queryParam(key);
    return value.empty() ? 0 : std::stoi(value);
}

int currentUserId(const HttpRequest& request) {
    return request.authenticatedUserId.value_or(0);
}

std::optional<domain::User> currentUser(const HttpRequest& request, const std::shared_ptr<services::IAuthService>& auth) {
    return auth->findUser(currentUserId(request));
}

HttpResponse serviceError(const std::string& message, int status = 400) {
    return HttpResponse::json(status, messageJson(false, message));
}

}  // namespace

ApiController::ApiController(std::shared_ptr<services::IAuthService> auth,
                             std::shared_ptr<services::IAddressService> addresses,
                             std::shared_ptr<services::ICatalogService> catalog,
                             std::shared_ptr<services::ICartService> cart,
                             std::shared_ptr<services::IOrderService> orders,
                             std::shared_ptr<services::ITokenService> tokens)
    : auth_(std::move(auth)),
      addresses_(std::move(addresses)),
      catalog_(std::move(catalog)),
      cart_(std::move(cart)),
      orders_(std::move(orders)),
      tokens_(std::move(tokens)) {}

void ApiController::registerRoutes(Router& router) const {
    router.add("GET", "/health", [](const HttpRequest&) {
        return HttpResponse::json(200, "{\"status\":\"ok\"}");
    });
    router.add("POST", "/auth/code", [this](const HttpRequest& request) { return sendVerificationCode(request); });
    router.add("POST", "/auth/register", [this](const HttpRequest& request) { return registerUser(request); });
    router.add("POST", "/auth/login", [this](const HttpRequest& request) { return login(request); });
    router.add("PUT", "/users/profile", [this](const HttpRequest& request) { return updateProfile(request); }, true);
    router.add("GET", "/merchants", [this](const HttpRequest& request) { return listMerchants(request); });
    router.add("GET", "/dishes", [this](const HttpRequest& request) { return listDishes(request); });
    router.add("GET", "/dishes/search", [this](const HttpRequest& request) { return searchDishes(request); });
    router.add("POST", "/admin/merchants", [this](const HttpRequest& request) { return createMerchant(request); }, true, "admin");
    router.add("PUT", "/admin/merchants", [this](const HttpRequest& request) { return updateMerchant(request); }, true, "admin");
    router.add("DELETE", "/admin/merchants", [this](const HttpRequest& request) { return removeMerchant(request); }, true, "admin");
    router.add("POST", "/admin/dishes", [this](const HttpRequest& request) { return createDish(request); }, true, "merchant");
    router.add("PUT", "/admin/dishes", [this](const HttpRequest& request) { return updateDish(request); }, true, "merchant");
    router.add("DELETE", "/admin/dishes", [this](const HttpRequest& request) { return removeDish(request); }, true, "merchant");
    router.add("GET", "/addresses", [this](const HttpRequest& request) { return listAddresses(request); }, true);
    router.add("POST", "/addresses", [this](const HttpRequest& request) { return addAddress(request); }, true);
    router.add("PUT", "/addresses", [this](const HttpRequest& request) { return updateAddress(request); }, true);
    router.add("DELETE", "/addresses", [this](const HttpRequest& request) { return removeAddress(request); }, true);
    router.add("GET", "/cart", [this](const HttpRequest& request) { return getCart(request); }, true);
    router.add("POST", "/cart/items", [this](const HttpRequest& request) { return addCartItem(request); }, true);
    router.add("PUT", "/cart/items", [this](const HttpRequest& request) { return updateCartItem(request); }, true);
    router.add("DELETE", "/cart/items", [this](const HttpRequest& request) { return removeCartItem(request); }, true);
    router.add("DELETE", "/cart", [this](const HttpRequest& request) { return clearCart(request); }, true);
    router.add("POST", "/orders", [this](const HttpRequest& request) { return createOrder(request); }, true);
    router.add("GET", "/orders", [this](const HttpRequest& request) { return listOrders(request); }, true);
    router.add("POST", "/orders/pay", [this](const HttpRequest& request) { return payOrder(request); }, true);
    router.add("POST", "/orders/advance", [this](const HttpRequest& request) { return advanceOrder(request); }, true);
    router.add("POST", "/orders/cancel", [this](const HttpRequest& request) { return cancelOrder(request); }, true);
}

HttpResponse ApiController::sendVerificationCode(const HttpRequest& request) const {
    const auto result = auth_->sendVerificationCode(utils::jsonValue(request.body, "email"));
    if (!result.success) {
        return serviceError(result.message);
    }
    return HttpResponse::json(200, messageJson(true, result.message));
}

HttpResponse ApiController::registerUser(const HttpRequest& request) const {
    const auto email = utils::jsonValue(request.body, "email");
    const auto password = utils::jsonValue(request.body, "password");
    const auto name = utils::jsonValue(request.body, "name");
    const auto code = utils::jsonValue(request.body, "code");
    const auto result = auth_->registerUser(email, password, name, code);
    if (!result.success) {
        return serviceError(result.message, 409);
    }
    return HttpResponse::json(201, "{\"success\":true,\"message\":\"" + utils::jsonEscape(result.message) +
                                      "\",\"user\":" + userJson(*result.data) + ",\"token\":\"" +
                                      tokens_->generate(result.data->id, result.data->role) + "\"}");
}

HttpResponse ApiController::login(const HttpRequest& request) const {
    const auto result = auth_->login(utils::jsonValue(request.body, "email"), utils::jsonValue(request.body, "password"));
    if (!result.success) {
        return serviceError(result.message);
    }
    return HttpResponse::json(200, "{\"success\":true,\"message\":\"" + utils::jsonEscape(result.message) +
                                      "\",\"user\":" + userJson(*result.data) + ",\"token\":\"" +
                                      tokens_->generate(result.data->id, result.data->role) + "\"}");
}

HttpResponse ApiController::updateProfile(const HttpRequest& request) const {
    const auto result = auth_->updateProfile(currentUserId(request), utils::jsonValue(request.body, "name"));
    if (!result.success) return serviceError(result.message, 404);
    return HttpResponse::json(200, "{\"success\":true,\"message\":\"" + utils::jsonEscape(result.message) +
                                      "\",\"user\":" + userJson(*result.data) + "}");
}

HttpResponse ApiController::listMerchants(const HttpRequest&) const {
    return HttpResponse::json(200, merchantListJson(catalog_->listMerchants()));
}

HttpResponse ApiController::listDishes(const HttpRequest& request) const {
    return HttpResponse::json(200, dishListJson(catalog_->listDishes(queryInt(request, "merchantId"))));
}

HttpResponse ApiController::searchDishes(const HttpRequest& request) const {
    const auto parseQueryInt = [&](const std::string& key) {
        const auto value = request.queryParam(key);
        return value.empty() ? 0 : std::stoi(value);
    };
    return HttpResponse::json(200, dishListJson(catalog_->searchDishes(
        request.queryParam("q"), request.queryParam("category"), parseQueryInt("minPriceCents"),
        parseQueryInt("maxPriceCents"), request.queryParam("sort"))));
}

HttpResponse ApiController::createMerchant(const HttpRequest& request) const {
    const auto result = catalog_->createMerchant(utils::jsonValue(request.body, "name"), utils::jsonValue(request.body, "description"));
    if (!result.success) return serviceError(result.message);
    return HttpResponse::json(201, "{\"success\":true,\"merchant\":" + merchantJson(*result.data) + "}");
}

HttpResponse ApiController::updateMerchant(const HttpRequest& request) const {
    const auto result = catalog_->updateMerchant(utils::jsonIntValue(request.body, "id", 0), utils::jsonValue(request.body, "name"),
                                                  utils::jsonValue(request.body, "description"), utils::jsonBoolValue(request.body, "open", true));
    if (!result.success) return serviceError(result.message);
    return HttpResponse::json(200, "{\"success\":true,\"merchant\":" + merchantJson(*result.data) + "}");
}

HttpResponse ApiController::removeMerchant(const HttpRequest& request) const {
    const auto result = catalog_->removeMerchant(utils::jsonIntValue(request.body, "id", 0));
    if (!result.success) return serviceError(result.message, 404);
    return HttpResponse::json(200, messageJson(true, result.message));
}

HttpResponse ApiController::createDish(const HttpRequest& request) const {
    int merchantId = utils::jsonIntValue(request.body, "merchantId", 0);
    const auto user = currentUser(request, auth_);
    if (user.has_value() && user->role == "merchant") merchantId = user->merchantId;
    if (merchantId <= 0) return serviceError("商家账号尚未绑定店铺", 403);
    const auto result = catalog_->createDish(merchantId, utils::jsonValue(request.body, "category"),
                                             utils::jsonValue(request.body, "name"), utils::jsonValue(request.body, "description"),
                                             utils::jsonIntValue(request.body, "priceCents", 0));
    if (!result.success) return serviceError(result.message);
    return HttpResponse::json(201, "{\"success\":true,\"dish\":" + dishJson(*result.data) + "}");
}

HttpResponse ApiController::updateDish(const HttpRequest& request) const {
    const auto dish = catalog_->findDish(utils::jsonIntValue(request.body, "id", 0));
    const auto user = currentUser(request, auth_);
    if (!dish.has_value()) return serviceError("菜品不存在", 404);
    if (user.has_value() && user->role == "merchant" && dish->merchantId != user->merchantId) {
        return serviceError("不能管理其他商家的商品", 403);
    }
    const auto result = catalog_->updateDish(utils::jsonIntValue(request.body, "id", 0), utils::jsonValue(request.body, "category"),
                                              utils::jsonValue(request.body, "name"), utils::jsonValue(request.body, "description"),
                                              utils::jsonIntValue(request.body, "priceCents", 0), utils::jsonBoolValue(request.body, "available", true));
    if (!result.success) return serviceError(result.message);
    return HttpResponse::json(200, "{\"success\":true,\"dish\":" + dishJson(*result.data) + "}");
}

HttpResponse ApiController::removeDish(const HttpRequest& request) const {
    const auto dish = catalog_->findDish(utils::jsonIntValue(request.body, "id", 0));
    const auto user = currentUser(request, auth_);
    if (!dish.has_value()) return serviceError("菜品不存在", 404);
    if (user.has_value() && user->role == "merchant" && dish->merchantId != user->merchantId) {
        return serviceError("不能管理其他商家的商品", 403);
    }
    const auto result = catalog_->removeDish(utils::jsonIntValue(request.body, "id", 0));
    if (!result.success) return serviceError(result.message, 404);
    return HttpResponse::json(200, messageJson(true, result.message));
}

HttpResponse ApiController::listAddresses(const HttpRequest& request) const {
    return HttpResponse::json(200, addressListJson(addresses_->listByUser(currentUserId(request))));
}

HttpResponse ApiController::addAddress(const HttpRequest& request) const {
    const auto result = addresses_->add(currentUserId(request),
                                        utils::jsonValue(request.body, "receiver"),
                                        utils::jsonValue(request.body, "phone"),
                                        utils::jsonValue(request.body, "detail"));
    if (!result.success) {
        return serviceError(result.message);
    }
    return HttpResponse::json(201, "{\"success\":true,\"address\":" + addressJson(*result.data) + "}");
}

HttpResponse ApiController::updateAddress(const HttpRequest& request) const {
    const auto result = addresses_->update(currentUserId(request), utils::jsonIntValue(request.body, "id", 0),
                                           utils::jsonValue(request.body, "receiver"), utils::jsonValue(request.body, "phone"),
                                           utils::jsonValue(request.body, "detail"));
    if (!result.success) return serviceError(result.message, 404);
    return HttpResponse::json(200, "{\"success\":true,\"address\":" + addressJson(*result.data) + "}");
}

HttpResponse ApiController::removeAddress(const HttpRequest& request) const {
    const auto result = addresses_->remove(currentUserId(request), utils::jsonIntValue(request.body, "id", 0));
    if (!result.success) return serviceError(result.message, 404);
    return HttpResponse::json(200, messageJson(true, result.message));
}

HttpResponse ApiController::getCart(const HttpRequest& request) const {
    return HttpResponse::json(200, cartJson(cart_->getCart(currentUserId(request))));
}

HttpResponse ApiController::addCartItem(const HttpRequest& request) const {
    const auto result = cart_->addItem(currentUserId(request),
                                       utils::jsonIntValue(request.body, "dishId", 0),
                                       utils::jsonIntValue(request.body, "quantity", 1));
    if (!result.success) {
        return serviceError(result.message);
    }
    return HttpResponse::json(200, messageJson(true, result.message));
}

HttpResponse ApiController::updateCartItem(const HttpRequest& request) const {
    const auto result = cart_->updateItem(currentUserId(request), utils::jsonIntValue(request.body, "dishId", 0),
                                          utils::jsonIntValue(request.body, "quantity", 0));
    if (!result.success) return serviceError(result.message);
    return HttpResponse::json(200, messageJson(true, result.message));
}

HttpResponse ApiController::removeCartItem(const HttpRequest& request) const {
    const auto result = cart_->removeItem(currentUserId(request), utils::jsonIntValue(request.body, "dishId", 0));
    if (!result.success) return serviceError(result.message, 404);
    return HttpResponse::json(200, messageJson(true, result.message));
}

HttpResponse ApiController::clearCart(const HttpRequest& request) const {
    cart_->clear(currentUserId(request));
    return HttpResponse::json(200, messageJson(true, "购物车已清空"));
}

HttpResponse ApiController::createOrder(const HttpRequest& request) const {
    const auto result = orders_->createOrder(currentUserId(request),
                                             utils::jsonIntValue(request.body, "addressId", 0),
                                             utils::jsonValue(request.body, "deliveryTime"));
    if (!result.success) {
        return serviceError(result.message);
    }
    return HttpResponse::json(201, "{\"success\":true,\"message\":\"" + utils::jsonEscape(result.message) +
                                      "\",\"order\":" + orderJson(*result.data) + "}");
}

HttpResponse ApiController::listOrders(const HttpRequest& request) const {
    return HttpResponse::json(200, orderListJson(orders_->listByUser(currentUserId(request))));
}

HttpResponse ApiController::payOrder(const HttpRequest& request) const {
    const auto result = orders_->pay(currentUserId(request), utils::jsonValue(request.body, "orderId"),
                                     utils::jsonIntValue(request.body, "amountCents", -1),
                                     utils::jsonBoolValue(request.body, "simulateFailure", false));
    if (!result.success) {
        return serviceError(result.message);
    }
    return HttpResponse::json(200, "{\"success\":true,\"order\":" + orderJson(*result.data) + "}");
}

HttpResponse ApiController::advanceOrder(const HttpRequest& request) const {
    const auto result = orders_->advance(currentUserId(request),
                                         utils::jsonValue(request.body, "orderId"));
    if (!result.success) {
        return serviceError(result.message);
    }
    return HttpResponse::json(200, "{\"success\":true,\"order\":" + orderJson(*result.data) + "}");
}

HttpResponse ApiController::cancelOrder(const HttpRequest& request) const {
    const auto result = orders_->cancel(currentUserId(request),
                                        utils::jsonValue(request.body, "orderId"));
    if (!result.success) {
        return serviceError(result.message);
    }
    return HttpResponse::json(200, "{\"success\":true,\"order\":" + orderJson(*result.data) + "}");
}

}  // namespace fds::http
