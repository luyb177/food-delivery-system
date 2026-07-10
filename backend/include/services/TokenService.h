#pragma once

#include "services/ServiceResult.h"

#include <optional>
#include <string>
#include <utility>

namespace fds::services {

struct TokenClaims {
    int userId{};
    long long expiresAt{};
    std::string role;
};

class ITokenService {
public:
    virtual ~ITokenService() = default;
    [[nodiscard]] virtual std::string generate(int userId, const std::string& role) const = 0;
    [[nodiscard]] virtual ServiceResult<TokenClaims> verify(const std::string& token) const = 0;
};

class TokenService final : public ITokenService {
public:
    TokenService(std::string secret, int ttlSeconds);

    [[nodiscard]] std::string generate(int userId, const std::string& role) const override;
    [[nodiscard]] ServiceResult<TokenClaims> verify(const std::string& token) const override;

private:
    [[nodiscard]] std::string sign(const std::string& payload) const;

    std::string secret_;
    int ttlSeconds_{86400};
};

}  // namespace fds::services
