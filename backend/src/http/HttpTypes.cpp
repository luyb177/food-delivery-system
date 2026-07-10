#include "http/HttpTypes.h"

#include "utils/StringUtils.h"

#include <algorithm>

namespace fds::http {

std::string HttpRequest::queryParam(const std::string& name) const {
    for (const auto& pair : utils::split(query, '&')) {
        const auto equals = pair.find('=');
        const auto key = utils::urlDecode(equals == std::string::npos ? pair : pair.substr(0, equals));
        if (key == name) {
            return utils::urlDecode(equals == std::string::npos ? "" : pair.substr(equals + 1));
        }
    }
    return "";
}

std::string HttpRequest::header(const std::string& name) const {
    const auto wanted = utils::lower(name);
    for (const auto& [key, value] : headers) {
        if (utils::lower(key) == wanted) {
            return value;
        }
    }
    return "";
}

HttpResponse HttpResponse::json(int status, const std::string& body) {
    return {status, "application/json; charset=utf-8", {}, body};
}

HttpResponse HttpResponse::empty(int status) {
    return {status, "text/plain; charset=utf-8", {}, ""};
}

}  // namespace fds::http
