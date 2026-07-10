#include "services/TokenService.h"

#include "utils/StringUtils.h"

#include <chrono>
#include <functional>
#include <sstream>

namespace fds::services {

namespace {

long long nowSeconds() {
    const auto now = std::chrono::system_clock::now().time_since_epoch();
    return std::chrono::duration_cast<std::chrono::seconds>(now).count();
}

}  // namespace

TokenService::TokenService(std::string secret, int ttlSeconds)
    : secret_(std::move(secret)), ttlSeconds_(ttlSeconds) {}

std::string TokenService::generate(int userId, const std::string& role) const {
    const auto expiresAt = nowSeconds() + ttlSeconds_;
    // MVP 使用带签名的轻量 token 传递 userId、过期时间和角色；生产环境建议替换为 JWT/OIDC。
    const auto payload = std::to_string(userId) + "." + std::to_string(expiresAt) + "." + role;
    return payload + "." + sign(payload);
}

ServiceResult<TokenClaims> TokenService::verify(const std::string& token) const {
    // 先验证签名，再解析 claims，避免客户端伪造用户身份或角色。
    const auto parts = utils::split(token, '.');
    if (parts.size() != 4) {
        return ServiceResult<TokenClaims>::fail("无效的登录凭证");
    }
    const auto payload = parts[0] + "." + parts[1] + "." + parts[2];
    if (parts[3] != sign(payload)) {
        return ServiceResult<TokenClaims>::fail("登录凭证签名无效");
    }

    TokenClaims claims;
    try {
        claims.userId = std::stoi(parts[0]);
        claims.expiresAt = std::stoll(parts[1]);
        claims.role = parts[2];
    } catch (...) {
        return ServiceResult<TokenClaims>::fail("登录凭证内容无效");
    }
    if (claims.expiresAt < nowSeconds()) {
        return ServiceResult<TokenClaims>::fail("登录已过期，请重新登录");
    }
    return ServiceResult<TokenClaims>::ok(claims, "ok");
}

std::string TokenService::sign(const std::string& payload) const {
    return std::to_string(std::hash<std::string>{}(secret_ + ":" + payload));
}

}  // namespace fds::services
