#include "services/MailService.h"

#include <curl/curl.h>

#include <algorithm>
#include <cstring>
#include <iostream>
#include <sstream>
#include <vector>

namespace fds::services {

namespace {

std::string joinRecipients(const std::vector<std::string>& to) {
    std::ostringstream out;
    for (size_t i = 0; i < to.size(); ++i) {
        if (i > 0) {
            out << ", ";
        }
        out << to[i];
    }
    return out.str();
}

struct UploadPayload {
    std::string data;
    size_t offset{};
};

size_t readPayload(char* ptr, size_t size, size_t nmemb, void* userdata) {
    auto* payload = static_cast<UploadPayload*>(userdata);
    const size_t capacity = size * nmemb;
    const size_t left = payload->data.size() - payload->offset;
    const size_t toCopy = std::min(capacity, left);
    if (toCopy > 0) {
        std::memcpy(ptr, payload->data.data() + payload->offset, toCopy);
        payload->offset += toCopy;
    }
    return toCopy;
}

std::string smtpUrl(const EmailConfig& config) {
    const auto scheme = config.smtpPort == 465 ? "smtps://" : "smtp://";
    return std::string(scheme) + config.smtpHost + ":" + std::to_string(config.smtpPort);
}

}  // namespace

ServiceResult<void> ConsoleMailer::send(const std::string& subject,
                                        const std::string& htmlBody,
                                        const std::vector<std::string>& to) {
    std::cout << "\n== 模拟邮件发送 ==\n";
    std::cout << "To: " << joinRecipients(to) << "\n";
    std::cout << "Subject: " << subject << "\n";
    std::cout << htmlBody << "\n";
    return ServiceResult<void>::ok("验证码已输出到控制台");
}

SmtpMailer::SmtpMailer(EmailConfig config) : config_(std::move(config)) {}

ServiceResult<void> SmtpMailer::send(const std::string& subject,
                                     const std::string& htmlBody,
                                     const std::vector<std::string>& to) {
    if (to.empty()) {
        return ServiceResult<void>::fail("收件人不能为空");
    }

    std::ostringstream message;
    message << "From: " << config_.from << "\r\n";
    message << "To: " << joinRecipients(to) << "\r\n";
    message << "Subject: " << subject << "\r\n";
    message << "MIME-Version: 1.0\r\n";
    message << "Content-Type: text/html; charset=utf-8\r\n\r\n";
    message << htmlBody << "\r\n";

    CURL* curl = curl_easy_init();
    if (curl == nullptr) {
        return ServiceResult<void>::fail("初始化邮件客户端失败");
    }

    curl_slist* recipients = nullptr;
    for (const auto& recipient : to) {
        recipients = curl_slist_append(recipients, ("<" + recipient + ">").c_str());
    }

    UploadPayload payload{message.str(), 0};
    curl_easy_setopt(curl, CURLOPT_URL, smtpUrl(config_).c_str());
    curl_easy_setopt(curl, CURLOPT_USERNAME, config_.from.c_str());
    curl_easy_setopt(curl, CURLOPT_PASSWORD, config_.password.c_str());
    curl_easy_setopt(curl, CURLOPT_LOGIN_OPTIONS, "AUTH=LOGIN");
    curl_easy_setopt(curl, CURLOPT_MAIL_FROM, ("<" + config_.from + ">").c_str());
    curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
    curl_easy_setopt(curl, CURLOPT_READFUNCTION, readPayload);
    curl_easy_setopt(curl, CURLOPT_READDATA, &payload);
    curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
    curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);

    const CURLcode result = curl_easy_perform(curl);
    curl_slist_free_all(recipients);
    curl_easy_cleanup(curl);

    if (result != CURLE_OK) {
        return ServiceResult<void>::fail(std::string("邮件发送失败: ") + curl_easy_strerror(result));
    }
    return ServiceResult<void>::ok("邮件发送成功");
}

}  // namespace fds::services
