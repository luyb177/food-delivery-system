#pragma once

#include "http/HttpTypes.h"
#include "http/AuthMiddleware.h"

#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace fds::http {

class Router {
public:
    using Handler = std::function<HttpResponse(const HttpRequest&)>;

    void setAuthMiddleware(std::shared_ptr<AuthMiddleware> middleware);
    void add(std::string method, std::string path, Handler handler, bool requireAuth = false,
             std::string requiredRole = "");
    [[nodiscard]] HttpResponse handle(const HttpRequest& request) const;

private:
    struct Route {
        std::string method;
        std::string path;
        Handler handler;
        bool requireAuth{};
        std::string requiredRole;
    };

    std::shared_ptr<AuthMiddleware> authMiddleware_;
    std::vector<Route> routes_;
};

}  // namespace fds::http
