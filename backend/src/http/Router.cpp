#include "http/Router.h"

#include "http/JsonPresenter.h"

namespace fds::http {

void Router::setAuthMiddleware(std::shared_ptr<AuthMiddleware> middleware) {
    authMiddleware_ = std::move(middleware);
}

void Router::add(std::string method, std::string path, Handler handler, bool requireAuth, std::string requiredRole) {
    routes_.push_back({std::move(method), std::move(path), std::move(handler), requireAuth, std::move(requiredRole)});
}

HttpResponse Router::handle(const HttpRequest& request) const {
    if (request.method == "OPTIONS") {
        return HttpResponse::empty(204);
    }
    for (const auto& route : routes_) {
        if (route.method == request.method && route.path == request.path) {
            auto authenticatedRequest = request;
            if (route.requireAuth) {
                // 认证失败时直接返回 401/403，受保护的 handler 不会被执行。
                if (!authMiddleware_) {
                    return HttpResponse::json(500, messageJson(false, "鉴权中间件未配置"));
                }
                const auto authResponse = authMiddleware_->authenticate(authenticatedRequest, route.requiredRole);
                if (authResponse.status != 204) {
                    return authResponse;
                }
            }
            // 鉴权成功后使用带有 userId/role 的请求副本执行控制器。
            return route.handler(authenticatedRequest);
        }
    }
    return HttpResponse::json(404, messageJson(false, "接口不存在"));
}

}  // namespace fds::http
