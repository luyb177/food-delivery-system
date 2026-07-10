#pragma once

#include "http/HttpTypes.h"
#include "services/TokenService.h"

#include <memory>

namespace fds::http {

class AuthMiddleware {
public:
    explicit AuthMiddleware(std::shared_ptr<services::ITokenService> tokens);

    [[nodiscard]] HttpResponse authenticate(HttpRequest& request, const std::string& requiredRole = "") const;

private:
    std::shared_ptr<services::ITokenService> tokens_;
};

}  // namespace fds::http
