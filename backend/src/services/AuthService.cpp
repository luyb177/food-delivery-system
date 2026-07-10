#include "services/AuthService.h"

#include "utils/StringUtils.h"

#include <algorithm>
#include <functional>

namespace fds::services {

AuthService::AuthService(std::shared_ptr<repositories::IUserRepository> users,
                         std::shared_ptr<IVerificationService> verification,
                         std::string passwordSalt)
    : users_(std::move(users)), verification_(std::move(verification)), passwordSalt_(std::move(passwordSalt)) {}

ServiceResult<domain::User> AuthService::registerUser(const std::string& email,
                                                       const std::string& password,
                                                       const std::string& name,
                                                       const std::string& verificationCode) {
    const std::string normalizedEmail = utils::lower(utils::trim(email));
    const std::string trimmedName = utils::trim(name);
    if (!utils::isEmail(normalizedEmail)) {
        return ServiceResult<domain::User>::fail("邮箱格式不正确");
    }
    if (password.size() < 6) {
        return ServiceResult<domain::User>::fail("密码长度不能少于 6 位");
    }
    if (trimmedName.empty()) {
        return ServiceResult<domain::User>::fail("昵称不能为空");
    }
    const auto verificationResult = verification_->verify(normalizedEmail, verificationCode);
    if (!verificationResult.success) {
        return ServiceResult<domain::User>::fail(verificationResult.message);
    }

    auto users = users_->findAll();
    const auto exists = std::any_of(users.begin(), users.end(), [&](const domain::User& user) {
        return user.email == normalizedEmail;
    });
    if (exists) {
        return ServiceResult<domain::User>::fail("该邮箱已注册");
    }

    domain::User user;
    user.id = nextUserId();
    user.email = normalizedEmail;
    user.passwordHash = hashPassword(password);
    user.name = trimmedName;
    user.role = "customer";
    user.merchantId = 0;
    users.push_back(user);
    users_->saveAll(users);
    return ServiceResult<domain::User>::ok(user, "注册成功");
}

ServiceResult<void> AuthService::sendVerificationCode(const std::string& email) {
    return verification_->sendCode(email);
}

ServiceResult<domain::User> AuthService::updateProfile(int userId, const std::string& name) {
    const auto trimmedName = utils::trim(name);
    if (trimmedName.empty()) return ServiceResult<domain::User>::fail("昵称不能为空");
    auto users = users_->findAll();
    for (auto& user : users) {
        if (user.id == userId) {
            user.name = trimmedName;
            users_->saveAll(users);
            return ServiceResult<domain::User>::ok(user, "个人信息已更新");
        }
    }
    return ServiceResult<domain::User>::fail("用户不存在");
}

ServiceResult<domain::User> AuthService::login(const std::string& email, const std::string& password) const {
    const std::string normalizedEmail = utils::lower(utils::trim(email));
    const auto hash = hashPassword(password);
    for (const auto& user : users_->findAll()) {
        if (user.email == normalizedEmail && user.passwordHash == hash) {
            return ServiceResult<domain::User>::ok(user, "登录成功");
        }
    }
    return ServiceResult<domain::User>::fail("邮箱或密码错误");
}

std::optional<domain::User> AuthService::findUser(int userId) const {
    for (const auto& user : users_->findAll()) {
        if (user.id == userId) {
            return user;
        }
    }
    return std::nullopt;
}

std::string AuthService::hashPassword(const std::string& password) const {
    return std::to_string(std::hash<std::string>{}(passwordSalt_ + ":" + password));
}

int AuthService::nextUserId() const {
    int id = 1;
    for (const auto& user : users_->findAll()) {
        id = std::max(id, user.id + 1);
    }
    return id;
}

}  // namespace fds::services
