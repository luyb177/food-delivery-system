#pragma once

#include "domain/Models.h"
#include "repositories/UserRepository.h"
#include "services/ServiceResult.h"
#include "services/VerificationService.h"

#include <memory>
#include <optional>

namespace fds::services {

class IAuthService {
public:
    virtual ~IAuthService() = default;
    virtual ServiceResult<domain::User> registerUser(const std::string& email,
                                                     const std::string& password,
                                                     const std::string& name,
                                                     const std::string& verificationCode) = 0;
    virtual ServiceResult<void> sendVerificationCode(const std::string& email) = 0;
    virtual ServiceResult<domain::User> updateProfile(int userId, const std::string& name) = 0;
    [[nodiscard]] virtual ServiceResult<domain::User> login(const std::string& email,
                                                            const std::string& password) const = 0;
    [[nodiscard]] virtual std::optional<domain::User> findUser(int userId) const = 0;
};

class AuthService final : public IAuthService {
public:
    AuthService(std::shared_ptr<repositories::IUserRepository> users,
                std::shared_ptr<IVerificationService> verification,
                std::string passwordSalt);

    ServiceResult<domain::User> registerUser(const std::string& email,
                                             const std::string& password,
                                             const std::string& name,
                                             const std::string& verificationCode) override;
    ServiceResult<void> sendVerificationCode(const std::string& email) override;
    ServiceResult<domain::User> updateProfile(int userId, const std::string& name) override;
    [[nodiscard]] ServiceResult<domain::User> login(const std::string& email,
                                                    const std::string& password) const override;
    [[nodiscard]] std::optional<domain::User> findUser(int userId) const override;

private:
    [[nodiscard]] std::string hashPassword(const std::string& password) const;
    [[nodiscard]] int nextUserId() const;

    std::shared_ptr<repositories::IUserRepository> users_;
    std::shared_ptr<IVerificationService> verification_;
    std::string passwordSalt_;
};

}  // namespace fds::services
