#pragma once

#include <map>
#include <optional>
#include <string>

namespace fds::http {

struct HttpRequest {
    std::string method;
    std::string path;
    std::string query;
    std::map<std::string, std::string> headers;
    std::string body;
    std::optional<int> authenticatedUserId;
    std::string authenticatedRole;

    [[nodiscard]] std::string queryParam(const std::string& name) const;
    [[nodiscard]] std::string header(const std::string& name) const;
};

struct HttpResponse {
    int status{200};
    std::string contentType{"application/json; charset=utf-8"};
    std::map<std::string, std::string> headers;
    std::string body;

    static HttpResponse json(int status, const std::string& body);
    static HttpResponse empty(int status);
};

}  // namespace fds::http
