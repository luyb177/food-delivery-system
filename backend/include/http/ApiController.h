#pragma once

#include "http/Router.h"
#include "services/AddressService.h"
#include "services/AuthService.h"
#include "services/CartService.h"
#include "services/CatalogService.h"
#include "services/OrderService.h"
#include "services/TokenService.h"

#include <memory>

namespace fds::http {

class ApiController {
public:
    ApiController(std::shared_ptr<services::IAuthService> auth,
                  std::shared_ptr<services::IAddressService> addresses,
                  std::shared_ptr<services::ICatalogService> catalog,
                  std::shared_ptr<services::ICartService> cart,
                  std::shared_ptr<services::IOrderService> orders,
                  std::shared_ptr<services::ITokenService> tokens);

    void registerRoutes(Router& router) const;

private:
    HttpResponse sendVerificationCode(const HttpRequest& request) const;
    HttpResponse registerUser(const HttpRequest& request) const;
    HttpResponse login(const HttpRequest& request) const;
    HttpResponse updateProfile(const HttpRequest& request) const;
    HttpResponse listMerchants(const HttpRequest& request) const;
    HttpResponse listDishes(const HttpRequest& request) const;
    HttpResponse searchDishes(const HttpRequest& request) const;
    HttpResponse createMerchant(const HttpRequest& request) const;
    HttpResponse updateMerchant(const HttpRequest& request) const;
    HttpResponse removeMerchant(const HttpRequest& request) const;
    HttpResponse createDish(const HttpRequest& request) const;
    HttpResponse updateDish(const HttpRequest& request) const;
    HttpResponse removeDish(const HttpRequest& request) const;
    HttpResponse listAddresses(const HttpRequest& request) const;
    HttpResponse addAddress(const HttpRequest& request) const;
    HttpResponse updateAddress(const HttpRequest& request) const;
    HttpResponse removeAddress(const HttpRequest& request) const;
    HttpResponse getCart(const HttpRequest& request) const;
    HttpResponse addCartItem(const HttpRequest& request) const;
    HttpResponse updateCartItem(const HttpRequest& request) const;
    HttpResponse removeCartItem(const HttpRequest& request) const;
    HttpResponse clearCart(const HttpRequest& request) const;
    HttpResponse createOrder(const HttpRequest& request) const;
    HttpResponse listOrders(const HttpRequest& request) const;
    HttpResponse payOrder(const HttpRequest& request) const;
    HttpResponse advanceOrder(const HttpRequest& request) const;
    HttpResponse cancelOrder(const HttpRequest& request) const;

    std::shared_ptr<services::IAuthService> auth_;
    std::shared_ptr<services::IAddressService> addresses_;
    std::shared_ptr<services::ICatalogService> catalog_;
    std::shared_ptr<services::ICartService> cart_;
    std::shared_ptr<services::IOrderService> orders_;
    std::shared_ptr<services::ITokenService> tokens_;
};

}  // namespace fds::http
