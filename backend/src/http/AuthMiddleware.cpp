#include "http/AuthMiddleware.h"

#include "http/JsonPresenter.h"
#include "utils/StringUtils.h"

namespace fds::http {

AuthMiddleware::AuthMiddleware(std::shared_ptr<services::ITokenService> tokens) : tokens_(std::move(tokens)) {}

HttpResponse AuthMiddleware::authenticate(HttpRequest& request, const std::string& requiredRole) const {
    // 前端通过 Authorization: Bearer <token> 传递身份，token 校验集中在 TokenService。
    const auto authorization = request.header("Authorization");
    const std::string prefix = "Bearer ";
    if (authorization.rfind(prefix, 0) != 0) {
        return HttpResponse::json(401, messageJson(false, "请先登录"));
    }
    const auto token = authorization.substr(prefix.size());
    const auto result = tokens_->verify(token);
    if (!result.success) {
        return HttpResponse::json(401, messageJson(false, result.message));
    }
    request.authenticatedUserId = result.data->userId;
    request.authenticatedRole = result.data->role;
    // admin 是平台角色，可访问商家管理接口；merchant 只能管理自己的商品。
    if (!requiredRole.empty() && result.data->role != requiredRole && result.data->role != "admin") {
        return HttpResponse::json(403, messageJson(false, "没有访问该功能的权限"));
    }
    return HttpResponse::empty(204);
}

}  // namespace fds::http
