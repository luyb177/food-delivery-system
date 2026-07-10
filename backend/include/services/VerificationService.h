#pragma once

#include "services/MailService.h"
#include "services/ServiceResult.h"

#include <chrono>
#include <memory>
#include <string>
#include <unordered_map>

namespace fds::services {

class IVerificationService {
public:
    virtual ~IVerificationService() = default;
    virtual ServiceResult<void> sendCode(const std::string& email) = 0;
    virtual ServiceResult<void> verify(const std::string& email, const std::string& code) = 0;
};

class VerificationService final : public IVerificationService {
public:
    VerificationService(std::shared_ptr<IMailer> mailer, int ttlSeconds);

    ServiceResult<void> sendCode(const std::string& email) override;
    ServiceResult<void> verify(const std::string& email, const std::string& code) override;

private:
    struct CodeEntry {
        std::string code;
        std::chrono::system_clock::time_point expiresAt;
    };

    static std::string generateCode();

    std::shared_ptr<IMailer> mailer_;
    int ttlSeconds_{300};
    std::unordered_map<std::string, CodeEntry> codes_;
};

}  // namespace fds::services

