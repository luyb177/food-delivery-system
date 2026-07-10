#include "services/VerificationService.h"

#include "utils/StringUtils.h"

#include <random>
#include <sstream>

namespace fds::services {

VerificationService::VerificationService(std::shared_ptr<IMailer> mailer, int ttlSeconds)
    : mailer_(std::move(mailer)), ttlSeconds_(ttlSeconds) {}

ServiceResult<void> VerificationService::sendCode(const std::string& email) {
    const auto normalizedEmail = utils::lower(utils::trim(email));
    if (!utils::isEmail(normalizedEmail)) {
        return ServiceResult<void>::fail("邮箱格式不正确");
    }

    const auto code = generateCode();
    codes_[normalizedEmail] = {code, std::chrono::system_clock::now() + std::chrono::seconds(ttlSeconds_)};

    std::ostringstream body;
    body << "<h2>外卖平台邮箱验证码</h2>";
    body << "<p>您的验证码是：<strong>" << code << "</strong></p>";
    body << "<p>验证码 " << ttlSeconds_ / 60 << " 分钟内有效。</p>";
    return mailer_->send("外卖平台邮箱验证码", body.str(), {normalizedEmail});
}

ServiceResult<void> VerificationService::verify(const std::string& email, const std::string& code) {
    const auto normalizedEmail = utils::lower(utils::trim(email));
    const auto it = codes_.find(normalizedEmail);
    if (it == codes_.end()) {
        return ServiceResult<void>::fail("请先获取邮箱验证码");
    }
    if (std::chrono::system_clock::now() > it->second.expiresAt) {
        codes_.erase(it);
        return ServiceResult<void>::fail("验证码已过期");
    }
    if (it->second.code != utils::trim(code)) {
        return ServiceResult<void>::fail("验证码错误");
    }
    codes_.erase(it);
    return ServiceResult<void>::ok("验证码校验通过");
}

std::string VerificationService::generateCode() {
    static std::random_device device;
    static std::mt19937 generator(device());
    std::uniform_int_distribution<int> distribution(100000, 999999);
    return std::to_string(distribution(generator));
}

}  // namespace fds::services

