#pragma once

#include "services/ServiceResult.h"

#include <string>
#include <vector>

namespace fds::services {

struct EmailConfig {
    bool enabled{};
    std::string from;
    std::string password;
    std::string smtpHost;
    int smtpPort{25};
};

class IMailer {
public:
    virtual ~IMailer() = default;
    virtual ServiceResult<void> send(const std::string& subject,
                                     const std::string& htmlBody,
                                     const std::vector<std::string>& to) = 0;
};

class ConsoleMailer final : public IMailer {
public:
    ServiceResult<void> send(const std::string& subject,
                             const std::string& htmlBody,
                             const std::vector<std::string>& to) override;
};

class SmtpMailer final : public IMailer {
public:
    explicit SmtpMailer(EmailConfig config);

    ServiceResult<void> send(const std::string& subject,
                             const std::string& htmlBody,
                             const std::vector<std::string>& to) override;

private:
    EmailConfig config_;
};

}  // namespace fds::services

